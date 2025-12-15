# System Architecture

## Introduction

The **System Architecture Diagram** of the **Smart Time Registration** project provides a complete overview of how all hardware, software, and network components work together to form a functional Internet of Things (IoT) system.

It visualizes the relationships between the **embedded device**, **web application**, **database**, and **network subsystems**, showing data flows through the system - from the moment an RFID tag is scanned, to logging and displaying the employee's check-in or check-out status on the web dashboard.

This diagram serves as a blueprint for understanding, maintaining, and expanding the system in future development stages (e.g., cloud integration or Blynk app monitoring).


## Legenda

| **Symbol / Color** | **Meaning** | **Example in Diagram** |
|---------------------|-------------|-------------------------|
| 🔷 **Light Blue Rectangle** | Represents a **hardware subsystem** or **physical device** used in the project. | *WeMos D1 Mini, RC522 RFID Reader, LCD Display, Red LED, Router, Host PC* |
| 🟩 **Light Green Rounded Rectangle** | Represents a **software subsystem** or **logical software component** responsible for processing, interface, or backend logic. | *PHP Backend Module, Web Dashboard (Frontend), Arduino Firmware Code* |
| 🟦 **Blue Gradient Box (Subsystem Frame)** | Groups related hardware and software components into a single **functional subsystem**. | *Embedded System (WeMos D1 Mini), Web Server (docker container (Nginx))* |
| 🟨 **Yellow Cylinder** | Represents a **database system** for storing and retrieving structured data. | *MySQL Database (users, rfid_tags, checkins)* |
| 🌐 **Globe Symbol** | Represents the **Internet or Data Transfer layer**, used for communication between local and external systems (future Blynk integration). | *Internet (HTTPS/MQTT)* |
| 💻 **Computer Icon** | Represents the **end user’s web interface**, accessible via a local browser. | *User accessing dashboard via HTTP* |
| 📱 **Mobile Device Icon** | Represents the **Blynk App** used for remote monitoring of the system (future integration). | *Blynk App (HTTPS/MQTT)* |
| 🧩 **Arrows** | Indicate **data direction** and **communication protocols** between subsystems. | *SPI, I²C, GPIO, HTTP, MySQL, TCP/IP, HTTPS/MQTT* |
| 🟠 **Orange Arrows** | Represent **hardware-level communication** between WeMos and peripheral devices. | *SPI (RC522), I²C (LCD), GPIO (LED)* |
| 🔵 **Blue Arrows** | Represent **web-based data exchange** using HTTP or HTTPS. | *HTTP POST (UID + State) between WeMos and PHP Backend* |
| 🟢 **Green Arrows** | Represent **WiFi (TCP/IP)** connections between local network components. | *WeMos ↔ Router ↔ Host PC* |
| 🔴 **Red Arrows** | Represent **database communication** between backend and MySQL. | *MySQL (Port 3306)* |

---


## System Architecture Diagram


![System Architecture – Smart Time Registration](assets/Activity_diagram(4).jpeg)


## Explanation of Components

### Embedded System Subsystem (WeMos D1 Mini)
This subsystem handles the **data collection and device control** part of the IoT system.  
It reads RFID tags and controls the output indicators based on the backend response.

**Hardware Components:**

  - **WeMos D1 Mini (ESP8266):** The microcontroller that connects to Wi-Fi and runs the embedded logic.  
  - **RC522 RFID Reader (Input):** Detects and reads unique RFID tag IDs from employee cards.  
  - **LCD 16x2 I2C Display (Output):** Displays employee name and check-in/out status.  
  - **Red LED (Output):** Lights up when an unregistered tag is detected (Access Denied).  

**Software Components:**

  - **C/C++ Arduino Program:** Contains the check-in/out logic and communication with backend.  
  - **ESP8266 WiFi + HTTPClient Libraries:** Enable Wi-Fi connectivity and HTTP requests.  
  - **MFRC522 Library:** Handles RFID reading and UID extraction.  
  - **LiquidCrystal_I2C Library:** Displays information on the LCD screen.  


**Communication Protocols:**

  - **SPI:** Between WeMos D1 Mini and RC522 RFID Reader.  
  - **I²C:** Between WeMos D1 Mini and LCD Display.  
  - **GPIO:** Used to control the Red LED indicator.  
  - **HTTP (Port 80):** For sending UID and status to the backend.  
  - **TCP/IP over WiFi:** For network connection via the local access point.  


##  Web Server Subsystem (Docker Environment)

### Docker Services
| Container | Description |
|-----------|-------------|
| nginx | Serves frontend and proxies PHP requests |
| php (php-fpm) | Executes all backend PHP scripts |
| mariadb | Stores user, RFID, and attendance data |
| phpmyadmin | Web interface for managing the database |
| tunnel | Optional public tunnel for remote access |


#  3. Backend API (PHP-FPM Container)

All backend logic is contained in the `web/backend/` directory.

## 3.1 Backend Files

### ✔ `post_data.php`

  - Receives UID + state (`IN` or `OUT`) from WeMos  
  - Validates the RFID tag via `rfid_tags` table  
  - Inserts a new record into `checkins`  
  - Returns JSON response (user, status, message)

### ✔ `get_data.php`

  - Returns:
    - Latest status per employee  
    - Full history for the dashboard  
  - Aggregates and formats results into JSON  

## 3.2 Responsibilities

  - Accept data from embedded device  
  - Validate RFID tags  
  - Insert attendance records  
  - Provide live data to dashboard (JSON)  

## 3.3 Communication
Backend connects to MariaDB using Docker’s internal hostname:
host = "mariadb"

---

#  4. Frontend (Nginx Web Server Container)

Frontend files are located in the `web/` directory.
## 4.1 Files

  - `index.html`
  - `script.js`
  - `style.css`

## 4.2 Responsibilities

  - Show live employee statuses  
  - Provide search and filter functions  
  - Show full history on click  
  - Update real-time chart  
  - Auto-refresh latest data  
  - Support dark/light theme  

## 4.3 Data Flow

Frontend makes an HTTP GET request:

GET backend/get_data.php


To retrieve:

  - Latest check-in/out per user  
  - Full history (for profile view)  

---


###  Database Subsystem (MySQL)

The **MySQL database** stores all user and attendance data.

**Tables:**

  - `users` → stores employee information (user_id, name).  
  - `rfid_tags` → links RFID UIDs to specific users.  
  - `checkins` → stores timestamps and IN/OUT status for each RFID scan.

**Protocol:**  

  - **MySQL (Port 3306):** Used for data communication between backend and database.

---


#  5. Database Subsystem (MariaDB)

The MariaDB container stores all project data.

## 5.1 Tables

###  `users`

  - user_id  
  - name  
  - email  
  - department  

###  `rfid_tags`

  - tag_id  
  - uid  
  - user_id (FK → users)  

###  `checkins`

  - id  
  - tag_id (FK → rfid_tags)  
  - user_id (FK → users)  
  - status (IN/OUT)  
  - timestamp  

## 5.2 Communication

  - MySQL internal port **3306**
  - Accessed by:
    - Backend scripts  
    - phpMyAdmin  

---


#  6. Host System (Laptop / PC)

Your local machine:

  - Runs Docker Engine  
  - Hosts Docker containers  
  - Opens dashboard via browser  
  - Accesses phpMyAdmin for database management  

---

#  7. Network Access Point (Router)

Responsibilities:

  - Connects WeMos to the same LAN as Docker  
  - Routes HTTP traffic to backend  
  - Ensures stable WiFi communication  

---

#  8. End-to-End Communication Flow

| Step | Action |
|------|--------|
| 1 | User scans RFID tag |
| 2 | WeMos reads UID via RC522 (SPI) |
| 3 | WeMos decides IN/OUT state |
| 4 | WeMos sends HTTP POST → `post_data.php` |
| 5 | Backend finds tag owner, inserts record |
| 6 | MariaDB stores new check-in/out |
| 7 | Dashboard calls `get_data.php` |
| 8 | Dashboard updates table, history, and chart |

---

#  Summary

The system is divided into clearly structured subsystems:

  - Hardware: WeMos, RC522, LCD, LED  
  - Communication: SPI / I²C / HTTP / MySQL  
  - Backend: PHP scripts in a Docker container  
  - Database: MariaDB storing all attendance records  
  - Frontend: Dashboard with live updates, filters, history, and charts  
