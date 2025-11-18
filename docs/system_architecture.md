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
| 🟦 **Blue Gradient Box (Subsystem Frame)** | Groups related hardware and software components into a single **functional subsystem**. | *Embedded System (WeMos D1 Mini), Web Server (XAMPP Environment)* |
| 🟨 **Yellow Cylinder** | Represents a **database system** for storing and retrieving structured data. | *MySQL Database (users, rfid_tags, checkins)* |
| 🌐 **Globe Symbol** | Represents the **Internet or Data Transfer layer**, used for communication between local and external systems (future Blynk integration). | *Internet (HTTPS/MQTT)* |
| 💻 **Computer Icon** | Represents the **end user’s web interface**, accessible via a local browser. | *User accessing dashboard via HTTP* |
| 📱 **Mobile Device Icon** | Represents the **Blynk App** used for remote monitoring of the system (future integration). | *Blynk App (HTTPS/MQTT)* |
| 🧩 **Arrows** | Indicate **data direction** and **communication protocols** between subsystems. | *SPI, I²C, GPIO, HTTP, MySQL, TCP/IP, HTTPS/MQTT* |
| 🟠 **Orange Arrows** | Represent **hardware-level communication** between WeMos and peripheral devices. | *SPI (RC522), I²C (LCD), GPIO (LED)* |
| 🔵 **Blue Arrows** | Represent **web-based data exchange** using HTTP or HTTPS. | *HTTP POST (UID + State) between WeMos and PHP Backend* |
| 🟢 **Green Arrows** | Represent **WiFi (TCP/IP)** connections between local network components. | *WeMos ↔ Router ↔ Host PC* |
| 🔴 **Red Arrows** | Represent **database communication** between backend and MySQL. | *MySQL (Port 3306)* |
| ⚙️ **Diamond Shape** | Represents an **embedded system core** or **software execution environment**. | *WeMos or Apache Web Server Core* |

---


## System Architecture Diagram


![System Architecture – Smart Time Registration](assets/Activity_diagram(3).jpeg)


## ⚙️ Explanation of Components

### 🧠 Embedded System Subsystem (WeMos D1 Mini)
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


####  Backend (PHP Module)
- Files: `post_data.php`, `get_data.php`
- Tasks:
  - Receives RFID tag UID and state from WeMos via HTTP POST.
  - Validates UID against the database (rfid_tags table).
  - Logs check-in/out events in the `checkins` table.
  - Sends JSON responses back to WeMos with user details or error messages.