/*
  Smart Time Registration – Check-in / Check-out Logic (with LCD + LED)
  ---------------------------------------------------------------------
  - Reads RFID tag UID via RC522
  - Alternates between Checked IN / OUT per tag
  - Sends UID + state to backend (post_data.php)
  - Displays user info or warnings on LCD
  - Turns on red LED if tag is unregistered
*/

#include <ESP8266WiFi.h>
#include <WiFiManager.h>
#include <ESP8266HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// === LCD settings (I2C) ===
LiquidCrystal_I2C lcd(0x27, 16, 2); // replace with your address
// === RC522 Pins (WeMos D1 Mini) ===
#define SS_PIN  D8
#define RST_PIN D0

MFRC522 mfrc522(SS_PIN, RST_PIN);

// === LED pin (for unregistered users) ===
#define LED_RED D3

// === Variables ===
String knownUIDs[10];
bool isCheckedIn[10];
int tagCount = 0;

// === Backend URL ===
const char* serverName = "http://192.168.1.16/iot-herkansing-aghyad-othman/web/backend/post_data.php";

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

  // --- WiFi Manager ---
  WiFiManager wifiManager;
  if (!wifiManager.autoConnect("SmartTime_Config")) {
    Serial.println("⚠️ WiFi connect failed. Restarting...");
    lcd.clear();
    lcd.print("WiFi failed!");
    delay(2000);
    ESP.restart();
  }

  Serial.println("✅ WiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.print("WiFi Connected!");
  lcd.setCursor(0, 1);
  lcd.print("Ready to scan...");
  delay(1500);
  lcd.clear();
  lcd.print("Scan RFID Tag...");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  // Get UID
  String uidString = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    uidString += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    uidString += String(mfrc522.uid.uidByte[i], HEX);
  }
  uidString.toUpperCase();

  Serial.println();
  Serial.print("🪪 Tag detected! UID: ");
  Serial.println(uidString);

  lcd.clear();
  lcd.print("Tag detected:");
  lcd.setCursor(0, 1);
  lcd.print(uidString);

  String state = handleCheckInOut(uidString);

  // --- Send to backend ---
  sendToServer(uidString, state);

  mfrc522.PICC_HaltA();
  delay(3000);
  lcd.clear();
  lcd.print("Scan next tag...");
}

// === Check-in / Check-out logic ===
String handleCheckInOut(String uid) {
  int index = findTagIndex(uid);
  String state;

  if (index == -1) {
    knownUIDs[tagCount] = uid;
    isCheckedIn[tagCount] = true;
    tagCount++;
    state = "IN";
    Serial.println("✅ User checked IN (new tag detected)");
  } else {
    isCheckedIn[index] = !isCheckedIn[index];
    state = isCheckedIn[index] ? "IN" : "OUT";
    Serial.print("🚪 User checked ");
    Serial.println(state);
  }

  return state;
}

// === Find tag index ===
int findTagIndex(String uid) {
  for (int i = 0; i < tagCount; i++) {
    if (knownUIDs[i] == uid) {
      return i;
    }
  }
  return -1;
}

// === Send UID + state to backend ===
void sendToServer(String uid, String state) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️ WiFi not connected. Skipping backend update...");
    lcd.clear();
    lcd.print("WiFi Error!");
    return;
  }

  WiFiClient client;
  HTTPClient http;

  Serial.println("🌐 Sending data to backend...");
  http.begin(client, serverName);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String postData = "uid=" + uid + "&state=" + state;
  int httpResponseCode = http.POST(postData);

  lcd.clear();

  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.print("✅ Server response: ");
    Serial.println(response);

    if (response.indexOf("Unknown") != -1) {
      // Turn on LED to signal unregistered tag
      digitalWrite(LED_RED, HIGH);
      lcd.print("Unknown Tag!");
      lcd.setCursor(0, 1);
      lcd.print("Access Denied");

      // Keep LED on for 3 seconds, then turn it off
      delay(3000);
      digitalWrite(LED_RED, LOW);
      lcd.clear();
      lcd.print("Scan next tag...");
    } else {
      // Registered user
      digitalWrite(LED_RED, LOW);
      String name = getValue(response, "\"user\":\"", "\"");
      String status = getValue(response, "\"status\":\"", "\"");

      lcd.print(name);
      lcd.setCursor(0, 1);
      lcd.print("Checked ");
      lcd.print(status);
  }


  } else {
    Serial.print("❌ Error sending POST: ");
    Serial.println(httpResponseCode);
    lcd.print("Server Error!");
  }

  http.end();
}

// === Helper: Extract value between keys ===
String getValue(String data, String key1, String key2) {
  int start = data.indexOf(key1);
  if (start == -1) return "";
  start += key1.length();
  int end = data.indexOf(key2, start);
  if (end == -1) return "";
  return data.substring(start, end);
}
