void initHardware() {
  sensors.begin();
  dht22.begin();
  dht11.begin();
  Wire.begin();
  
  if (!rtc.begin()) {
    Serial.println("FEHLER: RTC");
  } else {
    if (!rtc.isrunning()) {
      Serial.println("RTC steht still! Synchronisiere mit PC-Upload-Zeit...");
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
  }
  
  if (!SD.begin(SD_CS_PIN)) Serial.println("FEHLER: SD");
  
  delay(2000); 
  
  Serial.print("Pruefe Raum-Sensor... ");
  float t22 = dht22.readTemperature();
  if (!isnan(t22)) {
    activeDHT = "DHT22";
    Serial.println("DHT22 gefunden!");
  } else {
    float t11 = dht11.readTemperature();
    if (!isnan(t11)) {
      activeDHT = "DHT11";
      Serial.println("DHT11 gefunden!");
    } else {
      activeDHT = "DHT (Fehlt)";
      Serial.println("FEHLER: Kein Sensor.");
    }
  }
}

float getA() {
  uint32_t st = millis(); int ma = 0, mi = 1024;
  while((millis() - st) < 20) {
    int r = analogRead(STROM_SENSOR_PIN);
    if (r > ma) ma = r; if (r < mi) mi = r;
  }
  int p2p = ma - mi;
  
  // Faktor Kalibrierungsmessung
  float current = p2p * 0.00443;
  
  // Ruhestrom-Filter: Alles unter 0.5A wird ignoriert, für die Anzeige
  if (current < 0.5) {
    return 0.0;
  }
  
  return current; 
}

void readSensors() {
  sensors.requestTemperatures();
  for(int i=0; i<5; i++) {
    curT[i] = sensors.getTempCByIndex(sensorMap[i]);
  }
  curA = getA();
  
  if (activeDHT == "DHT22") {
    dhtTemp = dht22.readTemperature();
    dhtHum = dht22.readHumidity();
  } else if (activeDHT == "DHT11") {
    dhtTemp = dht11.readTemperature();
    dhtHum = dht11.readHumidity();
  } else {
    dhtTemp = NAN;
    dhtHum = NAN;
  }
}

void logToSD(DateTime now) {
  if (now.day() != lastLoggedDay) {
    lastLoggedDay = now.day();
    sprintf(curFileName, "%02d%02d%02d.csv", now.year()-2000, now.month(), now.day());
    if (!SD.exists(curFileName)) {
      File f = SD.open(curFileName, FILE_WRITE);
      if(f) { 
        f.println("Zeit;Eins.Leitung;Saugleitung;V-End;AG Luft aus;IG Luft aus;Strom(A);Temp(C);RaumHum(%);SensorTyp"); 
        f.close(); 
      }
    }
  }
  File f = SD.open(curFileName, FILE_WRITE);
  if (f) {
    char tB[10]; sprintf(tB, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());
    f.print(tB); f.print(";");
    for(int i=0; i<5; i++) { f.print(curT[i], 2); f.print(";"); }
    f.print(curA, 2); f.print(";");
    f.print(dhtTemp, 1); f.print(";");
    f.print(dhtHum, 1); f.print(";");
    f.println(activeDHT); 
    f.close();
  }
}

void updateHistory() {
  histStrom[histIndex] = curA;
  histSaug[histIndex]  = curT[1]; 
  histVEnd[histIndex]  = curT[2]; 
  histIG[histIndex]    = curT[4]; 
  
  histIndex = (histIndex + 1) % 60;
  if (histCount < 60) histCount++;
}