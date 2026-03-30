void sendNavHeader(WiFiClient& c, DateTime now, String title) {
  char dB[12]; sprintf(dB, "%02d.%02d.%04d", now.day(), now.month(), now.year());
  c.println("<!DOCTYPE HTML><html><head><meta charset='UTF-8'><style>");
  c.println("body{background:#f0f0f0; color:#333; font-family:Arial; display:flex; flex-direction:column; align-items:center; margin:0; padding-top:20px;}");
  c.println(".nav{display:flex; justify-content:space-between; align-items:center; width:1150px; margin-bottom:15px; background:#fff; padding:10px 20px; border-radius:8px; box-shadow:0 2px 5px rgba(0,0,0,0.1);}");
  c.println(".nav h1{margin:0; font-size:24px;}");
  c.println(".nav-btns a{background:#3498db; color:white; padding:10px 15px; text-decoration:none; border-radius:5px; font-weight:bold; margin-left:10px; transition:0.3s;}");
  c.println(".nav-btns a:hover{background:#2980b9;}");
  c.println(".nav-btns a.active{background:#2c3e50;}");
  c.println(".canvas{position:relative; width:1150px; height:600px; background:url('bg.png') no-repeat; background-size:contain; border:1px solid #999; box-shadow: 0 4px 8px rgba(0,0,0,0.1);}");
  c.println(".box{position:absolute; background:rgba(255,255,255,0.92); padding:6px; border-radius:6px; width:135px; border:1px solid #999; box-shadow: 2px 2px 5px rgba(0,0,0,0.15);}");
  c.println(".dht-box{position:absolute; left:20px; top:20px; background:rgba(255,255,255,0.95); padding:8px; border-radius:6px; width:160px; border:2px solid #3498db;}");
  c.println(".t{background:#111; color:#0f0; font-size:18px; text-align:center; font-weight:bold; margin:4px 0; border-radius:4px; font-family:monospace;}");
  c.println(".dot{width:14px; height:14px; border-radius:50%; opacity:0.1; transition:0.3s;} .on{opacity:1; box-shadow:0 0 10px currentColor;}");
  c.println(".r{background:#ff4444;} .y{background:#ffcc00;} .g{background:#22ff22;}");
  c.println(".graph-container{width:1150px; background:#fff; padding:20px; border-radius:8px; box-shadow: 0 4px 8px rgba(0,0,0,0.1);}");
  c.println(".stats-list{width:1150px; background:#fff; padding:20px; border-radius:8px; box-shadow:0 4px 8px rgba(0,0,0,0.1);}");
  c.println(".stats-item{display:flex; justify-content:space-between; padding:15px; border-bottom:1px solid #eee; font-size:20px;}");
  c.println(".stats-val{font-weight:bold; color:#2c3e50;}");
  c.println("</style>");
  if(title == "Graph") c.println("<script src='https://cdn.jsdelivr.net/npm/chart.js'></script>");
  c.println("</head><body>");
  
  c.println("<div class='nav'>");
  c.print("<h1>System-Monitor - "); c.print(dB); c.println("</h1>");
  c.println("<div class='nav-btns'>");
  
  c.print("<a href='/'"+String(title=="Dashboard"?" class='active'":"")+">Dashboard</a>");
  c.print("<a href='/graph'"+String(title=="Graph"?" class='active'":"")+">Verlauf</a>");
  c.print("<a href='/stats'"+String(title=="Statistik"?" class='active'":"")+">Statistik</a>");
  c.println("<a href='/download'>Log (.csv)</a>");
  
  c.println("</div></div>");
}

void sendDashboardHTML(WiFiClient& c, DateTime now) {
  c.println("HTTP/1.1 200 OK\nContent-Type: text/html\n");
  sendNavHeader(c, now, "Dashboard");
  
  c.println("<div class='canvas'>");
  c.println("<div class='dht-box'><b id='lblDHT'>DHT</b><div class='t' style='color:#3498db; font-size:15px;' id='vDHT'>--.- &deg;C | --.- %</div></div>");

  for(int i=0; i<5; i++) {
    c.print("<div class='box' style='left:"+String(boxX[i])+"px; top:"+String(boxY[i])+"px;'>");
    c.print("<b>"+sensorNames[i]+"</b><div class='t' id='v"+String(i)+"'>--.--</div>");
    c.print("<div style='display:flex; justify-content:space-around; background:#333; padding:4px; border-radius:12px;'><div class='dot r' id='r"+String(i)+"'></div><div class='dot y' id='y"+String(i)+"'></div><div class='dot g' id='g"+String(i)+"'></div></div></div>");
  }

  c.print("<div class='box' style='left:"+String(stromBoxX)+"px; top:"+String(stromBoxY)+"px; border:2px solid #e67e22;'><b>Stromaufnahme</b><div class='t' style='color:#e67e22;' id='vA'>--.--</div></div>");
  c.println("</div>"); 

  c.println("<script>const lR=[");for(int i=0;i<5;i++){c.print(lRed[i]);if(i<4)c.print(",");}c.print("],lY=[");for(int i=0;i<5;i++){c.print(lYel[i]);if(i<4)c.print(",");}c.print("],uY=[");for(int i=0;i<5;i++){c.print(uYel[i]);if(i<4)c.print(",");}c.print("],uR=[");for(int i=0;i<5;i++){c.print(uRed[i]);if(i<4)c.print(",");}c.println("];");
  c.println("function upd(){fetch('/data').then(r=>r.text()).then(d=>{const v=d.split(',');");
  c.println("for(let i=0;i<5;i++){let t=parseFloat(v[i]);document.getElementById('v'+i).innerHTML=t.toFixed(2)+' &deg;C';const r=document.getElementById('r'+i),y=document.getElementById('y'+i),g=document.getElementById('g'+i);r.className='dot r';y.className='dot y';g.className='dot g';if(t<lR[i]||t>uR[i])r.classList.add('on');else if(t<lY[i]||t>uY[i])y.classList.add('on');else g.classList.add('on');}");
  c.println("document.getElementById('vA').innerHTML=parseFloat(v[5]).toFixed(2)+' A';");
  c.println("document.getElementById('lblDHT').innerHTML=v[8];"); 
  c.println("let dt=parseFloat(v[6]), dh=parseFloat(v[7]);"); 
  c.println("document.getElementById('vDHT').innerHTML=(isNaN(dt)?'--.-':dt.toFixed(1))+' &deg;C | '+(isNaN(dh)?'--.-':dh.toFixed(1))+' %';");
  c.println("});}setInterval(upd,1000);upd();</script></body></html>");
}

void sendGraphHTML(WiFiClient& c, DateTime now) {
  c.println("HTTP/1.1 200 OK\nContent-Type: text/html\n");
  sendNavHeader(c, now, "Graph");
  
  c.println("<div class='graph-container'>");
  c.println("<canvas id='myChart'></canvas>");
  c.println("</div>");
  
  c.println("<script>");
  c.println("const ctx = document.getElementById('myChart');");
  c.println("const myChart = new Chart(ctx, {");
  c.println("  type: 'line',");
  c.println("  data: { labels: [], datasets: [");
  c.println("    {label: 'Strom (A)', borderColor: '#e67e22', backgroundColor: 'rgba(230,126,34,0.1)', yAxisID: 'yA', data: [], tension: 0.3},");
  c.println("    {label: 'V-End (°C)', borderColor: '#e74c3c', yAxisID: 'yT', data: [], tension: 0.3},");
  c.println("    {label: 'Saugleitung (°C)', borderColor: '#3498db', yAxisID: 'yT', data: [], tension: 0.3},");
  c.println("    {label: 'IG Luft aus (°C)', borderColor: '#2ecc71', yAxisID: 'yT', data: [], tension: 0.3}");
  c.println("  ]},");
  c.println("  options: { responsive: true, scales: {");
  c.println("    yA: { type: 'linear', position: 'left', title: {display:true, text:'Ampere'} },");
  c.println("    yT: { type: 'linear', position: 'right', title: {display:true, text:'Celsius'} }");
  c.println("  }}");
  c.println("});");
  
  c.println("function loadGraph(){ fetch('/graphdata').then(r=>r.text()).then(d=>{");
  c.println("  let rows = d.split(';'); let lbls=[], dA=[], dV=[], dS=[], dIG=[];");
  c.println("  rows.forEach((r, i) => { if(r.length > 3) { let v = r.split(',');");
  c.println("    lbls.push('-' + (rows.length - 1 - i) + ' Min');");
  c.println("    dA.push(v[0]); dV.push(v[1]); dS.push(v[2]); dIG.push(v[3]); }");
  c.println("  });");
  c.println("  myChart.data.labels = lbls; myChart.data.datasets[0].data = dA;");
  c.println("  myChart.data.datasets[1].data = dV; myChart.data.datasets[2].data = dS;");
  c.println("  myChart.data.datasets[3].data = dIG; myChart.update();");
  c.println("}); }");
  c.println("loadGraph(); setInterval(loadGraph, 60000);"); 
  c.println("</script></body></html>");
}

void sendStatsHTML(WiFiClient& c, DateTime now) {
  c.println("HTTP/1.1 200 OK\nContent-Type: text/html\n");
  sendNavHeader(c, now, "Statistik");
  
  c.println("<div class='stats-list'>");
  
  c.println("<div class='stats-item'><span>Betriebsstunden (gesamt)</span><span class='stats-val'>"+formatTime(totalOpSeconds)+"</span>");
  c.println("<a href='/reset_hours' class='btn' style='background:#e74c3c; font-size:12px; padding:5px 10px; border-radius:3px; color:white; text-decoration:none;'>Reset</a></div>");
  
  c.println("<div class='stats-item'><span>Verbrauch Heute (seit 0:00 Uhr)</span><span class='stats-val'>"+String(dailyWh/1000.0, 3)+" kWh</span></div>");
  
  c.println("<div class='stats-item'><span>Verbrauch Woche (seit "+weekStartStr+")</span><span class='stats-val'>"+String(weeklyWh/1000.0, 3)+" kWh</span></div>");
  
  c.println("<div class='stats-item'><span>Verbrauch Gesamt</span><span class='stats-val'>"+String(totalWh/1000.0, 2)+" kWh</span>");
  c.println("<a href='/reset_energy' class='btn' style='background:#e74c3c; font-size:12px; padding:5px 10px; border-radius:3px; color:white; text-decoration:none;'>Reset</a></div>");
  
  c.println("<div class='stats-item' style='border:none; font-size:14px; color:#7f8c8d;'>Berechnet mit 235V Netzspannung. Resets erfolgen automatisch um 0:00 Uhr.</div>");
  c.println("</div></body></html>");
}