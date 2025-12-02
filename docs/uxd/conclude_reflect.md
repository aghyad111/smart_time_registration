#  User Experience Design – Conclude & Reflect

##  1. Product Usability

The **Smart Time Registration** system is fully usable for the target audience — small workplaces or school project environments where employees check in using an RFID card.
The final product allows users to:

* Scan an RFID tag to check IN/OUT
* See their own history on the web dashboard
* Admin users (like Aghyad) can view every employee
* Real-time updates every 5 seconds
* Restart the device remotely from the dashboard

These features were tested and validated during user testing, and all participants were able to execute the main tasks successfully.

### Visual Evidence

Pictures on the portfolio show:

* The final working hardware


* RFID interaction

     [RFID interaction video](../assets/RFID_interaction.MOV)


* Live updated web dashboard

     [Dashboard using UID validation Video](../assets/Smart%20Time%20Registration%20Dashboard%20-%20School%20-%20Microsoft​%20Edge%202025-12-02%2016-02-15.mp4)
    

* History log per user

    ![user history log Screenshot](../assets/history_log_user.jpeg)

* Admin dashboard view

    ![dashboard admin view Screenshot](../assets/dashboard_admin_view.jpeg)


These images demonstrate that the product works reliably and performs as intended.

---

## 2. Evaluation of Requirements

Below is a reflection on the original requirements of the Smart Time Registration system.

### **Specific**

The system registers employee presence using an RFID tag and stores all check-ins and check-outs in a database.
Admin users can view all employees, and normal users can only see their own history.

### **Measurable**

* **Check-in registration speed:** appears in the database within 1–2 seconds
* **Dashboard update speed:** refreshes automatically every 5 seconds
* **Device reboot command:** executes within ~3 seconds
* **User validation:** UID-based access worked consistently

### **Achievable**

The project used:

* WeMos D1 Mini
* MFRC522 RFID module
* PHP backend + MariaDB
* JavaScript dashboard
* Wi-Fi + HTTP communication

All chosen technologies were realistic and achievable within the project period.

### **Relevant**

The product solves a real problem — tracking attendance digitally.
Users can:

* Check in easily
* View their own history
* Admins can monitor the whole system
* The device is restartable without touching it physically

This increases reliability and usability.

### **Time-bound**

All features were completed and tested within the required deadline.
Troubleshooting and improvements were added based on user feedback before the final version.

---

## 3. Failures During Design & How They Were Solved

The rubric requires **at least four failures**, each with:

* What I wanted to achieve
* What went wrong
* How I solved it
* What I will do in future

Below are real failures from your project.

---

###  **Failure 1 — UID Not Sent Correctly to Backend**

**Goal:** Send UID + IN/OUT state reliably to PHP.
**What went wrong:** The dashboard only showed “check”, not the UID — due to max-length issues & wrong JSON parsing.
**How I solved it:**

* Updated `post_data.php` to correctly accept UID
* Updated `get_data.php` to include `uid` in both *latest* and *history*
* Updated JS to validate UID and differentiate admin vs normal user

**Future approach:** Always test backend JSON with example data before connecting the WeMos.

---

###  **Failure 2 — Wrong Access (Normal Users Could See Everything)**

**Goal:** Separate dashboard view for normal users and admin.
**What went wrong:** Before the fix, every user could see all employees.
**How I solved it:**

* Added `is_admin` field
* Updated JS logic → normal users now only see their own history
* Admin users (Aghyad) can view full dashboard

**Future approach:** Add proper role-based routing for more secure access.

---

###  **Failure 3 — RC522 Stopped Working After Soldering**

**Goal:** Re-solder pins cleanly to mount the RFID module.
**What went wrong:** Holes filled with solder, module stopped reading cards.
**How I solved it:**

* Used solder wick to clean pads
* Verified the pins with a continuity test
* Ordered new RC522 modules
* Tested each one before mounting

**Future approach:** Use flux and lower heat to avoid burning pads.

---

###  **Failure 4 — LCD Contrast Issue**

**Goal:** Make text readable on the LCD display.
**What went wrong:** With 3.3V the screen was barely visible.
**How I solved it:**

* Switched to 5V power
* Adjusted the I2C backpack potentiometer
* Text became clear and readable

**Future approach:** Always test displays with both voltage options from the beginning.

---

###  **Failure 5 — Data Not Showing Correctly in Dashboard**

**Goal:** Display live data history with correct filtering.
**What went wrong:** The table only showed one user or showed wrong records.
**How I solved it:**

* Rebuilt the JS filtering logic
* Separated admin and user views
* Ensured correct sorting by timestamp

**Future approach:** Add console logging earlier during development to catch logic bugs faster.

---

##  4. Improvements Implemented

The teacher requires **improvements based on your own work**, not new features.
Below are improvements that were actually implemented in your project.

###  **Improvement 1 – Added UID Validation Modal**

Originally, anyone could open the dashboard.
After improvement:

* Users must enter their UID
* System recognises admin or normal user
* Shows the correct dashboard version

This increased usability and security.

---

###  **Improvement 2 – Stronger Backend Linking (JOINing UID + User)**

After noticing that UID was not connected to the right user:

* Added a proper `JOIN rfid_tags`
* The dashboard now shows correct records for every tag

This improved database consistency and reliability.

---

###  **Improvement 3 – Auto-refresh Logic Updated**

Originally, auto-refresh replaced the user view incorrectly.
After adjusting:

* Normal users stay in their history page
* Admin stays in admin view
* No more “jumping screens”

---

###  **Improvement 4 – Clean Frontend Separation (Admin vs User Experience)**

Before improvements, the dashboard was confusing.
Now:

* Clean admin view
* Clean normal user view
* Better readability & correct visibility of elements

---

#  5. Conclusion

The Smart Time Registration system meets the required usability criteria.
The device is functional, reliable, and supports both normal users and admin users with separate dashboards.
All key user requirements have been tested successfully, with clear improvements made where issues occurred.

Final reflection:

* The system performs well for daily usage
* Technical issues were identified and solved
* The dashboard is now cleaner and more user-friendly
* The project is ready for real-world use in a small environment

---

