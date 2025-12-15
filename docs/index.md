# **Smart Time Registration – Project Overview**

{{ mdocotion_header('https://images.unsplash.com/photo-1550745165-9bc0b252726f?ixlib=rb-4.0.3&ixid=M3wxMjA3fDB8MHxwaG90by1wYWdlfHx8fGVufDB8fHx8fA%3D%3D&auto=format&fit=crop&w=2670&q=80') }}

The **Smart Time Registration** system is an IoT solution I built to simulate a real attendance-tracking product.
It uses **RFID technology** to register when a person checks **in** or **out**, and it sends this information to a backend where all data is stored, processed, and shown on a **web dashboard**.

The goal of this project is to combine **embedded development**, **backend logic**, **frontend dashboard**, **UX design**, and **3D enclosure design** into one complete working system.

---

# **What the System Does**

* A user scans an RFID tag on the **RC522 reader**
* The **WeMos D1 Mini (ESP8266)** reads the UID
* The device sends the scan to the **backend** through HTTP
* The backend stores the timestamp in **MariaDB**
* The **dashboard** displays real-time check-ins and check-outs
* Admins can see all users, while normal users see only their own logs

This setup demonstrates how real companies track attendance or control access using IoT technologies.

---

# **Main Features of the Project**

### **RFID Check-In / Check-Out**

Real-time registration using the RC522 reader and RFID tags.

### **Backend With Database**

Built with PHP + MariaDB running in Docker.
All scans are saved securely with timestamps.

### **Web Dashboard**

Made with HTML, CSS, and JavaScript:

* Shows live attendance
* Auto-refresh
* Search and filtering
* Admin/user separation
* UID login modal

### **Mobile Integration (Blynk)**

The system also supports a **remote restart** feature through the Blynk IoT app.

### **UX Design**

I designed the enclosure and UI with a focus on clarity and usability.

### **3D-Printed Enclosure**

Created in Tinkercad and printed with Cura, designed to fit the WeMos, RC522, wiring, and LEDs.

---

# **Why This Project Is Useful**

This system forms a strong base for any real attendance or access-control product.
It can easily be extended with:

* NFC support
* Employee accounts
* Mobile notifications
* Exporting logs
* Multi-device deployment

It also demonstrates the complete lifecycle of an IoT product — from hardware and code to UX and 3D design.

---

# **What You Will Find in This Portfolio**

* **System Architecture** – full data flow + diagrams
* **Embedded Documentation** – WeMos code, wiring, RFID logic
* **Web Documentation** – backend API, dashboard code
* **UX Design** – sketches, enclosure modelling, user testing
* **Research to Market** – mobile integration and market perspective
* **Learning Journal** – week-by-week progress

---

# **Final Result**

The Smart Time Registration system is a complete IoT solution that shows how RFID, backend logic, web dashboards, and UX design can work together to create a functional and realistic product.

---

