void updateStats(DateTime now) {
  
  if (curA > 0.5) {
    totalOpSeconds++; 
    
    float wattSekunde = (235.0 * curA) / 3600.0;
    
    totalWh += wattSekunde;
    dailyWh += wattSekunde;
    weeklyWh += wattSekunde;
  }

  if (now.hour() == 0 && now.minute() == 0 && now.second() == 0) {
    dailyWh = 0; 
    
    if (now.dayOfTheWeek() == 1) {
      weeklyWh = 0; 
      char buf[12];
      sprintf(buf, "%02d.%02d.", now.day(), now.month());
      weekStartStr = String(buf);
    }
  }

  if (weekStartStr == "--.--.") {
    char buf[12];
    sprintf(buf, "%02d.%02d.", now.day(), now.month());
    weekStartStr = String(buf);
  }
}

String formatTime(unsigned long totalSecs) {
  unsigned long h = totalSecs / 3600;
  unsigned long m = (totalSecs % 3600) / 60;
  unsigned long s = totalSecs % 60;
  
  char buff[15];
  sprintf(buff, "%02lu:%02lu:%02lu", h, m, s);
  return String(buff);
}