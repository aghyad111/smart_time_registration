# System Requirements

## Introduction
This section verifies whether the Smart Time Registration embedded device meets the required system specifications.  
Each requirement is evaluated as compliant ("YES") or not compliant ("NO"), with explanations and code snippets as evidence.

---

## Requirements Overview

| Requirement ID | Requirement | MoSCoW | Compliant |
|----------------|-------------|--------|-----------|
| **EMBRQ#01** | The embedded device acts as a client and sends measured sensor data to the application backend over HTTP or HTTPS. | MUST | **YES** |
| **EMBRQ#02** | The embedded device also acts as a server and receives status messages from the application backend over HTTP or HTTPS. | MUST | **YES** |
| **EMBRQ#03** | The embedded device contains at least two types of input sensors. | MUST | **YES** |
| **EMBRQ#04** | The embedded device contains at least two types of visual and/or sensory outputs. | MUST | **YES** |
| **EMBRQ#05** | The embedded device uses the WifiManager for configuration of SSID and password. | MUST | **YES** |

---

## EMBRQ#01  
### The embedded device acts as a client and sends sensor data to the backend.

**Explanation:**  
The WeMos D1 Mini sends an HTTP POST request to the backend (`post_data.php`) with the scanned RFID UID and the check-in/check-out state.  
This proves the WeMos is functioning as an HTTP client.

**Code:**
```cpp
void sendToServer(String uid, String state) {
  WiFiClient client;
  HTTPClient http;

  http.begin(client, "http://192.168.1.16/backend/post_data.php");
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String postData = "uid=" + uid + "&state=" + state;
  int httpResponseCode = http.POST(postData);
}
```

---

## EMBRQ#02

### The embedded device acts as a server and receives status messages over HTTP.

**Explanation:**
The WeMos D1 Mini exposes an HTTP endpoint `/restart`, which the dashboard can call to remotely trigger a restart.
This satisfies the requirement that the embedded system also acts as a server.

**Code:**

```cpp
ESP8266WebServer server(80);

server.on("/restart", []() {
  server.send(200, "text/plain", "Device restarting...");
  delay(1000);
  ESP.restart();
});

server.begin();
```

---

## EMBRQ#03

### The embedded device contains at least two types of input sensors.

**Explanation:**
This project includes **two distinct input components**, fulfilling the requirement:

1. **RC522 RFID Reader** (type: RFID scanner — digital SPI input)
2. **Physical Push Button** (type: mechanical button — digital GPIO input)
    * Used to manually restart the WeMos through a hardware press.

**Code (RFID Input):**

```cpp
MFRC522 mfrc522(SS_PIN, RST_PIN);

if (!mfrc522.PICC_IsNewCardPresent()) return;
if (!mfrc522.PICC_ReadCardSerial()) return;
```

**Code (Button Input):**

```cpp
#define BUTTON_PIN D4
pinMode(BUTTON_PIN, INPUT_PULLUP);

if (digitalRead(BUTTON_PIN) == LOW) {
  lcd.clear();
  lcd.print("Restarting...");
  delay(800);
  ESP.restart();
}
```

---

## EMBRQ#04

### The device contains at least two types of output components.

**Explanation:**
The embedded device includes the following **two different types of outputs**:

1. **LCD 16x2 I2C Display** — shows employee name and IN/OUT status
2. **Red LED** — lights up for unknown RFID tags (Access Denied)

These represent two different output modalities.

**Code:**

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);
pinMode(LED_RED, OUTPUT);

digitalWrite(LED_RED, HIGH);   // LED output
lcd.print("Checked IN");       // LCD output
```

---

## EMBRQ#05

### The embedded device uses WiFiManager for WiFi configuration.

**Explanation:**
WiFiManager is used to configure the WiFi SSID and password without hardcoding credentials.
If the device cannot connect, it launches an access point named **SmartTime_Config**.

**Code:**

```cpp
WiFiManager wifiManager;

if (!wifiManager.autoConnect("SmartTime_Config")) {
  ESP.restart();
}
```
##  Link to Embedded Program Code (GitLab)

The complete embedded program code for the Smart Time Registration system is stored in the GitLab repository and can be inspected here:

 **[View Embedded Code on GitLab](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/blob/main/web/smart_time_registration.ino?ref_type=heads)**

---

## Summary

| Requirement | Status |
| ----------- | ------ |
| EMBRQ#01    | YES    |
| EMBRQ#02    | YES    |
| EMBRQ#03    | YES    |
| EMBRQ#04    | YES    |
| EMBRQ#05    | YES    |

```



