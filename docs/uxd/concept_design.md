# Concept & Design

## 1. Concept

The Smart Time Registration system is a small IoT product that allows users to **check in and out** using RFID tags. Each scan is recorded in a database and becomes visible instantly in a web dashboard. The device also shows feedback on an LCD and supports remote restart through both the dashboard and the Blynk mobile app.

The main idea is to make a **simple, fast, and reliable time-registration product** that does not require technical knowledge. Users only need to scan their card, and the system handles everything automatically.

The product combines:

* A **physical device** (WeMos D1 Mini + RC522 + LCD + button + LED)
* A **web dashboard**
* A **mobile interface through Blynk**
* A **modular enclosure** designed by myself in Tinkercad

The concept is compact, easy to use, and suitable for small workplaces, student projects, home offices, or any environment where people need a simple way to register attendance.

---

## 2. Target User & User Needs (SMART)

### Target User

The target user is anyone who needs a **simple and fast** way to register presence without using complicated systems.
Typical examples:

* Students in project rooms
* Employees in small offices
* People who want a home-attendance system
* Households tracking family members entering/leaving

Users have **low technical skills**, so the product must be easy to use, readable, and require no configuration.

---

### User Needs (SMART)

| Need                                                         | SMART Reasoning                                                                                                                                                                                                                         |
| ------------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| The user needs to check in or out by scanning their RFID tag | **Specific**: Only one action needed: scan tag. **Measurable**: Scan completes within <2 seconds. **Achievable**: RFID reader is responsive. **Relevant**: Core purpose of the product. **Time-bound**: Always available when powered. |
| The user needs to see their status immediately               | Status shown on LCD within **1 second** after scanning.                                                                                                                                                                                 |
| The user needs a clear error warning (unknown tag)           | Red LED turns on for **2 seconds** when tag is not found.                                                                                                                                                                               |
| The user needs access to their data remotely                 | Dashboard refreshes every **5 seconds**, no manual reload.                                                                                                                                                                              |
| The user needs a way to remotely restart the device          | Restart triggered from dashboard or Blynk mobile app within **3 seconds**.                                                                                                                                                              |

All needs are **SMART** and directly connected to real interactions.

---

## 3. Main Goal of the Product (User Point of View)

> “As a user, I want a small and easy-to-use device that allows me to check in and out quickly using my RFID tag, while always seeing my latest status both on the device and online.”

The goal comes completely from the user perspective, not a technical one.

---

## 4. Product Requirements (SMART)

Below are the final SMART product requirements that support the user needs:

###  Functional Requirements

* The device must register **IN** or **OUT** within **2 seconds** after scanning.
* Unknown tags must trigger a red LED warning for **exactly 2 seconds**.
* LCD must display the user name and status within **1 second**.
* The dashboard must update measured data within **5 seconds**.
* The device must restart within **3 seconds** after a remote restart request.

###  Hardware Requirements

* Device must operate from USB 5V safely.
* Device must fit inside a compact enclosure no larger than **175 × 85 × 30 mm**.
* All components must stay fixed and not move inside the case.

###  Software Requirements

* Blynk app must show the last check-in timestamp.
* Dashboard must work on mobile and desktop.

All these are realistic, testable, and directly linked to the concept.

---

## 5. Physical Product & Interaction

The enclosure is fully designed by me in **Tinkercad**, based on the real sizes of:

* WeMos D1 Mini
* RC522 module
* LCD 16×2 with I2C backpack
* Push button
* LED
* Breadboard footprint

###  Dimensions

**172.5 × 84.5 × 30 mm** 

### Visualisation (Tinkercad Screenshots)

### Interaction on the device

* User scans the RFID tag at the top opening.
* LCD instantly shows *Checked IN* or *Checked OUT*.
* Red LED blinks for unknown tags.
* Button restarts the device manually.

### Interaction outside the device

* Web dashboard shows live table.
* User can restart device from dashboard.
* Blynk mobile app shows last timestamp (for users who prefer mobile).

---

## 6. Digital Manufacturing & Material

For the enclosure, I used **3D printing** as the digital manufacturing technique.

### Material: **PLA**

I chose **PLA** because:

* It is strong enough for small enclosures
* It prints cleanly with sharp edges
* It is lightweight but rigid
* It is safe to use indoors
* It does not deform easily under normal room temperature
* It is ideal for beginners (easy to print)

### Cura Print Settings

* **Layer height:** 0.15 mm
* **Infill:** 20% (Triangles)
* **Supports:** Enabled (for LCD opening)
* **Estimated time:** 5 hours 44 minutes
* **Material used:** 53g

These settings produce a strong and neat print without wasting material.

### Screenshot from Ultimaker Cura

* **Screenshot of the Slicing Preview (Layer View)**

[Ultimaker Design Preview Video](../assets/UM2C_ux_design_push_button%20-%20UltiMaker%20Cura%202025-12-08%2015-08-48.mp4)


* **Screenshot of the Full 3D Model Placed on the Build Plate**

![Design Screenshot](../assets/ultimaker_screenshot_2.JPG)


* **Screenshot of the Estimated Time, Weight & Filament Length**

![Design Screenshot](../assets/ultimaker_screenshot_3.JPG)



---

## 7. Digital Design

### Software Choices & Why They Fit

* **Tinkercad** → Used for 3D design because it is simple and accurate for beginner-friendly enclosure modeling.
* **Ultimaker Cura** → Used to slice and prepare the model for printing.
* **Blynk Mobile App** → Added because it gives a fast mobile view for users who don't use the web dashboard.
* **HTML/CSS/JS** → For a clean and responsive dashboard interface.
* **PHP + MySQL** → Lightweight backend for storing check-ins.
* **WeMos D1 Mini firmware** → Controls RFID reader, LCD, LED, and communication.

All software choices match the material, concept, and experience goals.

---

## 8. Design Process

The design process was created step-by-step:

### Step 1 — Identifying the user needs

Created SMART user needs and matched them with technical capabilities.

### Step 2 — Sketching the enclosure concept

I designed an enclosure that could hold all components safely.

### Step 3 — Building the 3D enclosure

Used Tinkercad to create:

* LCD window
* RFID scan slot
* Button hole
* LED hole
* Opening for the USB cable
* Internal space sized exactly to fit the breadboard

### Step 4 — Exporting & Slicing

Exported STL → opened in Cura → adjusted PLA settings based on strength.

### Step 5 — Printing & adjusting

Checked the fit of components and updated tolerances where needed.

### Step 6 — Full integration

Placed hardware inside, wired everything, and tested interaction.

---

## 9. Design Files

All design files are included and linked:

* **Tinkercad .STL file** (enclosure)
  **STL file:**
    
  [Download ux_design_push_button.stl](../assets/ux_design_push_button.stl)
  [Download ux_design_cover_v2.stl](../assets/design_cover_v2.stl)


  **Tinkercad screenshot:**  

  ![Design(no enclosure) Screenshot](../assets/ux_design_no_enclosure.JPG)

  ![Design Screenshot](../assets/ux_design_v3.JPG)
  
  ![Design Screenshot](../assets/ux_design_v3_cover.JPG)


* **Ultimaker Cura project (.3mf)**

  ![Design Screenshot](../assets/ultimaker_screenshot.JPG)
  
  ![Design Screenshot](../assets/ultimaker_screenshot_cover.JPG)



* **Photos of the printed case** 

    > In Progress

* **Embedded code (.ino)**

    [View Full Embedded Code (.ino)](/web/smart_time_registration.ino)

* **Dashboard HTML/CSS/JS**

    [View Full HTML Web Dashboard Code](/web/index.html)

    [View Full JS Web Dashboard Code](/web/script.js)

    [View Full CSS Web Dashboard Code](/web/style.css)

* **API files (post_data + get_data)**

    [View Full API post_data Code](/web/backend/post_data.php)

    [View Full API get_data Code](/web/backend/get_data.php)


---

