# **Project Planning – Smart Time Registration**

## **1. Overview**

This project will be done in **10 weeks**.
The planning is divided into:

* **Weeks 1–3:** Sprint preparation
* **Weeks 4–6:** Sprint 1 (Embedded, Backend, Dashboard start)
* **Weeks 7–9:** Sprint 2 (Dashboard finishing, UX, Research to Market, Enclosure)
* **Week 10:** Final testing and submitting the full portfolio

This planning helps me stay on track and know exactly what I need to work on each week.
The deadline for the full project is **19 December**.

---

# **2. Week-by-Week Planning**

---

## **Weeks 1–3 — Sprint Preparation**

### **Goal**

Prepare everything for the project: understand the system, set up the tools, and test the first components.

### **What I plan to do**

* Go through the GitLab project that was already created by the HvA and understand the structure.
* Read the IoT blueprint on DLO to know what is required for each part of the project.
* Write my own **Samenwerkingscontract** even though I work alone.
* Create my **10-week planning**.
* Set up the development tools I need: VS Code, Docker (phpmyadmin + MariaDB + Nginx), Git, and the WeMos drivers.
* Start testing the RC522 RFID reader with the WeMos to read UIDs.
* Document everything and make commits on GitLab every day.

### **Expected results**

* Collaboration Agreement
* Project planning finished
* First hardware tests
* Documentation structure ready

---

## **Weeks 4–6 — Sprint 1 (Embedded + Backend + Dashboard Start)**

### **Week 4 – Connecting the Device to the Backend**

**What I plan to do**

* Connect the WeMos D1 Mini to the RC522 RFID reader.
* Write the first code to read a UID and send it to the backend using HTTP.
* Make the backend scripts (`post_data.php` and `get_data.php`).
* Create the first version of the database (users, checkins, rfid_tags).
* Test the full flow from the device to the backend.

**Expected results**

* Working communication between device and backend
* JSON output that is ready for the dashboard

---

### **Week 5 – Starting the Dashboard**

**What I plan to do**

* Build the first version of the dashboard using HTML, CSS, and JavaScript.
* Show real data from the backend inside a simple table.
* Prepare places for filters and for the admin vs user pages.
* Add the first notes to the web documentation.

**Expected results**

* Dashboard version 1 with real data
* Basic UI layout

---

### **Week 5–6 – Adding Dashboard Logic**

**What I plan to do**

* Add auto-refresh to the table so it updates on its own.
* Add a search bar and basic filters.
* Make the table easier to read with colors and a cleaner layout.
* Prepare the structure for separating admin and normal users.

**Expected results**

* Dashboard that updates on its own
* Search and filtering options

---

### **Week 6 – Admin and User Views + UID Login**

**What I plan to do**

* Add a login modal where the user enters a UID.
* Make two views:

  * Admin can see everyone
  * Normal user sees only their own history
* Update both backend and frontend to support these roles.

**Expected results**

* Working login system
* Admin/user dashboard separation

---

# **Weeks 7–9 — Sprint 2 (Dashboard Finishing, UX, RTM, 3D Printing)**

## **Week 7 – Blynk Integration**

**What I plan to do**

* Connect the project with Blynk to add a remote control feature (restart button).
* Set up the virtual pins correctly.
* Start writing the Research-to-Market section.

**Expected results**

* Working Blynk connection
* RTM first version written

---

## **Week 8 – UX Design and Enclosure**

**What I plan to do**

* Design the enclosure in Tinkercad (LCD, RFID, buttons, wiring, LED).
* Export the files to Cura and check if the design prints correctly.
* Fix any size problems or alignment issues.
* Write the UX documentation (design choices, early sketches, measurements).

**Expected results**

* First printed enclosure version
* Updated UX section

---

## **Week 9 – User Testing and Improvements**

**What I plan to do**

* Do user testing with a few participants.
* Collect feedback about the enclosure, the scan location, and the dashboard.
* Improve the design and dashboard based on the feedback.
* Finish the Research-to-Market and System Architecture documentation.

**Expected results**

* Improved dashboard and enclosure
* Finished UX + RTM pages

---

# **Week 10 — Final Testing and Submission**

### **What I plan to do**

* Put together the final version of the enclosure.
* Test the whole system from start to finish:
  RFID → WeMos → Backend → Dashboard.
* Add screenshots and videos to the documentation.
* Clean any code that is not used anymore.
* Upload everything to GitLab before the deadline.

### **Expected results**

* Working final system
* Complete portfolio
* Ready for submission

---

# **3. Summary Timeline**

| Phase              | Weeks | Focus                                   | Expected Outcome                    |
| ------------------ | ----- | --------------------------------------- | ----------------------------------- |
| Sprint Preparation | 1–3   | Setup, planning, first tests            | Plan + early hardware tests         |
| Sprint 1           | 4–6   | Embedded, Backend, Dashboard start      | RFID backend working + dashboard v1 |
| Sprint 2           | 7–9   | Dashboard finishing, UX, enclosure, RTM | Improved UI + finished UX & RTM     |
| Final Week         | 10    | Testing & documentation                 | Final product + portfolio           |

---

# **4. Tools & Platforms**

### **Hardware**

* WeMos D1 Mini
* RC522 RFID Reader
* RFID Tags
* LCD + wiring
* 3D-printed enclosure

### **Software**

* Visual Studio Code
* Docker
* MySQL workbench
* GitLab
* Tinkercad
* Ultimaker Cura
* Blynk IoT

### **Workflow**

* Work in sprints
* Minimum **4 commits** per working day
* Clear Definition of Done for each part

---
