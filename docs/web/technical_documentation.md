# # 📘 Technical Documentation — Smart Time Registration

*By Aghyad Othman*

---

## 1. Introduction

This technical documentation explains how I built the **Smart Time Registration** project, why I made certain design choices, how the system works, and what problems I faced during development.
The project consists of:

* An **embedded device** (WeMos D1 Mini + RC522 + LCD + restart button)
* A **REST API** in PHP that manages all data
* A **MariaDB database** running in Docker
* A **modern front-end dashboard** made with HTML, CSS, JavaScript and Bootstrap
* A **full Docker setup** that runs Nginx, PHP, MariaDB and phpMyAdmin

My goal was to create a complete IoT system where employees scan an RFID tag to check in or check out, and the data is processed and displayed in real time on a web dashboard.

---

## 2. System Overview

Below is a simple overview of how everything works together:

```
RFID Tag → WeMos D1 Mini → PHP REST API → MariaDB → Front-end Dashboard
```

* The WeMos reads the RFID tag
* Sends the UID + IN/OUT status to the backend
* The backend validates the tag, stores the log, and returns JSON
* The dashboard fetches the data every few seconds
* The database stores all check-ins and check-outs

Everything in the system is separated clearly, and the only way to access the database is through the API, which fits the HvA rubric for web applications.

---

## 3. Technology Choices

### **Embedded Device (WeMos D1 Mini ESP8266)**

I selected the WeMos because:

* It has built-in Wi-Fi
* It is very cheap and small
* It is easy to program in Arduino IDE
* It has stable libraries available (MFRC522, WiFiManager, LCD I2C)

### **RFID Module (RC522)**

* Works well with SPI
* Supported by the Arduino ecosystem
* Very fast at reading tags

### **REST API in PHP**

PHP was required by the assignment, but I also chose it because:

* Easy to connect with MariaDB
* Simple to generate JSON responses
* Lightweight and works on Nginx/PHP-FPM
* Fits perfectly inside Docker

### **Docker**

Docker was one of the best design choices.
I used separate containers for:

* **nginx**
* **php**
* **mariadb**
* **phpmyadmin**
* **tunnel service**

Why Docker?

* Same setup on any laptop
* No problems with local installations
* Easy to rebuild the whole system
* Safe separation between services

### **Frontend (HTML + CSS + JavaScript + Bootstrap + Chart.js)**

Why I used these:

* Clean layout and mobile responsive
* Modern UI without too much custom CSS
* Chart.js for real-time statistics
* Easy to maintain
* Fits the rubric for “modern website”

---

## 4. Design Choices Explained

### **✔ API first, front-end second**

All data comes through the API.
The dashboard never touches the database directly.

### **✔ Only JSON responses**

Both routes return clean JSON:

* `post_data.php`
* `get_data.php`

No echo text, no HTML, no PHP errors — this follows the rubric for “always JSON”.

### **✔ Timestamp stored in MySQL with NOW()**

But controlled by PHP timezone:

```php
date_default_timezone_set('Europe/Amsterdam');
```

This fixed the 1-hour delay problem.

### ✔ Auto-refresh disabled during filtering

Normally the table refreshes every 5 seconds, but that broke the filters.
So I added:

```js
let filterActive = false;
```

When a filter is active → auto-refresh pauses.

### ✔ Physical restart + remote restart

The system supports:

1. Restart via the dashboard
2. Restart via a physical button on D4

This helps a lot if the device becomes unreachable.

---

## 5. Problems I Encountered and How I Solved Them

I want to document these honestly because they helped me improve the project.

---

###   Problem 1 — Timestamps were 1 hour wrong

**Cause:** Docker containers run in UTC by default.
**Fix:** Added timezone inside PHP script.

```php
date_default_timezone_set('Europe/Amsterdam');
```

---

###   Problem 2 — RC522 pins blocked after desoldering

I removed the pins incorrectly and the solder closed the holes.
**Solution:**
I used a solder pump and extra flux to reopen all holes before adding new header pins.

---

###   Problem 3 — Docker MariaDB timezone was wrong

Even after fixing the backend timezone, MariaDB still wrote UTC.
**Fix:** Mounted system timezone into the container:

```yaml
- /etc/localtime:/etc/localtime:ro
```

Now everything matches Amsterdam time.

---

###   Problem 4 — Port 80 conflict between Windows Apache and Docker Nginx

XAMPP Apache was running on my laptop.
Docker Nginx couldn’t start.

**Fix:**
Stopped Windows Apache from *services.msc* and freed port 80.

---

###   Problem 5 — Auto-refresh broke table filters

When I typed a name in the search bar, the fetch loop overwrote the table.

**Fix:**
Added a flag:

```js
filterActive = (searchValue !== "" || statusValue !== "ALL");
```

Now filtering is perfect.

---

###   Problem 6 — Browser CORS blocked device restart

When clicking “Restart Device”, Firefox blocked the request.
**Fix:**
Used:

```js
mode: "no-cors"
```

Now the request goes through without warnings.

---

###   Problem 7 — Some RFID scans returned blank values

Sometimes the UID string came back corrupted.

**Fix:**
Added padding for bytes:

```cpp
uidString += (mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
```

---

###   Problem 8 — LCD text not clear

The display was very dim.

**Fix:**
Switched LCD from **3.3V → 5V**
The display became perfectly readable.

---

##  6. Testing

I tested the full system several times:

### **Embedded Testing**

* Multiple RFID scans
* Tested IN/OUT toggling
* Tested remote restart
* Tested physical button restart
* Tested WiFiManager reconnects

### **Backend Testing**

* Manual testing of unknown tag
* Missing UID
* Missing state
* Wrong method
* Valid request

All tests returned JSON correctly.

### **Frontend Testing**

* Tested filters
* Tested sorting
* Tested chart updates
* Tested dark/light mode
* Tested data refresh with real RFID scans

Everything worked stable.

---

##  7. Deployment (Docker)

Deployment is simple:

```bash
docker-compose down
docker-compose up --build -d
```

My system runs on:

* **[http://localhost](http://localhost)** → dashboard
* **/backend/get_data.php** → status and history
* **/backend/post_data.php** → device messages

Docker makes the system identical on every laptop.

---

##  8. Conclusion

This project taught me:

* How to build a full IoT pipeline
* How to structure a PHP REST API correctly
* How to manage a multi-container Docker environment
* How to create a modern responsive dashboard
* How to debug hardware issues
* How to design and test a relational database

I tried to followed all important information from the **HvA rubric** by:

* Using modern front-end development
* Returning JSON-only API responses
* Using Docker fully
* Documenting all design choices
* Explaining technology decisions
* Using clean code conventions
* Testing the whole application properly

This documentation covers everything needed to understand, maintain, and continue this system.

---

