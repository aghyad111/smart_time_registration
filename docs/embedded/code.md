#  Embedded Code

The full embedded program running on the **WeMos D1 Mini (ESP8266)** controls all hardware interactions of the Smart Time Registration system.
It reads RFID tags, controls LEDs and the LCD screen, sends data to the backend API, and supports both **remote** and **physical** restart.

Your full code is stored in GitLab and can be accessed here:

**[View main embedded code (.ino file)](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/blob/main/docs/embedded/code.md?ref_type=heads)**

This page explains the structure of the code, the goal of each component, and shows the most important parts as highlighted snippets.

---

#  1. Code Overview

The embedded code follows all required **HvA IoT Coding Conventions (CC#01–CC#06)**:

*  Author & license header
*  Consistent indentation
*  No magic numbers (using `#define` or `const`)
*  Clear comments explaining logic
*  Functions split to avoid duplication
*  Consistent naming conventions (`camelCase` & `SCREAMING_SNAKE_CASE`)

The program performs these tasks:

1. Initialize all hardware (LCD, RFID, LED, WiFi, restart server)
2. Wait for RFID tag scans
3. Detect IN / OUT state
4. Send scan results to backend
5. Display feedback on LCD
6. Signal unknown tags
7. Allow restart via

   * Dashboard (`/restart`)
   * Physical button (D4)

---

#  2. Libraries Used

These libraries enable all hardware and communication features:

```cpp
#include <ESP8266WiFi.h>        // WiFi connection
#include <WiFiManager.h>        // Auto SSID/PWD configuration
#include <ESP8266HTTPClient.h>  // HTTP POST requests
#include <ESP8266WebServer.h>   // Web server for /restart endpoint
#include <SPI.h>                // SPI communication
#include <MFRC522.h>            // RFID module
#include <Wire.h>               // I2C communication
#include <LiquidCrystal_I2C.h>  // LCD display
```

---

#  3. Constant Definitions (CC#03)

All Arduino pins and hardware settings use **constants**, not magic numbers.

```cpp
#define SS_PIN        D8
#define RST_PIN       D0
#define LED_RED       D3
#define BUTTON_PIN    D4
#define LCD_ADDR      0x27
#define LCD_COLS      16
#define LCD_ROWS      2
```

These constants improve readability, ensure maintainability, and align with CC#03.

---