# Concept & Design

**Short Summary:**  
This page explains how the concept was designed, which user needs guided the decisions, and how the digital (software) and physical (3D-printed) parts were developed and iterated into the final product.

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

| User Need | SMART Reasoning |
|-----------|-----------------|
| The user needs to check in or out by scanning their RFID tag | **Specific:** User performs one simple action (scan). **Measurable:** Must complete within **< 2 seconds**. **Achievable:** Reader responds instantly. **Relevant:** Core function of the device. **Time-bound:** Works anytime the device has power. |
| The user needs to see their status immediately | **Specific:** Status shown directly on the LCD. **Measurable:** Within **1 second** after scanning. **Achievable:** LCD updates fast and reliably. **Relevant:** Users must know whether they are IN or OUT. **Time-bound:** Feedback always appears within this limit. |
| The user needs a clear error warning for unknown tags | **Specific:** Unknown tag must trigger both a red LED and an LCD message. **Measurable:** LED stays on for **2 seconds** and LCD shows “Unknown Tag” immediately. **Achievable:** Both are handled directly in firmware. **Relevant:** Ensures the user understands why their scan failed. **Time-bound:** Feedback appears instantly and lasts exactly **2 seconds**. |
| The user needs access to their data remotely | **Specific:** User sees status and history online. **Measurable:** Dashboard refreshes every **5 seconds**. **Achievable:** Backend and JS auto-refresh logic implemented. **Relevant:** Users want remote insight. **Time-bound:** Data always updates within 5-second cycles. |
| The user needs a way to remotely restart the device | **Specific:** Restart can be triggered without touching hardware. **Measurable:** Device restarts within **3 seconds** of the command. **Achievable:** Restart endpoint implemented (dashboard + Blynk). **Relevant:** Needed for troubleshooting. **Time-bound:** Restart guarantee is within 3 seconds. |


---

### 2.1 User Needs Described With Metrics
Each user need is translated into a measurable metric:

| User Need | Metric |
|----------|--------|
| User needs to check in/out easily | Check-in or check-out must complete within **2 seconds** after scanning. |
| User needs immediate feedback | LCD updates within **1 second** after a scan. |
| User needs clear error handling | Unknown tag must trigger a red LED for **2 seconds** and show “Unknown Tag” on the LCD immediately. |
| User needs remote access | Dashboard refreshes automatically every **5 seconds**. |
| User needs mobile access | Blynk timestamp updates within **3 seconds** of the backend update. |
| User needs stable device | Enclosure must hold components so they **do not move** during usage. |

These metrics make the user needs fully measurable and testable.


## 3. Main Goal of the Product (User Point of View)

> “As a user, I want a small and easy-to-use device that allows me to check in and out quickly using my RFID tag, while always seeing my latest status both on the device and online.”

The goal comes completely from the user perspective, not a technical one.

---

## 4. Product Requirements (SMART)

Below are the final SMART product requirements that support the user needs:

###  Functional Requirements

* The device must register **IN** or **OUT** within **2 seconds** after scanning.
* Unknown tags must trigger a red LED warning for **exactly 2 seconds** and show an **“Unknown Tag”** message on the LCD.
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

### 4.1 How Product Requirements Match User Needs

| User Need | Matching Product Requirement |
|-----------|------------------------------|
| Fast check-in/out | System must process scans within **2 seconds**. |
| Immediate feedback | LCD must show the status within **1 second**. |
| Clear error handling | LED must indicate unknown tags for **exactly 2 seconds**, and the LCD must show “Unknown Tag” immediately. |
| Remote access | Dashboard must refresh every **5 seconds**. |
| Remote restart | Device must restart within **3 seconds** when requested. |
| Physical usability | Enclosure must stay within **175 × 85 × 30 mm**. |

This ensures all requirements are directly tied to real user expectations.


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

### Material: **PLA (Chosen Material & Justification)**

PLA was selected because it meets all functional, physical, and usability requirements of the Smart Time Registration device.

#### Why PLA Fits This Product

| Requirement | How PLA Supports It |
|------------|----------------------|
| **Strength & protection** | PLA is strong enough to protect the electronics inside the enclosure. |
| **Precision for small openings** | Prints accurately, which is important for the LCD window, RFID slot, LED hole, and button opening. |
| **Low warping** | Ensures the enclosure and cover stay flat and dimensionally correct. |
| **Safe for indoor use** | PLA produces no toxic fumes, ideal for school and home environments. |
| **Lightweight** | Keeps the device easy to move and handle. |
| **Beginner-friendly printing** | Reduces the chance of print failures during prototyping. |
| **Clean surface finish** | Provides a good-looking final product without extra post-processing. |

**Conclusion:**  
PLA is the best choice for a small IoT enclosure that requires precision, stability, safety, and ease of manufacturing.

---

### Cura Print Settings

* **Layer height:** 0.15 mm  
* **Infill:** 20% (Triangles)  
* **Supports:** Enabled (for LCD opening)  
* **Estimated time:** 5 hours 44 minutes  
* **Material used:** 53g  

These settings produce a strong, clean, and efficient print without wasting material.


### Screenshot from Ultimaker Cura

* **Video of the Slicing Preview (Layer View)**

    [Ultimaker Design Preview Video](../assets/UM2C_ux_design_push_button%20-%20UltiMaker%20Cura%202025-12-08%2015-08-48.mp4)

    [Ultimaker Design Preview Video](../assets/UM2C_design_cover_v2%20-%20UltiMaker%20Cura%202025-12-15%2017-50-12.mp4)

    [Ultimaker Design Preview Video](../assets/UM2C_final_ux_parts%20-%20UltiMaker%20Cura%202025-12-13%2022-08-02.mp4)


* **Screenshot of the Full 3D Model Placed on the Build Plate**

    ![Design Screenshot](../assets/ultimaker_screenshot_2.JPG)

    ![Design Screenshot](../assets/ultimaker_screenshot_cover_prepare.JPG)

    ![Design Screenshot](../assets/ultimaker_screenshot_final_ux_prepare.JPG)


* **Screenshot of the Estimated Time, Weight & Filament Length**

    **enclosure design**

    ![Design Screenshot](../assets/ultimaker_screenshot_3.JPG)




    **enclosure_cover**

    ![Design Screenshot](../assets/design_cover_settings.JPG)


    


    **final_ux_parts**

    ![Design Screenshot](../assets/final_ux_parts_settings.JPG)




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

#### Step 1 — Identifying the user needs

Created SMART user needs and matched them with technical capabilities.

#### Step 2 — Sketching the enclosure concept

I designed an enclosure that could hold all components safely.

#### Step 3 — Building the 3D enclosure

Used Tinkercad to create:

* LCD window
* RFID scan slot
* Button hole
* LED hole
* Opening for the USB cable
* Internal space sized exactly to fit the breadboard

#### Step 4 — Exporting & Slicing

Exported STL → opened in Cura → adjusted PLA settings based on strength.

#### Step 5 — Printing & adjusting

Checked the fit of components and updated tolerances where needed.

#### Step 6 — Full integration

Placed hardware inside, wired everything, and tested interaction.

### 8.1 Iterating & Improving the Design

After printing the first prototype, I tested the fit of the components and improved the enclosure:

* Increased internal height by **2 mm** to make wiring easier.
* Adjusted LCD opening by **0.5 mm** for cleaner alignment.
* Added internal support structures to stabilize the RC522 reader.
* Enlarged USB cable opening to fit more cable types.
* Improved the snap-fit cover so it closes more tightly.

These iterations improved usability, durability, and ease of assembly.


---

## 9. Design Files

All design files are included and linked:

* **Tinkercad .STL file** (enclosure)
  **STL file:**
    
  [Download ux_design_push_button.stl](../assets/ux_design_push_button.stl)

  [Download ux_design_cover_v2.stl](../assets/design_cover_v2.stl)

  [Download final_ux_parts.stl](../assets/final_ux_parts.stl)



  **Tinkercad screenshot:**  

  ![Design(no enclosure) Screenshot](../assets/ux_design_no_enclosure.JPG)

  ![Design Screenshot](../assets/ux_design_v3.JPG)
  
  ![Design Screenshot](../assets/ux_design_v3_cover.JPG)

  ![Design Screenshot](../assets/final_ux_parts_tinkercad.JPG)



* **Ultimaker Cura project (preview)**

  ![Design Screenshot](../assets/ultimaker_screenshot.JPG)

  ![Design Screenshot](../assets/ultimaker_screenshot_cover.JPG)

  ![Design Screenshot](../assets/final_ux_parts_ultimaker_preview.JPG)




* **Photos of the printed case** 

  ![Design Screenshot](../assets/enclosure/ux_design_unplugged.jpeg)

  ![Design Screenshot](../assets/enclosure/ux_design_final_enclosure.jpeg)

  ![Design Screenshot](../assets/enclosure/ux_design_closer_view.jpeg)

  ![Design Screenshot](../assets/enclosure/different_angle_ux_enclosure.jpeg)

  ![Design Screenshot](../assets/enclosure/lcd_ux_part.jpeg)

  ![Design Screenshot](../assets/enclosure/rfid_window_ux_part.jpeg)

  ![Design Screenshot](../assets/enclosure/scan_here_label.jpeg)

  ![Design Screenshot](../assets/enclosure/usb_port_ux_part.jpeg)




* **Embedded code (.ino)**

    **[View Full Embedded Code (.ino)](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/blob/main/web/smart_time_registration.ino?ref_type=heads)**

* **Dashboard HTML/CSS/JS**

    **[View Full HTML Web Dashboard Code](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/blob/main/web/index.html?ref_type=heads)**

    **[View Full JS Web Dashboard Code](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/blob/main/web/script.js?ref_type=heads)**

    **[View Full CSS Web Dashboard Code](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/blob/main/web/style.css?ref_type=heads)**

* **API files (post_data + get_data)**

    **[View Full API post_data Code](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/blob/main/web/backend/post_data.php?ref_type=heads)**

    **[View Full API get_data Code](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/blob/main/web/backend/get_data.php?ref_type=heads)**




### 9.1 Versions of the Design Files

To document the full design process clearly, I kept multiple versions of the enclosure during development.  
Each version reflects a different stage of testing and improvement.

| Version | STL File Name | Description |
|--------|----------------|-------------|
| **v1** | [First enclosure design verion](../assets/ux_design_v1.stl) | First enclosure version. Correct outer dimensions, but the internal height was too low for clean wiring. No adjustments yet for real component tolerances. |
| **v2** | [Second enclosure design verion after height adjustment](../assets/ux_design_v2.stl) | Height was increased to make space for wiring. However, button and USB port holes were still too tight and did not fit the real components properly. |
| **v3 (final)** | [Final enclosure design verion](../assets/ux_design_push_button.stl)| Final updated version. Corrected button hole size, enlarged USB port opening, improved tolerances, and ensured all components fit safely and securely. |
| **Cover – v1** | [Cover v1](../assets/design_cover.stl) | First attempt at the cover. Dimensions matched the enclosure but tolerances were too tight. |
| **Cover – v2 (final)** | [Cover v2 – Final](../assets/design_cover_v2.stl) | Final cover version with corrected tolerances . |
| **final ux parts** | [ux final adjustments](../assets/final_ux_parts.stl) | the final version of the ux adjustments for all needed parts of the enclosure including (LCD screen - RFID window - USB port hole - SCAN HERE label). |

All versions are included in the portfolio to show the design evolution and how the enclosure was improved step-by-step based on real-world testing.



---

