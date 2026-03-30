// www.kreativekiste.de
// 30.03.2026
// Version 4.3 

#include <SPI.h>
#include <SD.h>
#include <WiFiS3.h>          
#include <Wire.h>
#include <RTClib.h>          
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>             
#include <WDT.h> 

// --- WLAN & NETZWERK ---
char ssid[] = "wlan";      
char pass[] = "passwort";  
IPAddress local_IP(192, 168, 0, 50);
IPAddress gateway(192, 168, 0, 1);    
IPAddress subnet(255, 255, 255, 0);
WiFiServer server(80);

// --- PINS ---
const int SD_CS_PIN = 10;         
const int ONE_WIRE_BUS = 2;       
const int DHTPIN22 = 3;          
const int DHTPIN11 = 4;  
const int STROM_SENSOR_PIN = A0;  

DHT dht22(DHTPIN22, DHT22);
DHT dht11(DHTPIN11, DHT11);
RTC_DS1307 rtc;              
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// ==========================================
// --- FÜHLER ZUORDNUNG (SENSOR MAP) ---
// ==========================================
// Falls die Fühler vertauscht sind, hier einfach die Nummern (0 bis 4) tauschen.
int sensorMap[5] = {0, 1, 2, 3, 4}; 

// --- VARIABLEN ---
const int numSensors = 5;
String sensorNames[] = {"Eins.Leitung", "Saugleitung", "V-End", "AG Luft aus", "IG Luft aus"};
float lRed[] = {-5.0, -2.0, 35.0, -50.0, 4.0}, lYel[] = { 0.0,  2.0, 45.0, -10.0, 8.0};
float uYel[] = { 8.0, 10.0, 75.0,  30.0, 12.0}, uRed[] = {12.0, 14.0, 85.0,  40.0, 15.0};
int boxX[] = {480, 630, 60, 370, 920}, boxY[] = {300, 300, 160, 10, 260};
int stromBoxX = 80, stromBoxY = 350;

unsigned long lastDisplayUpdate = 0, lastLogTime = 0, lastHistoryUpdate = 0, lastStatUpdate = 0;
float curT[5], curA = 0, dhtTemp = 0, dhtHum = 0;
String activeDHT = "Suche..."; 
char curFileName[13];
int lastLoggedDay = -1;

// --- STATISTIK & TAKTUNG VARIABLEN ---
unsigned long totalOpSeconds = 0;
unsigned long systemUptimeSec = 0; // Gesamte Laufzeit des Arduinos
unsigned long totalStarts = 0;     // Wie oft sprang der Kompressor an?
unsigned long dailyStarts = 0;     // Starts heute
float totalWh = 0, dailyWh = 0, weeklyWh = 0;
String weekStartStr = "--.--.";

// --- RINGPUFFER GRAPH ---
float histStrom[60] = {0}, histSaug[60] = {0}, histVEnd[60] = {0}, histIG[60] = {0};
int histCount = 0, histIndex = 0; 

void setup() {
  Serial.begin(9600);
  unsigned long startWait = millis();
  while (!Serial && millis() - startWait < 3000); 
  
  initHardware(); 
  
  WiFi.config(local_IP, gateway, subnet); 
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  server.begin();

  WDT.begin(16000); 
  Serial.println("Watchdog aktiv (16s)");
}

void loop() {
  WDT.refresh(); 
  unsigned long nowMillis = millis();
  DateTime now = rtc.now(); 

  if (nowMillis - lastDisplayUpdate >= 2000) {
    lastDisplayUpdate = nowMillis;
    readSensors(); 
  }

  if (nowMillis - lastLogTime >= 3000) {
    lastLogTime = nowMillis;
    logToSD(now); 
  }

  if (nowMillis - lastStatUpdate >= 1000) {
    lastStatUpdate = nowMillis;
    updateStats(now);
  }

  if (nowMillis - lastHistoryUpdate >= 60000) {
    lastHistoryUpdate = nowMillis;
    updateHistory(); 
  }

  handleWebserver(now); 
}