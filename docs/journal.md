# **Learning Journal – Smart Time Registration Project**

## **Project Overview**

The **Smart Time Registration** project is an IoT attendance system that uses RFID technology to automatically log employee check-ins and check-outs. The system is built with:

* **WeMos D1 Mini (ESP8266)**
* **RC522 RFID reader**
* **PHP + MariaDB backend (Docker)**
* **JavaScript dashboard**
* **3D-printed enclosure**

The project ran over **10 weeks**, divided into:

* **Weeks 1–3:** Sprint Preparation
* **Weeks 4–6:** Sprint 1 (Embedded + Backend + Dashboard Start)
* **Weeks 7–9:** Sprint 2 (Dashboard Completion, UX, RTM, 3D Printing)
* **Week 10:** Final Integration & Submission

**Deadline:** 19 December

---

# **Weeks 1–3 — Sprint Preparation Phase**

Although the GitLab repository and project structure were already created and maintained by the HvA, I still needed to understand how everything was organised and how I was expected to work inside that structure.

---

## **Week 1 – Understanding the Structure & Setting My Workflow**

In Week 1, I explored the pre-made GitLab repository and learned where every part of the documentation belonged (embedded, web, UX, research). I also studied the IoT blueprint criteria on the DLO, which helped me understand exactly what I needed to deliver by the end of the project.

Since I work individually, I created my own *samenwerkingscontract* to guide my workflow:

* Commit at least **4 times per workday**
* Keep documentation clear and up to date
* Work in sprints with planning, implementing, and reflecting
* Use Visual Studio Code for development

This helped me stay structured, similar to the Agile approach.

This follows common [Scrum workflow principles](https://scrumguides.org), which emphasise transparency and incremental progress.

---

## **Week 2 – Requirements Analysis & Planning**

This week I went through all project requirements (functional, non-functional, UX, and research).
I created a **10-week project planning**, splitting tasks into two sprints and a final delivery week.

I also reviewed the backend setup using Docker. Learning how the containers worked (PHP, MariaDB, phpMyAdmin) helped me avoid local installation issues and made testing more consistent across devices.

This reflects modern [container-based DevOps practices](https://www.docker.com/resources/what-container).


---

## **Week 3 – First RFID Tests & Debugging**

Week 3 was my first real hands-on week with the RC522 RFID reader.

I faced several issues:

* unstable UID readings
* some tags were not detected
* wiring was extremely sensitive
* the library sometimes returned "MFRC522 Authentication Error"

After checking wiring diagrams, testing other examples, and selecting the right library, I managed to get **stable and reliable UID readings**.
This step was essential before connecting the embedded part to the backend.

RFID modules like the RC522 are known to be sensitive to wiring and voltage fluctuations.

This week I also worked on creating the first version of the database for the Smart Time Registration system. I designed the three main tables the system needs: **users**, **rfid_tags**, and **checkins**. At first, the goal was simply to store the UID and the IN/OUT status coming from the WeMos without errors.

While building this first version, I learned that the design of the database directly affects how easy or hard it is to write the backend. Even small changes in column types or relationships can impact how the API inserts or fetches the data. This early setup helped me understand how the data flows through the project: from scanning the RFID tag, to inserting the record in MySQL, and then showing it on the dashboard.

This was my first moment where I realized that a clean and simple structure is important before adding more advanced logic later.


---

# **Weeks 4–6 — Sprint 1 (IoT Core + Backend + Dashboard Start)**

## **Week 4 – Backend Communication & JSON Debugging**

My main focus in Week 4 was getting the WeMos to communicate correctly with the backend.

I updated:

* `post_data.php` → to store the UID and timestamp in the database
* `get_data.php` → to return a clean and structured JSON response

In the beginning, the system returned `"check"` instead of the real UID. Using the browser Developer Tools (Network tab), I inspected the raw JSON output and discovered a max-length issue and incorrect array formatting. After fixing these problems, the backend finally returned the correct UID and timestamp.

This was my first big breakthrough: **seeing real attendance data arrive correctly in phpMyAdmin and in the JSON response**.
At this stage, the frontend dashboard was not built yet, but confirming clean backend output was an essential step before starting the dashboard in Week 5.

Testing APIs separately before frontend integration follows good  
[REST API design principles](https://www.oreilly.com/library/view/rest-api-design/9781449317904/).


### Redesigning the Database and Creating the ERD

During this period, I redesigned the database to make it more organized and scalable. At first I only focused on making it work, but later I updated the structure so that it follows proper normalization (1NF, 2NF, 3NF). I also created an ERD in MySQL Workbench to visualize the relationships.

The ERD helped me understand how each table connects:
- one user → one RFID tag  
- each tag → many check-in/out records  

By creating the ERD, I could see why certain decisions made the system stronger, such as keeping check-ins in a separate table and enforcing foreign keys. This also made the backend queries more reliable, because every record is linked correctly to both a tag and a user.

This step gave me a better understanding of why database design matters in real IoT projects, not just coding.


---

## **Week 5 – Starting the Dashboard Frontend**

This was the week I truly started building the dashboard.

The first version was extremely basic — just a plain table. When real data arrived from the backend, I realized how important it was to make the layout clear and readable.

I prepared the structure for:

* table layout
* future filters and search
* real-time updates
* user/admin separation

This was my first time connecting live IoT data to a JavaScript frontend.

---

## **Week 5–6 – Dashboard Features & Real-Time Updates**

During these two weeks, I worked on core dashboard functionality:

* color-coded IN/OUT statuses
* auto-refresh every 5 seconds
* search bar
* filtering by status
* cleaner, more readable table formatting

### **Major technical challenge:**

The auto-refresh caused duplicated rows and sometimes overwrote the admin dashboard with the user view.

### **How I solved it:**

I separated the UI update functions from the data-fetching functions, which stabilised the dashboard.

### **Additional learning:**

These weeks improved my JavaScript and frontend skills:

* working with JSON data
* updating the DOM dynamically
* avoiding race conditions
* debugging with console logs
* using browser Developer Tools effectively

This was one of the most important learning phases of the project.

---

## **Week 6 – Admin vs User Logic & UID Login Modal**

After building the basic UI, I implemented **role-based access**.

### Adding Admin Validation Using the Database

This week I added the logic for admin permissions in the system by introducing the **is_admin** column in the users table. My dashboard does not use a password login, so the UID itself must determine what the user is allowed to see. Because of that, the backend now checks the UID, finds the matching user, and reads the is_admin value to decide whether the person is an admin or a normal user.

This change made the system more realistic and safer. Instead of hard-coding admin rights in JavaScript, the role is stored in the database and returned to the frontend through JSON. I learned how authorization should be handled: the backend must control access, not the frontend. This made the dashboard flexible, because I can now add more admins simply by updating the database instead of modifying code.


### Requirements:

* Admin → full employee list + charts + filters
* Normal user → only their own history

At first, every UID loaded the admin view.
I solved this by restructuring my validation logic in both:

* PHP backend
* JavaScript frontend

Then I created a **UID login modal** that appears before entering the dashboard.

Now:

* Only **my UID** loads the admin dashboard
* Other UIDs load a personal history view

This approach helps avoid common access-control issues described in  
[OWASP IoT security guidelines](https://owasp.org/www-project-internet-of-things/).


---

# **Weeks 7–9 — Sprint 2 (Blynk, UX, Research, 3D Printing)**

## **Week 7 – Mobile Integration via Blynk**

One of the Research-to-Market requirements was mobile functionality.

I integrated **Blynk**, allowing me to control the device remotely.
I added a restart function using:

```cpp
Blynk.virtualWrite(V1, "Restarting...");
ESP.restart();
```

This made the system feel more like a real product that small businesses could use.

This week also taught me:

* event-driven IoT logic
* syncing backend → cloud → device
* asynchronous communication

I configured the virtual pins based on the  
[official Blynk IoT documentation](https://docs.blynk.io).

---

## **Week 8 – UX Design, Tinkercad Modeling & 3D Printing**

This Week I focused on the physical enclosure.

### **Main problems I encountered:**

* USB port too small
* enclosure height too low for wiring
* LCD window not aligned
* RFID scan area too tight

These issues showed me how important tolerances are in 3D printing.

According to the  
[FDM 3D printing guidelines](https://ultimaker.com/learn/design-guidelines-for-fdm-3d-printing),  
components require 0.5–1 mm tolerance for proper fitting.

I also faced soldering challenges:

### **Soldering Issues**

I had to desolder and resolder the RC522 pins.
One pad got overheated and stopped working.
This taught me to:

* lower soldering iron temperature
* use flux to avoid burning pads
* test continuity with a multimeter
* test the RC522 with basic sketches before mounting

These hands-on challenges improved my hardware confidence.

---

## **Week 9 – User Testing, UI Improvements & Documentation**

This week I performed guerilla testing with five participants.
Their feedback revealed:

* unclear scan position
* small LCD text
* dashboard readability issues
* enclosure tolerances slightly off

### Improvements I made:

* added “Scan Here” labeling
* increased LCD font clarity
* cleaned dashboard labels and sorting
* adjusted enclosure dimensions for easier scanning

### Documentation Focus

Week 9 was also heavy on:

* screenshots
* wiring diagrams
* UX pages
* Research-to-Market writing
* embedding videos into the portfolio

This follows established [usability principles](https://www.nngroup.com/articles/usability-101-introduction-to-usability/)  
which emphasise early user feedback.

---

# **Week 10 – Final Integration & Submission**

The last week was intense. I had to:

* assemble the final enclosure
* capture screenshots and videos
* finish all UX, RTM, Embedded, and Web documentation
* clean unused code
* run full system testing

The Makerslab printers were often fully booked, which limited how many reprints I could make. I focused on getting the functional design finished in time.

This week taught me a lot about:

* prioritising tasks under pressure
* choosing “good enough” solutions
* finishing a complete, working product within a strict deadline

---

# **Final Reflection**

This project helped me grow in multiple areas:

### **Technical Skills**

* RFID communication
* JSON / API debugging
* JavaScript DOM manipulation
* PHP backend logic
* SQL JOIN queries
* IoT→Backend→Frontend data flow
* Blynk mobile integration
* 3D modelling and printing
* soldering and electronics testing

### **UX & Product Design**

* user testing
* interface clarity
* role separation
* physical design constraints
* Research-to-Market thinking

### **What I would improve if I had more time**

* redesign enclosure with better internal cable management
* add mobile notifications in Blynk
* add CSV export to the dashboard
* create a more modern UI
* add QR-code login instead of typing UID

Overall, I am satisfied with the final product. It is functional, tested, well-documented, and follows the criteria's of the course. I also gained confidence in working across embedded systems, backend development, frontend dashboards, UX design, and 3D printing.

---

# **References**

Schwaber, K., & Sutherland, J. (2020). *The Scrum Guide*.
[https://scrumguides.org](https://scrumguides.org)

Merkel, D. (2014). *Docker: Lightweight Linux Containers*.
[https://www.docker.com](https://www.docker.com)

Masse, M. (2012). *REST API Design Rulebook*.
[https://www.oreilly.com/library/view/rest-api-design/9781449317904/](https://www.oreilly.com/library/view/rest-api-design/9781449317904/)

OWASP Foundation. (2023). *IoT Top 10 – Access Control*.
[https://owasp.org/www-project-internet-of-things/](https://owasp.org/www-project-internet-of-things/)

Ultimaker. (2023). *Design Guidelines for FDM 3D Printing*.
[https://ultimaker.com/learn/design-guidelines-for-fdm-3d-printing](https://ultimaker.com/learn/design-guidelines-for-fdm-3d-printing)

Nielsen, J. (2012). *Usability 101: Introduction to Usability*.
[https://www.nngroup.com/articles/usability-101-introduction-to-usability/](https://www.nngroup.com/articles/usability-101-introduction-to-usability/)

Blynk IoT Documentation (2024).
[https://docs.blynk.io](https://docs.blynk.io)

---
