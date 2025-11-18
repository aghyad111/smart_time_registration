/*
  Smart Time Registration – Full System (With Direct Restart Server)
  -------------------------------------------------------------------
  - Reads RFID tag UID via RC522
  - Alternates between Checked IN / OUT
  - Sends UID + state to backend
  - Displays user info or warnings on LCD
  - Red LED for unknown tags
  - NEW: Restart handled DIRECTLY by WeMos via /restart route
*/

#include <ESP8266WiFi.h>
#include <WiFiManager.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WebServer.h>   // NEW for restart server
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// === Mini Web Server for Restart Feature ===
ESP8266WebServer server(80);

// === LCD settings (I2C) ===
LiquidCrystal_I2C lcd(0x27, 16, 2);

// === RC522 Pins (WeMos D1 Mini) ===
#define SS_PIN  D8
#define RST_PIN D0
MFRC522 mfrc522(SS_PIN, RST_PIN);

// === LED pin ===
#define LED_RED D3

// === Tracking Scanned Tags ===
String knownUIDs[10];
bool isCheckedIn[10];
int tagCount = 0;

// === Backend URL ===
const char* serverName  = "http://192.168.1.16/backend/post_data.php";

// ===================================================================
// SETUP
// ===================================================================
void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();

  pinMode(LED_RED, OUTPUT);
  digitalWrite(LED_RED, LOW);

  lcd.begin();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smart Time Reg.");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);

  // === WiFi Manager ===
  WiFiManager wifiManager;
  if (!wifiManager.autoConnect("SmartTime_Config")) {
    Serial.println("⚠️ WiFi fail → Restart");
    lcd.clear();
    lcd.print("WiFi failed!");
    delay(2000);
    ESP.restart();
  }

  Serial.println("WiFi OK");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.print("WiFi Connected!");
  lcd.setCursor(0, 1);
  lcd.print("Ready to scan...");
  delay(1500);

  // === Restart endpoint ===
  server.on("/restart", []() {
    Serial.println("🔄 Restart requested via dashboard");
    server.send(200, "text/plain", "Device restarting...");
    lcd.clear();
    lcd.print("Restarting...");
    delay(2000);
    ESP.restart();
  });

  server.begin();
  Serial.println("Restart server ready");

  lcd.clear();
  lcd.print("Scan RFID Tag...");
}

// ===================================================================
// LOOP
// ===================================================================
void loop() {
  server.handleClient();   // IMPORTANT for restart endpoint

  // RFID handling
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  // Read UID
  String uidString = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    uidString += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    uidString += String(mfrc522.uid.uidByte[i], HEX);
  }
  uidString.toUpperCase();

  Serial.println();
  Serial.print("🪪 UID: ");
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
  delay(3000);
  lcd.clear();
  lcd.print("Scan next tag...");
}

// ===================================================================
// HANDLE CHECK-IN / OUT
// ===================================================================
String handleCheckInOut(String uid) {
  int index = findTagIndex(uid);
  String state;

  if (index == -1) {
    knownUIDs[tagCount] = uid;
    isCheckedIn[tagCount] = true;
    tagCount++;
    state = "IN";
    Serial.println("New tag → IN");
  } else {
    isCheckedIn[index] = !isCheckedIn[index];
    state = isCheckedIn[index] ? "IN" : "OUT";
    Serial.print("User checked ");
    Serial.println(state);
  }

  return state;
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
    Serial.println("WiFi lost");
    lcd.clear();
    lcd.print("WiFi Error!");
    return;
  }

  WiFiClient client;
  HTTPClient http;

  http.begin(client, serverName);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String postData = "uid=" + uid + "&state=" + state;
  int httpResponseCode = http.POST(postData);

  lcd.clear();

  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.print("Response: ");
    Serial.println(response);

    if (response.indexOf("Unknown") != -1) {
      digitalWrite(LED_RED, HIGH);
      lcd.print("Unknown Tag!");
      lcd.setCursor(0, 1);
      lcd.print("Access Denied");
      delay(3000);
      digitalWrite(LED_RED, LOW);
      lcd.clear();
      lcd.print("Scan next tag...");
    } else {
      digitalWrite(LED_RED, LOW);

      String name = getValue(response, "\"user\":\"", "\"");
      String status = getValue(response, "\"status\":\"", "\"");

      lcd.print(name);
      lcd.setCursor(0, 1);
      lcd.print("Checked ");
      lcd.print(status);
    }

  } else {
    Serial.print("POST ERROR: ");
    Serial.println(httpResponseCode);
    lcd.print("Server Error!");
  }

  http.end();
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
