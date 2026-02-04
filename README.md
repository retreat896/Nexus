
# Nexus: Dual-XIAO Two-Brain System

A complete meshtastic communication setup pairing a **Meshtastic Radio Node (A)** with a **GPS Logic Controller (B)**.

## Hardware Wiring

### Host XIAO (B) ↔ Meshtastic XIAO (A)
```
Host D6 (TX)  →  Meshtastic D7 (RX)
Host D7 (RX)  →  Meshtastic D6 (TX)
Host GND      →  Meshtastic GND
```

### OLED → Meshtastic XIAO (Node A)
```
OLED VCC  →  3V3
OLED GND  →  GND
OLED SDA  →  Pin D4
OLED SCL  →  Pin D5

```

### GPS → Host XIAO (Node B)
```
GPS VCC  →  3V3
GPS GND  →  GND
GPS TX   →  Pin D0
GPS RX   →  Pin D1
```

## Meshtastic Configuration (Node A)

**Display Settings:** OLED_SSD1306

**Serial Module:**
- Enabled: `True`
- RX Pin: `44` (D7)
- TX Pin: `43` (D6)
- Baud Rate: `9600`
- Mode: `TEXTMSG`

## Host Code (Node B)

**platformio.ini**
```ini
[env:xiao_esp32s3]
platform = espressif32
board = seeed_xiao_esp32s3
framework = arduino
lib_deps = mikalhart/TinyGPSPlus @ ^1.0.3
monitor_speed = 115200
```

**Key Functions**

Initialize bridge and GPS:
```cpp
MeshSerial.begin(9600, SERIAL_8N1, MESH_RX_PIN, MESH_TX_PIN);
Serial.println("[INIT] Bridge to Radio... OK");
```

Read GPS and parse data:
```cpp
while (GPSSerial.available() > 0) {
    gps.encode(GPSSerial.read());
}
```

Send coordinates every 15 seconds:
```cpp
if (isGpsLocked) {
    MeshSerial.println("GPS: " + String(gps.location.lat(), 6) + 
                                         ", " + String(gps.location.lng(), 6));
} else {
    MeshSerial.println("Scanning for Satellites...");
}
```

## Verification

✓ Serial Monitor: `[RADIO SEND] Scanning for Satellites...`  
✓ OLED Screen: Activity indicator  
✓ Meshtastic App: Messages appear in chat  
✓ Outdoors: Lock acquired → `[GPS] !!! SATELLITE LOCK ACQUIRED !!!`
