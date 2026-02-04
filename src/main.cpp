#include <HardwareSerial.h>
#include <TinyGPS++.h>

// --- Configuration ---
// UART1: Talking to the Meshtastic Node
HardwareSerial MeshSerial(1); 
// UART2: Talking to the GPS
HardwareSerial GPSSerial(2);  

TinyGPSPlus gps;

// Pin Definitions for Seeed XIAO ESP32-S3
#define MESH_RX_PIN D7 // GPIO 44
#define MESH_TX_PIN D6 // GPIO 43
#define GPS_RX_PIN  D0 // GPIO 1 (Connects to GPS TX)
#define GPS_TX_PIN  D1 // GPIO 2 (Connects to GPS RX)

// State tracking variables
bool isGpsLocked = false;
unsigned long lastLogTime = 0;

void setup() {
  // 1. Initialize USB Serial for Debugging
  Serial.begin(115200);
  // Wait a moment for the Serial Monitor to open (optional)
  delay(2000); 
  
  Serial.println("--------------------------------");
  Serial.println("[SYSTEM]  Startup Initiated");
  Serial.println("[SYSTEM]  Board: Seeed XIAO ESP32-S3");
  
  // 2. Start Mesh Serial
  MeshSerial.begin(9600, SERIAL_8N1, MESH_RX_PIN, MESH_TX_PIN);
  Serial.println("[INIT]    Mesh Serial... OK");

  // 3. Start GPS Serial
  GPSSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  Serial.println("[INIT]    GPS Serial... OK");
  
  Serial.println("[STATUS]  Looking for GPS Satellites...");
  Serial.println("--------------------------------");
}

void loop() {
  // 1. CONSTANTLY read data from GPS whenever it comes in
  while (GPSSerial.available() > 0) {
    gps.encode(GPSSerial.read());
  }

  // 2. CHECK FOR STATE CHANGES (Lock vs No Lock)
  if (gps.location.isValid() && !isGpsLocked) {
    // We just got a lock!
    isGpsLocked = true;
    Serial.println();
    Serial.println("!!! GPS FOUND !!!");
    Serial.print("   -> Satellites: "); Serial.println(gps.satellites.value());
    Serial.print("   -> Latitude:   "); Serial.println(gps.location.lat(), 6);
    Serial.print("   -> Longitude:  "); Serial.println(gps.location.lng(), 6);
    Serial.println("--------------------------------");
  } 
  
  if (!gps.location.isValid() && isGpsLocked) {
    // We just lost the lock
    isGpsLocked = false;
    Serial.println();
    Serial.println("!!! GPS LOST !!!");
    Serial.println("--------------------------------");
  }

  // 3. PERIODIC LOGGING & SENDING (Every 10 Seconds)
  if (millis() - lastLogTime > 10000) {
    
    if (isGpsLocked) {
      // -- GPS IS GOOD: SEND DATA --
      String msg = "Tracker: " + String(gps.location.lat(), 6) + 
                   ", " + String(gps.location.lng(), 6);
      
      Serial.print("[SENDING] "); Serial.println(msg);
      MeshSerial.println(msg); 
      
    } else {
      // -- NO GPS: PRINT STATUS UPDATE --
      Serial.print("[SEARCHING] Satellites visible: ");
      Serial.print(gps.satellites.value());
      Serial.print(" | Chars processed: ");
      Serial.println(gps.charsProcessed()); // Helps check if wiring is correct
      
      if (gps.charsProcessed() < 10) {
        Serial.println("   [WARNING] No data received from GPS. Check Wiring (TX/RX swapped?)");
      }
    }
    
    // 4. PERIODIC TIPS (Every 60 Seconds)
    if(millis() - lastLogTime > 60000 && !gps.location.isValid()) {
      MeshSerial.println("   [TIP] GPS is not locked.");
    } else if(millis() - lastLogTime > 60000 && isGpsLocked && gps.location.isValid()) {
      MeshSerial.println("  [TIP] GPS is locked.");
    }
    
    lastLogTime = millis();
  }
}