#  Technical Documentation — Smart Time Registration

*By Aghyad Othman*

---

## Table of Contents
- [1. Introduction](#1-introduction)
- [2. System Overview](#2-system-overview)
- [3. Technology Choices](#3-technology-choices)
- [4. Blynk Integration](#4-blynk-integration-mobile-monitoring--remote-control)
- [5. Design Choices Explained](#5-design-choices-explained)
- [6. Database Architecture](#6-database-architecture)
- [7. Admin vs Normal User Logic](#7-admin-vs-normal-user-logic-dashboard-authentication-behavior)
- [8. Problems I Encountered and How I Solved Them](#8-problems-i-encountered-and-how-i-solved-them)
- [9. Testing](#9-testing)
- [10. Deployment](#10-deployment-docker)
- [11. Conclusion](#11-conclusion)

## 1. **Introduction**

This technical documentation explains how I built the **Smart Time Registration** project, why I made certain design choices, how the system works, and what problems I faced during development.
The project consists of:

* An **embedded device** (WeMos D1 Mini + RC522 + LCD + restart button)
* A **REST API** in PHP that manages all data
* A **MariaDB database** running in Docker
* A **modern front-end dashboard** made with HTML, CSS, JavaScript and Bootstrap
* A **full Docker setup** that runs Nginx, PHP, MariaDB and phpMyAdmin

My goal was to create a complete IoT system where employees scan an RFID tag to check in or check out, and the data is processed and displayed in real time on a web dashboard.

---

## 2. **System Overview**

Below is an overview of how everything works together:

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

## 3. **Technology Choices**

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

## 4. **Blynk Integration (Mobile Monitoring & Remote Control)**

The Smart Time Registration system also integrates with the **Blynk IoT platform** to provide real-time monitoring and remote control from a mobile phone.
Blynk acts as an additional user interface next to the dashboard, allowing quick access to essential system information.

### Why Blynk Was Added

I chose Blynk because:

* It provides a simple and reliable mobile interface
* It allows remote restart of the device when needed
* It updates instantly when employees scan their RFID tags
* It requires no extra backend work since the embedded code communicates directly with it

This makes the system more flexible and easier to maintain.

---

### **What Blynk Shows in Real Time**

The embedded device sends the following data to Blynk on every scan:

| Virtual Pin | Data Sent                         | Meaning                                  |
| ----------- | --------------------------------- | ---------------------------------------- |
| **V0**      | Name or UID                       | Shows the last scanned person/tag        |
| **V1**      | Status (`IN` or `OUT`)            | Shows whether the user checked IN or OUT |
| **V2**      | Timestamp returned by the backend | Shows when the scan was processed        |

### Example usage from the code:

```cpp
Blynk.virtualWrite(V0, name);
Blynk.virtualWrite(V1, status);
Blynk.virtualWrite(V2, timeValue);
```

---

### **Remote Restart Function (V3)**

The device can also be restarted using a button inside the Blynk mobile app.

```cpp
BLYNK_WRITE(V3) {
  if (param.asInt() == 1) {
    lcd.clear();
    lcd.print("Restarting...");
    delay(RESTART_DELAY);
    ESP.restart();
  }
}
```

This feature is useful when:

* The device becomes unresponsive
* The dashboard restart does not work
* Wi-Fi connection needs to reset

---

### **How Blynk Fits Into the System Architecture**

Blynk extends the system with:

* A **mobile dashboard** for quick access
* **Real-time system feedback** without needing the website
* **Remote device management**
* A more professional IoT experience

It does not replace the main dashboard but complements it with instant visibility.

> Note: The Blynk integration is also explained in the embedded code section, but it is included here as well because it is part of the overall system architecture and influences the design of the web dashboard and backend.

---


## 5. Design Choices Explained

### **API first, front-end second**

All data comes through the API.
The dashboard never touches the database directly.

### Auto-Refresh Logic
The dashboard updates every 5 seconds unless a filter is active.  
This prevents the table from overwriting search results.

```javascript
filterActive = (searchValue !== "" || statusValue !== "ALL");
```

### **Only JSON responses**

Both routes return clean JSON:

* `post_data.php`
* `get_data.php`

No echo text, no HTML, no PHP errors — this follows the rubric for “always JSON”.

### **Timestamp stored in MySQL with NOW()**

But controlled by PHP timezone:

```php
date_default_timezone_set('Europe/Amsterdam');
```

This fixed the 1-hour delay problem.

### Clickable Employee Rows (Admin Only)

When the logged-in user is an admin, table rows become clickable:

```javascript
if (isAdmin) {
    row.addEventListener("click", () => showUserHistory(userId));
}
```

### Remote Restart Feature

Allows restarting the embedded device from the dashboard.

```javascript
fetch("http://192.168.1.133/restart?ts=" + Date.now(), { 
    method: "GET",
    mode: "no-cors"
});
```

### **Physical restart + remote restart**

The system supports:

1. Restart via the dashboard
2. Restart via a physical button on D4

This helps a lot if the device becomes unreachable.

### Use of Bootstrap + Chart.js

Bootstrap was chosen for:

* Clean and responsive layout
* Fast development without writing heavy CSS

Chart.js was chosen for:

* Real-time visualization of IN/OUT activity
* Easy integration with JSON API data


---


## 6. Database Architecture

The Smart Time Registration system uses a simple but well-structured relational database inside MariaDB.  
The database contains three main tables that separate users, RFID tags, and check-in/out records.

### 6.1. `users` Table
Stores the employee profiles.

| Column       | Type        | Purpose                                      |
|--------------|-------------|----------------------------------------------|
| user_id      | INT (PK)    | Unique identifier for each user              |
| name         | VARCHAR     | Employee's name                              |
| email        | VARCHAR     | Optional                                     |
| department   | VARCHAR     | Optional                                     |
| is_admin     | TINYINT(1)  | Defines admin (1) or normal user (0)         |
| created_at   | TIMESTAMP   | When the profile was created                 |

**Why `is_admin` was added:**  
To allow the dashboard to distinguish between admin and normal users and unlock additional features for admins.

```sql
ALTER TABLE users
ADD COLUMN is_admin TINYINT(1) NOT NULL DEFAULT 0;
```

---

### 6.2. `rfid_tags` Table

Links RFID tags to employees.

| Column  | Type     | Purpose                |
| ------- | -------- | ---------------------- |
| tag_id  | INT (PK) | Unique RFID entry      |
| uid     | VARCHAR  | RFID tag UID           |
| user_id | INT (FK) | Links tag to its owner |

---

### 6.3. `checkins` Table

Stores every IN/OUT scan event.

| Column    | Type      | Purpose                             |
| --------- | --------- | ----------------------------------- |
| id        | INT (PK)  | Unique check-in/out record          |
| user_id   | INT (FK)  | User performing the scan            |
| status    | VARCHAR   | “IN” or “OUT”                       |
| timestamp | TIMESTAMP | Stored in Europe/Amsterdam timezone |

---

### Why this design works

* Clear relational structure
* API can fetch “latest status per employee” easily
* Admins can retrieve complete history
* Easily extendable for roles, permissions, or more sensors


---

## 7. Admin vs Normal User Logic (Dashboard Authentication Behavior)

The dashboard includes different functionality depending on whether the logged-in user is an admin or a normal user.  
This logic is based on the `is_admin` field returned by the API.

### Admin Detection
The backend includes `is_admin` in the login or RFID response:

```json
{
  "user": "Aghyad",
  "status": "IN",
  "is_admin": 1
}
```

Frontend logic:

```javascript
if (loggedInUser.is_admin == 1) {
    enableAdminMode();
}
```

---

### Admin Capabilities

Admins can:

* Click an employee name to view full history
* Access extended filtering options
* View more detailed check-in/out data
* Perform device restart from the dashboard

---

### Normal User Capabilities

Normal users can:

* View the main dashboard
* See all latest statuses
* **Cannot** click employee names
* **Cannot** see full history

---

### Why this feature was added

* Makes the system more realistic and scalable
* Prevents normal users from viewing other employees' full history
* Allows controlled access without building a login page

---


## 8. Problems I Encountered and How I Solved Them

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

## 9. Testing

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

##  10. Deployment (Docker)

Deployment is simple:

```bash
docker-compose down
docker-compose up --build -d
```

My system runs on:

* **[http://localhost](http://localhost)** → dashboard
* **[GET — get_data.php](http://localhost/backend/get_data.php)** → returns latest statuses and full history in JSON
* **[POST — post_data.php](http://localhost/backend/post_data.php)** → receives UID + IN/OUT state from the embedded device


Docker makes the system identical on every laptop.

---


## 11. Conclusion

The Smart Time Registration system allowed me to bring together everything I learned in the IoT minor: embedded programming, backend development, databases, Docker, and modern web interfaces.
Throughout this project I designed and built a complete end-to-end system that starts with an RFID scan on the hardware and ends with real-time visual feedback on both the dashboard and the Blynk mobile app.

The project helped me understand how to structure a REST API, how to work with JSON-based communication, how to design a relational database, and how to run multiple services using Docker in a stable and repeatable way. I also learned how to debug hardware issues, handle timezones, and test both embedded and web components in a structured manner.

By combining the WeMos device, PHP backend, MariaDB, and the dashboard, I created a system that is reliable, extendable, and easy to maintain. The integration with Blynk added an extra professional layer by enabling mobile monitoring and remote control.

Overall, this project strengthened my skills as an IoT developer and gave me practical experience in making technical design choices, solving real problems, and building a system that meets the requirements of the HvA rubric while still functioning as a realistic product.


---

