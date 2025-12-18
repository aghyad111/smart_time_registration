#  Research to Market

## 1. Introduction

The Smart Time Registration system was originally created as an internal IoT project to log check-ins using RFID technology. However, when examining real workplace scenarios — such as warehouses, workshops, schools, gyms, and small companies — the need for an accessible, low-cost, reliable, and mobile-integrated attendance system became clear.

Commercial attendance systems are often:

* Too expensive for small organizations
* Overcomplicated and difficult to install
* Dependent on cloud subscriptions
* Not flexible enough for custom workflows

Therefore, improving this project moves it closer to a **market-ready solution** that fits the needs of real users. These improvements include:

* Remote viewing of attendance logs
* Mobile accessibility through Blynk
* Secure UID validation
* A clear dashboard for administrators
* Fast and simple hardware installation

These are real-world needs, which makes the research relevant and interesting for potential users.

---

## 2. Reason for the Improvement

During the early prototype phase, the system worked technically but lacked the features required to be useful in real environments. For example:

### Example scenario (practical case)

A small warehouse in the logistics sector needs a basic check-in system so employees can quickly scan their RFID tag when entering or leaving. The supervisor must check attendance remotely — preferably on a phone — without expensive software.

Problems with the original version:

* No remote access
* No mobile monitoring
* No admin overview
* No user-specific access
* No secure UID validation

These limitations clearly showed the need to improve the solution so it can be used in realistic workplaces.

---

## 3. Target Group

### **1. Small Businesses (Logistics, Retail, Workshops)**

They need affordable attendance tracking without monthly subscription fees.
**Why useful:**
A simple RFID scanner + dashboard reduces manual time tracking.

### **2. Educational Institutions**

Schools often need fast attendance checks for classrooms or labs.
**Why useful:**
Teachers can instantly see who scanned IN/OUT.

### **3. Gyms and Community Centers**

Members can scan their tag when entering.
**Why useful:**
A lightweight system without complex installations.

---

## 4. Why It Is Interesting for the Reader

* Shows how a small IoT project can become a **real product**.
* Useful for many user groups (employers, schools, community centers).
* Demonstrates the impact of adding authentication, admin roles, and mobile monitoring.
* Connects hardware, software, and UX improvements into a market-ready solution.

With these improvements, the Smart Time Registration system becomes a realistic and scalable minimal attendance product.

---

## 5. Research Question

**How can the Smart Time Registration system be improved to make it market-ready through enhanced data accessibility, role-based user validation, and real-time monitoring for small organizations?**

---

## 6. Sub-questions

1. **What attendance features are essential for small businesses and schools?**

    (e.g., IN/OUT logging, admin overview, history, mobile monitoring)

2. **How can authentication be made simple but secure for real users?**

    (e.g., UID validation, admin user type)

3. **What technical improvements make the system usable in real environments?**

    (e.g., mobile access, dashboard filtering, user roles)

4. **Which interface elements make attendance data easy to understand?**

    (e.g., charts, history table, colored IN/OUT states)

---


# **Qualitative Interviews Section**

## **7. Research Method**

To answer the research question, two research methods were used:

---

## **7.1 Qualitative Interviews (Primary Research)**

Short informal interviews were conducted with **three people** from different environments where a simple attendance system could be useful:

* **A warehouse worker**
* **A school student familiar with lab attendance systems**
* **A small shop owner**

These interviews were not formal sessions, but short conversations aimed at understanding what a basic check-in/check-out system must provide in order to be usable in real life.

### **Purpose of the interviews**

To collect realistic expectations about:

* What information users want to see after scanning
* Whether mobile access is needed
* How important simplicity is
* Whether admin roles are useful
* How fast the system should respond

### **Questions asked**

A small set of simple, general questions:

1. *What is the most important function of an attendance system for you?*
2. *Would you prefer checking the logs on a phone or on a laptop?*
3. *Do you think an admin page is necessary? Why?*
4. *Should every user see all attendance data, or only their own?*
5. *How fast should the IN/OUT response appear?*

### **Interview outcomes**

| Participant          | Key Insight                                                                      | How it influenced the system                                                     |
| -------------------- | -------------------------------------------------------------------------------- | -------------------------------------------------------------------------------- |
| **Warehouse worker** | Needs the scanning to be quick and simple. Only supervisors should see all data. | Added **admin role** for full access and **normal user role** with limited data. |
| **School student**   | Wants a clean, easy interface and fast dashboard updates.                        | Dashboard now refreshes every **5 seconds**.                                     |
| **Shop owner**       | Wants to check attendance remotely on the phone.                                 | Added **Blynk mobile integration** and restart button.                           |

These small-scale interviews gave practical insights without requiring a large or formal research setup.

---

## **7.2 Competitive Market Analysis (Secondary Research)**

A short analysis of **three attendance solutions** (TimeMoto, BuddyPunch, SimpleAttendance) was done by reviewing their websites and feature lists.

### What was observed

* All competitors offer some form of **admin vs user roles**.
* Mobile access is considered **standard**.
* Attendance history always includes **filters**.
* Most low-cost solutions still require **paid subscriptions**.

This confirms the direction for improving the Smart Time Registration project.

---


## 8. Implementation & Results (summary)

Based on research outcomes, the following improvements were implemented:

###  Secure UID validation

Admins and normal users are now differentiated. Only **Aghyad Othman** has admin access.

[Dashboard using UID validation Video](assets/Smart%20Time%20Registration%20Dashboard%20-%20School%20-%20Microsoft​%20Edge%202025-12-14%2000-18-46.mp4)

###  Blynk Mobile Integration

Real-time system control through the phone, including restarting the device and viewing the last user’s name, status, and timestamp, with future potential for full mobile logging.

![blynk Screenshot](assets/blynk_restart_off.jpeg)

![blynk Screenshot](assets/blynk_restart_on.jpeg)

![blynk Screenshot](assets/blynk_datastreams.JPG)




###  Admin Dashboard

Provides:

* Full employee overview
* Status filtering
* Search
* Real-time refresh every 5 seconds

![dashboard admin view Screenshot](assets/dashboard_admin_view.png)


###  Normal User View

Shows only the user’s own history (privacy feature requested in interviews).

![normal user view Screenshot](assets/history_log_user.jpeg)


###  Clear UI and charts

Better visualization of check-ins.

Each improvement came directly from a research need.

[Dashboard using UID validation Video](assets/Smart%20Time%20Registration%20Dashboard%20-%20School%20-%20Microsoft​%20Edge%202025-12-14%2000-18-46.mp4)


---

### 8.1 Connection Between Research Results and Implemented Improvements

The improvements made in the Smart Time Registration system were directly shaped by the outcomes of the qualitative interviews and competitive market analysis.

| Research Finding | Implemented Improvement | Reasoning |
|------------------|-------------------------|-----------|
| Warehouse worker requested fast scanning and supervisor-only access | Added role-based access (admin vs user) | Matches real workplace privacy expectations |
| Student wanted faster dashboard refresh | Auto-refresh every 5 seconds | Reduces waiting time and increases usability |
| Shop owner wanted mobile access | Blynk integration with remote restart | Enables remote monitoring and control |
| Competitors rely on user filtering & admin dashboards | Added admin dashboard + user-specific history | Brings system closer to market standards |
| Interviewees emphasized simplicity | Clean interface with search & filters | Ensures usability for non-technical users |

This demonstrates that improvements were not random but directly connected to researched real-world needs.

---

## 9. Conclusion

The research showed that a market-ready attendance system must include:

* Clear role-based access
* Remote or mobile accessibility
* Easy viewing of attendance history
* Fast and simple installation
* Secure user authentication

The improved Smart Time Registration system meets these requirements and makes the project practical for small businesses, schools, and community organizations.

---

## 10. Recommendations

Future improvements based on research findings:

* Add SMS or Email notifications
* Allow exporting attendance to CSV
* Add weekly/monthly summary charts
* Integrate NFC/magnetic badge options
* Make a compact version using ESP32 for Bluetooth compatibility

---

#  **References**

Alldus, M. (n.d.). *TimeMoto time and attendance systems.* TimeMoto. [timemoto website](https://www.timemoto.com)

BuddyPunch. (n.d.). *Employee time tracking software.* BuddyPunch. [buddypunch website](https://buddypunch.com)

Chart.js. (n.d.). *Chart.js documentation.* [chartjs website](https://www.chartjs.org/docs/latest)

Blynk IoT Platform. (n.d.). *Blynk documentation.* [blynk website](https://docs.blynk.io)




