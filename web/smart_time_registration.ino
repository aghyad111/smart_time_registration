/*
  Author: Aghyad Othman
  Student Number: 500833939
  File: smart_time_registration.ino
  Project: Smart Time Registration (IoT Minor)
  Goal: Program for RFID-based time registration using ESP8266, RC522, LCD, Blynk, HTTP backend, and restart controls
  License: MIT License

  Smart Time Registration – Full System (With Physical Restart Button + Blynk)
  --------------------------------------------------------------------
  - Reads RFID tag UID via RC522
  - Alternates between Checked IN / OUT
  - Sends UID + state to backend
  - Displays user info or warnings on LCD
  - Red LED for unknown tags
  - Restart via:
      ✔ Dashboard button (/restart)
      ✔ Physical restart button (D3)
      ✔ Blynk mobile app button (V3)
*/

// ==================================================
// CONSTANTS
// ==================================================
#define STARTUP_DELAY        1500
#define WIFI_FAIL_DELAY      2000
#define WIFI_SUCCESS_DELAY   1200
#define UNKNOWN_TAG_DELAY    2000
#define RESTART_DELAY        500
#define ARRAY_SIZE           10

#define LCD_ORG_X            0
#define LCD_ORG_Y            0

// =================== BLYNK ===================
#define BLYNK_TEMPLATE_ID "TMPL4VyYfuoFF"
#define BLYNK_TEMPLATE_NAME "SmartTimeReg"
#define BLYNK_AUTH_TOKEN "bcl45e0nuVJ3Z5pf9z0_qnpya9ZZ3T_1"

#include <BlynkSimpleEsp8266.h>
// =============================================

#include <ESP8266WiFi.h>
#include <WiFiManager.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WebServer.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// === Mini Web Server for Restart Feature ===
ESP8266WebServer server(80);

// === LCD (I2C) ===
LiquidCrystal_I2C lcd(0x27, 16, 2);

// === RC522 Pins (WeMos D1 Mini) ===
#define SS_PIN  D8
#define RST_PIN D0
MFRC522 mfrc522(SS_PIN, RST_PIN);

// === LED pin ===
#define LED_RED D4

// === Physical Restart Button ===
#define RESTART_BUTTON D3   // Button between D3 and GND

// === Tracking Scanned Tags ===
String knownUIDs[ARRAY_SIZE];
bool isCheckedIn[ARRAY_SIZE];
int tagCount = 0;

// === Backend URL ===
const char* serverName = "http://192.168.1.16/backend/post_data.php";

// ===================================================================
// SETUP
// ===================================================================
void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();

  // LED
  pinMode(LED_RED, OUTPUT);
  digitalWrite(LED_RED, LOW);

  // Restart button
  pinMode(RESTART_BUTTON, INPUT_PULLUP);

  // LCD init
  lcd.begin();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(LCD_ORG_X, LCD_ORG_Y);
  lcd.print("Smart Time Reg.");
  lcd.setCursor(LCD_ORG_X, LCD_ORG_Y + 1);
  lcd.print("Initializing...");
  delay(STARTUP_DELAY);

  // WiFi Manager
  WiFiManager wifiManager;
  if (!wifiManager.autoConnect("SmartTime_Config")) {
    lcd.clear();
    lcd.print("WiFi failed!");
    delay(WIFI_FAIL_DELAY);
    ESP.restart();
  }

  lcd.clear();
  lcd.print("WiFi Connected");
  delay(WIFI_SUCCESS_DELAY);

  // =================== BLYNK CONNECT ===================
  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect(2000);  // Avoid blocking if offline
  // ======================================================

  // === Restart endpoint (dashboard) ===
  server.on("/restart", []() {
    server.send(200, "text/plain", "Device restarting...");
    lcd.clear();
    lcd.print("Restarting...");
    delay(RESTART_DELAY);
    ESP.restart();
  });
  server.begin();

  lcd.clear();
  lcd.print("Scan RFID Tag...");
}

// ===================================================================
// LOOP
// ===================================================================
void loop() {
  Blynk.run();           // Required for Blynk
  server.handleClient(); // Handles dashboard restart requests

  // === Physical restart button ===
  if (digitalRead(RESTART_BUTTON) == LOW) {
    lcd.clear();
    lcd.print("Restarting...");
    delay(RESTART_DELAY);
    ESP.restart();
  }

  // RFID check
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  // Read UID
  String uidString = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) uidString += "0";
    uidString += String(mfrc522.uid.uidByte[i], HEX);
  }
  uidString.toUpperCase();

  Serial.print("UID: ");
  Serial.println(uidString);

  lcd.clear();
  lcd.print("Tag:");
  lcd.setCursor(LCD_ORG_X, LCD_ORG_Y + 1);
  lcd.print(uidString);

  // IN / OUT logic
  String state = handleCheckInOut(uidString);

  // Send to backend + update Blynk
  sendToServer(uidString, state);

  mfrc522.PICC_HaltA();
  delay(UNKNOWN_TAG_DELAY);
  lcd.clear();
  lcd.print("Scan next tag...");
}

// ===================================================================
// CHECK-IN / OUT LOGIC
// ===================================================================
String handleCheckInOut(String uid) {
  int index = findTagIndex(uid);

  if (index == -1) {
    knownUIDs[tagCount] = uid;
    isCheckedIn[tagCount] = true;
    tagCount++;
    return "IN";
  }

  isCheckedIn[index] = !isCheckedIn[index];
  return isCheckedIn[index] ? "IN" : "OUT";
}

int findTagIndex(String uid) {
  for (int i = 0; i < tagCount; i++) {
    if (knownUIDs[i] == uid) return i;
  }
  return -1;
}

// ===================================================================
// SEND TO BACKEND + SEND TO BLYNK
// ===================================================================
void sendToServer(String uid, String state) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi Error!");
    lcd.clear();
    lcd.print("WiFi Error!");
    return;
  }

  WiFiClient client;
  HTTPClient http;

  Serial.println("[HTTP] Connecting to backend...");
  Serial.println(serverName);

  http.begin(client, serverName);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String postData = "uid=" + uid + "&state=" + state;

  Serial.print("[HTTP] POST data: ");
  Serial.println(postData);

  int httpResponseCode = http.POST(postData);

  Serial.print("[HTTP] Response Code: ");
  Serial.println(httpResponseCode);

  String response = http.getString();

  Serial.print("[HTTP] Response: ");
  Serial.println(response);

  lcd.clear();

  // Unknown tag
  if (response.indexOf("Unknown RFID tag") != -1) {
    digitalWrite(LED_RED, HIGH);
    lcd.print("Unknown Tag!");
    lcd.setCursor(LCD_ORG_X, LCD_ORG_Y + 1);
    lcd.print("Access Denied");

    Blynk.virtualWrite(V0, uid);
    Blynk.virtualWrite(V1, "UNKNOWN");
    Blynk.virtualWrite(V2, "Unknown tag detected");

    delay(UNKNOWN_TAG_DELAY);
    digitalWrite(LED_RED, LOW);
    return;
  }

  // Known tag
  String name = getValue(response, "\"user\":\"", "\"");
  String status = getValue(response, "\"status\":\"", "\"");

  Serial.print("Extracted name: ");
  Serial.println(name);

  Serial.print("Extracted status: ");
  Serial.println(status);

  digitalWrite(LED_RED, LOW);

  lcd.print(name);
  lcd.setCursor(LCD_ORG_X, LCD_ORG_Y + 1);
  lcd.print("Checked ");
  lcd.print(status);

  Blynk.virtualWrite(V0, name);
  Blynk.virtualWrite(V1, status);

  String timeValue = getValue(response, "\"time\":\"", "\"");
  Blynk.virtualWrite(V2, timeValue);

  delay(UNKNOWN_TAG_DELAY);
}

// ===================================================================
// STRING HELPER
// ===================================================================
String getValue(String data, String key1, String key2) {
  int start = data.indexOf(key1);
  if (start == -1) return "";
  start += key1.length();
  int end = data.indexOf(key2, start);
  if (end == -1) return "";
  return data.substring(start, end);
}

// ===================================================================
// BLYNK RESTART BUTTON (V3)
// ===================================================================
BLYNK_WRITE(V3) {
  int v = param.asInt();
  if (v == 1) {
    lcd.clear();
    lcd.print("Restarting...");
    delay(RESTART_DELAY);
    ESP.restart();
  }
}
