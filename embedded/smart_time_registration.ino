/*
  Smart Time Registration – Full System (With Physical Restart Button)
  --------------------------------------------------------------------
  - Reads RFID tag UID via RC522
  - Alternates between Checked IN / OUT
  - Sends UID + state to backend
  - Displays user info or warnings on LCD
  - Red LED for unknown tags
  - Restart via:
      ✔ Dashboard button (HTTP endpoint /restart)
      ✔ Physical restart push button on D3
*/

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
String knownUIDs[10];
bool isCheckedIn[10];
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
  pinMode(RESTART_BUTTON, INPUT_PULLUP);  // IMPORTANT

  lcd.begin();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smart Time Reg.");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);

  // WiFi Manager
  WiFiManager wifiManager;
  if (!wifiManager.autoConnect("SmartTime_Config")) {
    lcd.clear();
    lcd.print("WiFi failed!");
    delay(2000);
    ESP.restart();
  }

  lcd.clear();
  lcd.print("WiFi Connected");
  delay(1500);

  // === Restart endpoint (dashboard) ===
  server.on("/restart", []() {
    server.send(200, "text/plain", "Device restarting...");
    lcd.clear();
    lcd.print("Restarting...");
    delay(1500);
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
  server.handleClient();  // For dashboard restart

  // === PHYSICAL RESTART BUTTON ===
  if (digitalRead(RESTART_BUTTON) == LOW) {
    lcd.clear();
    lcd.print("Restarting...");
    delay(500);
    ESP.restart();
  }

  // RFID handling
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
  lcd.print("Tag detected:");
  lcd.setCursor(0, 1);
  lcd.print(uidString);

  // IN / OUT
  String state = handleCheckInOut(uidString);

  // Send to backend
  sendToServer(uidString, state);

  mfrc522.PICC_HaltA();
  delay(2000);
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
// SEND TO BACKEND
// ===================================================================
void sendToServer(String uid, String state) {
  if (WiFi.status() != WL_CONNECTED) {
    lcd.clear();
    lcd.print("WiFi Error!");
    return;
  }

  WiFiClient client;
  HTTPClient http;
  http.begin(client, serverName);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String postData = "uid=" + uid + "&state=" + state;
  int code = http.POST(postData);
  String response = http.getString();

  lcd.clear();

  // Unknown tag
  if (response.indexOf("Unknown RFID tag") != -1) {
    digitalWrite(LED_RED, HIGH);
    lcd.print("Unknown Tag!");
    lcd.setCursor(0, 1);
    lcd.print("Access Denied");
    delay(2000);
    digitalWrite(LED_RED, LOW);
    return;
  }

  // Known tag
  String name = getValue(response, "\"user\":\"", "\"");
  String status = getValue(response, "\"status\":\"", "\"");

  digitalWrite(LED_RED, LOW);

  lcd.print(name);
  lcd.setCursor(0, 1);
  lcd.print("Checked ");
  lcd.print(status);

  delay(2000);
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
