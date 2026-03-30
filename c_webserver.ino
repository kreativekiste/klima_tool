void handleWebserver(DateTime now) {
  WiFiClient client = server.available();
  if (client) {
    String req = "";
    boolean currentLineIsBlank = true;
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        if (req.length() < 100) req += c;
        if (c == '\n' && currentLineIsBlank) {
          
          if (req.indexOf("GET /data") != -1) {
            client.println("HTTP/1.1 200 OK\nContent-Type: text/plain\nConnection: close\n");
            for(int i=0; i<5; i++) { client.print(curT[i], 2); client.print(","); }
            client.print(curA, 2); client.print(","); 
            client.print(dhtTemp, 1); client.print(","); 
            client.print(dhtHum, 1); client.print(",");
            client.println(activeDHT); 
          } 
          else if (req.indexOf("GET /graphdata") != -1) {
            client.println("HTTP/1.1 200 OK\nContent-Type: text/plain\nConnection: close\n");
            String histStr = "";
            int startIdx = (histCount < 60) ? 0 : histIndex;
            for(int i=0; i<histCount; i++) {
              int idx = (startIdx + i) % 60;
              histStr += String(histStrom[idx], 2) + "," + 
                         String(histVEnd[idx], 2) + "," + 
                         String(histSaug[idx], 2) + "," + 
                         String(histIG[idx], 2) + ";";
            }
            client.print(histStr);
          }
          else if (req.indexOf("GET /graph") != -1) {
            sendGraphHTML(client, now);
          }
          else if (req.indexOf("GET /stats") != -1) {
            sendStatsHTML(client, now);
          }
          else if (req.indexOf("GET /reset_hours") != -1) {
            totalOpSeconds = 0;
            client.println("HTTP/1.1 303 See Other\nLocation: /stats\nConnection: close\n");
          }
          else if (req.indexOf("GET /reset_energy") != -1) {
            totalWh = 0;
            client.println("HTTP/1.1 303 See Other\nLocation: /stats\nConnection: close\n");
          }
          else if (req.indexOf("GET /download") != -1) {
            File logFile = SD.open(curFileName);
            if (logFile) {
              client.println("HTTP/1.1 200 OK\nContent-Type: text/csv");
              client.print("Content-Disposition: attachment; filename=\"");
              client.print(curFileName); client.println("\"\nConnection: close\n");
              byte b[64];
              while (logFile.available()) client.write(b, logFile.read(b, 64));
              logFile.close();
            } else {
              client.println("HTTP/1.1 404 Not Found\nConnection: close\n\nDatei nicht gefunden.");
            }
          }
          else if (req.indexOf("GET /bg.png") != -1) {
            File img = SD.open("bg.png");
            if (img) {
              client.println("HTTP/1.1 200 OK\nContent-Type: image/png\n");
              byte b[64]; while (img.available()) client.write(b, img.read(b, 64));
              img.close();
            }
          } 
          else {
            sendDashboardHTML(client, now);
          }
          break;
        }
        if (c == '\n') currentLineIsBlank = true;
        else if (c != '\r') currentLineIsBlank = false;
      }
    }
    delay(1);
    client.stop();
  }
}