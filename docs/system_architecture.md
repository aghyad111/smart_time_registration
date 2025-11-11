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

![System Architecture - Smart Time Registration](..iot-herkansing-aghyad-othman\docs\assets\Activity diagram(2).jpeg)

![System Architecture – Smart Time Registration](../assets/Activity diagram(2).jpeg)