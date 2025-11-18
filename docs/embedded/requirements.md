# System Requirements

## Introduction
This section verifies whether the Smart Time Registration embedded device meets the required system specifications.  
Each requirement is evaluated as compliant ("YES") or not compliant ("NO"), with explanations and code snippets as evidence.

## Requirements Overview

| Requirement ID | Requirement | MoSCoW | Compliant |
|----------------|-------------|--------|-----------|
| EMBRQ#01 | The embedded device acts as a client and sends measured sensor data to the application backend over http or https. | MUST | YES |
| EMBRQ#02 | The embedded device also acts as a server and receives status messages from the application backend over http or https. | MUST | YES |
| EMBRQ#03 | The embedded device contains at least two types of input sensors. | MUST | NO |
| EMBRQ#04 | The embedded device contains at least two types of visual and/or sensory outputs. | MUST | YES |
| EMBRQ#05 | The embedded device uses the WifiManager for configuration of SSID and password. | MUST | YES |

---

## EMBRQ#01  
### The embedded device acts as a client and sends sensor data to the backend.

Explanation:  
The WeMos D1 Mini sends an HTTP POST request to the backend (`post_data.php`) with the scanned RFID UID and the check-in/check-out state. This makes the WeMos act as a client.

Code:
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

Explanation:
The WeMos exposes a `/restart` endpoint, allowing the dashboard to remotely trigger a restart. This proves the device also acts as a server.


Code:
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

Explanation:
The embedded device uses the following input component:

* RC522 RFID reader (input sensor)

Code:

```cpp
MFRC522 mfrc522(SS_PIN, RST_PIN);

if (!mfrc522.PICC_IsNewCardPresent()) return;
if (!mfrc522.PICC_ReadCardSerial()) return;
```

---

## EMBRQ#04

### The device contains at least two types of output components.

Explanation:
The embedded device uses:

* LCD 16x2 I2C display
* Red LED indicator

Code:

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);
pinMode(LED_RED, OUTPUT);

digitalWrite(LED_RED, HIGH);
```

---

## EMBRQ#05

### The embedded device uses WiFiManager for WiFi configuration.

Explanation:
WiFiManager is used to set SSID and password without hardcoding network credentials. If no network is found, an access point is started.

Code:

```cpp
WiFiManager wifiManager;

if (!wifiManager.autoConnect("SmartTime_Config")) {
  ESP.restart();
}
```

---

## Summary

| Requirement | Status |
| ----------- | ------ |
| EMBRQ#01    | YES    |
| EMBRQ#02    | YES    |
| EMBRQ#03    | NO    |
| EMBRQ#04    | YES    |
| EMBRQ#05    | YES    |

```




