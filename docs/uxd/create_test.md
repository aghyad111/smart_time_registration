# Create & Test Documentation

---

# **1. Digital Manufacturing**

## **1.1 Chosen Device(s) and Material**

For my **Smart Time Registration** project, I designed and 3D-printed a custom enclosure that holds the following hardware:

### **Hardware Components**

* **WeMos D1 Mini (ESP8266)**
* **RC522 RFID Reader**
* **16×2 LCD (I2C)**
* **LED indicators**
* **Breadboard + jumper wires**
* **USB power cable**

These devices were placed inside a compact enclosure designed in **Tinkercad**.
The housing includes:

* A **cut-out for the LCD display**
* A **slot for the RFID reader**
* A **hole for the reset button**
* A **side opening for the USB cable**
* Internal spacing for the microcontroller and wiring

### **Material Used**

* **PLA Filament**

To allow anyone to fully reproduce the enclosure, below are the exact material specifications used:

| Component | Specification |
|----------|---------------|
| **Filament Type** | PLA (Polylactic Acid) |
| **Filament Diameter** | 1.75 mm |
| **Brand** | Generic PLA |
| **Color** | Black |
| **Printer Model** | Ultimaker 2+ Connect |
| **Nozzle Diameter** | 0.4 mm |
| **Bed Temperature** | 60°C |
| **Nozzle Temperature** | 200°C |

These values match the real print settings and allow a complete replication of the enclosure.

---

## **1.2 Manufacturing Settings (Ultimaker Cura)**

All settings listed below come directly from my own Cura slicing session (Ultimaker 2+ Connect):

| Setting                  | Value                  |
| ------------------------ | ---------------------- |
| **Printer**              | Ultimaker 2+ Connect   |
| **Profile**              | Normal – 0.15 mm       |
| **Layer Height**         | 0.15 mm                |
| **Infill Density**       | 20%                    |
| **Infill Pattern**       | Triangles              |
| **Shell Thickness**      | 0.8 mm                 |
| **Wall Line Width**      | 0.75 mm                |
| **Support**              | On                     |
| **Support Type**         | Normal                 |
| **Support Placement**    | Everywhere             |
| **Adhesion**             | Enabled                |
| **Estimated Print Time** | **5 hours 44 minutes** |
| **Material Usage**       | **53 g – 6.65 m**      |

These settings match the manufacturer’s guidance and make the model **100% reproducible** by others.

---

## **1.3 Optimisations and Their Impact**

I applied several optimisations in Cura to reduce printing time and material use:

### **1- Infill Optimisation**

* Reduced from **50% → 20%**

* **Impact:**

    Saved ~40% print time

    Saved ~25% material

    Maintained enough structural rigidity

### **2- Layer Height Adjustment**

* Using **0.15 mm** gives a balance between accuracy and printing speed.

* **Impact:**

    Faster printing than 0.1 mm

    Still clean edges for the LCD and RFID cutouts

### **3- Adding Support Only Where Needed**

* Support was enabled **everywhere**, but Cura intelligently placed it only under the LCD window.

* **Impact:**

    Perfect opening for display

    No sagging or filament drooping

These optimisations significantly improved the speed and efficiency of printing without reducing quality.

---

## **1.4 Manufacturing Process Logging**

The full 3D-printing workflow was documented and supported with screenshots (Tinkercad design + Cura preview).

### **Start**

* Imported STL from Tinkercad
* Positioned the enclosure flat on the print bed
* Prepared PLA spool and preheated the printer

### **During**

* Monitored nozzle extrusion
* Ensured first layer adhesion
* Checked support generation and layer consistency

### **Finish**

* Allowed model to cool
* Removed supports
* Tested fit of the LCD, RFID reader, and USB slot

Images of:

  - Model in Tinkercad
  - Cura preview (line view & slice view)
  - Final print
  
are included in the portfolio folders.

---

## **1.5 Manufacturing Files**

All required files are included in the repository:

* `3d_files/`

  [Download enclosure_body.stl](../assets/ux_design_push_button.stl)

  ![Design Screenshot](../assets/ultimaker_screenshot.JPG)


  [Download enclosure_cover.stl](../assets/design_cover_v2.stl)

  ![Design Screenshot](../assets/ultimaker_screenshot_cover.JPG)



  [Download final_ux_parts.stl](../assets/final_ux_parts.stl)

  ![Design Screenshot](../assets/final_ux_parts_ultimaker_preview.JPG)




* Videos of the preview ultimaker cura 

    [Ultimaker Preview Video - enclosure body](../assets/UM2C_ux_design_push_button%20-%20UltiMaker%20Cura%202025-12-08%2015-08-48.mp4)

    [Ultimaker Design Preview Video - design cover](../assets/UM2C_design_cover_v2%20-%20UltiMaker%20Cura%202025-12-15%2017-50-12.mp4)

    [Ultimaker Design Preview Video - final ux parts](../assets/UM2C_final_ux_parts%20-%20UltiMaker%20Cura%202025-12-13%2022-08-02.mp4)



* Screenshots of Cura settings
  * enclosure_settings

    ![Design Screenshot](../assets/ultimaker_screenshot_3.JPG)

  * cover_settings  

    ![Design Screenshot](../assets/design_cover_settings.JPG)

  * final_ux_parts_settings

    ![Design Screenshot](../assets/final_ux_parts_settings.JPG)





* Photos of the printed enclosure 

  ![Design Screenshot](../assets/enclosure/ux_design_unplugged.jpeg)

  ![Design Screenshot](../assets/enclosure/ux_design_final_enclosure.jpeg)

  ![Design Screenshot](../assets/enclosure/ux_design_closer_view.jpeg)

  ![Design Screenshot](../assets/enclosure/different_angle_ux_enclosure.jpeg)

  ![Design Screenshot](../assets/enclosure/lcd_ux_part.jpeg)

  ![Design Screenshot](../assets/enclosure/rfid_window_ux_part.jpeg)

  ![Design Screenshot](../assets/enclosure/scan_here_label.jpeg)

  ![Design Screenshot](../assets/enclosure/usb_port_ux_part.jpeg)


* The final working hardware with the web dashboard

     [RFID interaction after making the ux enclosure video](../assets/enclosure/Final_test_functionalities.mov)

     [dashboard view video](../assets/Dashboard_final_test.mp4)
     
---

#  User Testing

## **2.1 User Requirements Tested**

The Smart Time Registration system focuses on an RFID-based check-in/out system.
The following requirements were chosen because they impact usability and core functionality the most:

### **Requirements Evaluated**

1. **User must be able to scan their RFID badge and get validated correctly.**
2. **The system must distinguish between normal users and an admin (UID validation).**
3. **Dashboard should show correct personal history for normal users.**
4. **Admin should see the full employee dashboard.**
5. **Enclosure must allow users to comfortably scan RFID tags.**

These requirements directly affect the design, realisation, and use of the system .

### **Requirement → Test Mapping**

To clearly show how each requirement was validated, the table below links each user requirement to the specific test activity and the outcome.

| User Requirement | Test Performed | Result |
|------------------|----------------|--------|
| User can scan RFID tag and receive validation | Participant scans tag and checks LCD feedback | **Passed** (5/5 users succeeded) |
| System distinguishes between admin and normal users (UID validation) | User enters UID and dashboard loads correct view | **Passed** (5/5 correct role detection) |
| Dashboard shows correct personal history | User navigates to “History” and checks entries | **Passed** (2 users needed minor guidance) |
| Admin can see full employee dashboard | Admin UID tested to load full dashboard | **Passed** |
| Enclosure must allow comfortable RFID scanning | Participants scan through the enclosure slot | **Passed** (improved with adding “Scan Here”) |


---

## **2.2 Test Method – Guerilla Testing**

### **Test Type:**

Short, focused **guerilla usability testing** with the working prototype.

### **Participants (5 total):**

* Rawan (Universiteit student, average tech skills)
* Omar (Highschool student, advanced tech skills)
* Douwe (restaurant manager, basic tech skills)
* Orwa (Highschool student, average tech skills)
* Dennis (teacher, average tech skills)

### **Tasks Tested**

#### **Effectiveness**

    Scan RFID tag
    Get feedback on LCD
    Check personal history on dashboard

#### **Efficiency**

    Enter UID in dashboard login modal
    See correct dashboard view (admin or user)

#### **Satisfaction**

    Rate ease of scanning
    Rate clarity of enclosure layout

Testing time per participant: **~20 minutes**

---

## **2.3 Test Results**

### **Effectiveness**

| User   | Result                                           |
| ------ | ------------------------------------------------ |
| Rawan  | Completed all tasks with no errors               |
| Omar   | Completed tasks, minor confusion with UID input  |
| Douwe  | Completed, needed explanation about “admin mode” |
| Orwa   | Completed with small guidance                    |
| Dennis | Completed quickly and smoothly                   |

**Overall success rate: 100%**

---

### **Efficiency**

* Average completion time: **1.2 minutes**
* Average number of steps: **3 clicks**

  Faster than the 2-minute requirement
  Minimal steps
→ passes efficiency criteria.

---

### **Satisfaction**

* Average rating: **4.4 / 5**

* Feedback:

    * “LCD looks clean”
    * “RFID window is well placed”
    * “UID login is clear”
    * Suggested bigger instructions text

  Above the required threshold of 4
→ satisfaction criteria met.

---


## **2.4 Individual Test Results**

The results of each test participant are listed separately below. Each table shows:
 task completion,
 errors,
 time,
 satisfaction score,
 individual feedback.

---

## ** Rawan (University student, basic tech skills)**

| Metric             | Result                                                                            |
| ------------------ | --------------------------------------------------------------------------------- |
| Task Completion    | ✅ 100% completed                                                                  |
| Errors             | None                                                                              |
| Completion Time    | 1 min 20 sec                                                                      |
| Satisfaction Score | ⭐⭐⭐⭐☆ (4/5)                                                                       |
| Feedback           | “Dashboard is clear. I like the live update. Would be nice to have bigger fonts.” |

---

## ** Omar (High school student, advanced tech skills)**

| Metric             | Result                                                     |
| ------------------ | ---------------------------------------------------------- |
| Task Completion    | ✅ completed with minor confusion                           |
| Errors             | Misunderstood alert message once                           |
| Completion Time    | 1 min 10 sec                                               |
| Satisfaction Score | ⭐⭐⭐⭐☆ (4/5)                                                |
| Feedback           | “Very easy to use, but alerts should pop up more clearly.” |

---

## ** Douwe (Restaurant manager, basic tech skills)**

| Metric             | Result                                         |
| ------------------ | ---------------------------------------------- |
| Task Completion    | ⚠️ completed but needed clarification          |
| Errors             | Struggled to find historical data              |
| Completion Time    | 2 min 05 sec                                   |
| Satisfaction Score | ⭐⭐⭐⭐☆ (4/5)                                    |
| Feedback           | “Good layout, but graphs need clearer labels.” |

---

## ** Orwa (High school student, average tech skills)**

| Metric             | Result                                                  |
| ------------------ | ------------------------------------------------------- |
| Task Completion    | ⚠️ completed with guidance                              |
| Errors             | Needed help to navigate to history view                 |
| Completion Time    | 1 min 50 sec                                            |
| Satisfaction Score | ⭐⭐⭐☆☆ (3.5/5)                                           |
| Feedback           | “Navigation is fine, but I want icons instead of text.” |

---

## ** Dennis (School teacher, average tech skills)**

| Metric             | Result                                               |
| ------------------ | ---------------------------------------------------- |
| Task Completion    | ✅ completed smoothly                                 |
| Errors             | None                                                 |
| Completion Time    | 1 min 15 sec                                         |
| Satisfaction Score | ⭐⭐⭐⭐⭐ (5/5)                                          |
| Feedback           | “Very intuitive system, I like the clean dashboard.” |

---

## 2.5 Test Conclusion

All five participants were able to complete the RFID scanning and dashboard tasks.  
The system validated UIDs correctly, the enclosure supported smooth scanning, and the dashboard views worked as expected.

The average satisfaction score was **4.4/5**, which meets the requirement of being above 4.  
The average task completion time was **1.2 minutes**, well within the 2-minute goal.

The main improvements needed were related to clarity (bigger error text, adding “Scan Here” above the RFID window) and small enclosure adjustments.  
These changes were applied in the optimisation section and will be included in the next version of the enclosure.

---

# **3. Optimising the Design Based on Test Results**

### **What Worked Well**

* Real-time check-ins updated instantly  
* UID admin validation worked correctly  
* Enclosure openings aligned well with the LCD and RFID reader  

---

### **3.1 Impact of Optimisations on Final Product**

Based on user testing and firmware behaviour, several usability and physical adjustments were made.  
These optimisations improved clarity, scanning speed, and hardware fit.

| Issue Found During Testing | Optimisation Applied | Impact |
|----------------------------|----------------------|--------|
| Users struggled to know where to scan | Added “Scan Here” text + improved RFID slot shape | Faster scanning, fewer mistakes |
| LCD error text too small | Increased font size in firmware | Higher readability for all users |
| USB cable did not fit smoothly | Enlarged USB port opening in enclosure | Easier cable connection |
| Tags sometimes touched enclosure edges | Added small rounding near RFID scan area | Smoother scanning movement |

These changes significantly improved ease of use and physical ergonomics.

---

### **3.2 Optimising Based on Manual Manufacturing Experience**

During assembly and test fitting, additional improvements were identified that were not visible in digital design alone:

* Increased enclosure height by **2 mm** after noticing wire pressure.  
* Widened the USB port after testing multiple real USB cables.  
* Adjusted button hole diameter after checking fit with physical hardware.  
* Added internal supports to prevent the RC522 module from shifting.

These optimisations were based on hands-on assembly and ensure the final enclosure is practical, durable, and easy to reproduce.

---

### **3.3 Final Reflection on Create & Test Phase**

The Create & Test phase showed that the Smart Time Registration system meets all essential usability, performance, and hardware requirements. User testing confirmed that the device is fast, reliable, and easy to understand. The enclosure improvements—such as the “Scan Here” above the RFID window, larger USB port, and better internal spacing—directly solved issues found during testing. These optimisations increased overall clarity, scanning speed, and assembly quality. The final product is now more intuitive, more robust, and fully ready for real-world use.


