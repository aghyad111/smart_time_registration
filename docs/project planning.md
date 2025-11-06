# 📅 Project Planning – Smart Time Registration

## 🧩 Overview
The **Smart Time Registration** project is planned out over **10 weeks**. It starts with getting ready for the project, then two main sprints, and wraps up with testing and documentation.

This plan makes sure every step, from the start to the finish, is clear, easy to follow, and matches what we need to get done.

Each week has tech goals, documentation tasks, and time to think about how it’s going, so we stay on track to hit the **final deadline on December 17**.

---

## 🗓️ Week-by-Week Plan

### **Weeks 1–3: Getting Ready for the Sprint**
**Goal:** Figure out the project layout, what tools we’ll use, and what the system needs.
**Main Tasks:**
- Decide what we want to achieve with the project, what we want to learn, and how big the project will be.
- Write and sign the **Collaboration Agreement**.
- Set up the **project structure** on GitLab and get **MkDocs** ready for documentation.
- Put together the **project plan** and **sprint overview** documents.
- Get the development environment set up (Visual Studio Code, Git, XAMPP).
- Look into the RFID module (RC522) and try out talking to the WeMos D1 Mini.
- Write down all the prep steps and save changes to GitLab regularly.

**What You’ll Turn In:**
- Collaboration Agreement
- Project Plan
- First Look and Tests of Components

---

### **Weeks 4–6: Sprint 1 – Building the Basics (Backend, Hardware)**
**Goal:** Create the main IoT thing that lets people check in and out with RFID.
**Main Tasks:**
- Hook up and test the **WeMos D1 Mini** with the **RC522 RFID reader**.
- Write code to read **RFID UIDs** and send the data to the backend.
- Build a **PHP + MySQL** backend to store RFID check-in/out info.
- Set up and test the **database structure** (tables for users, check-ins, and logs).
- Check that the IoT device and backend can talk to each other using HTTP requests.
- Write it all down, like code bits and wiring diagrams.

**What You’ll Turn In:**
- Working version of the IoT system (RFID to backend)
- Diagram of the database layout
- Updated documentation and saved changes

---

### **Weeks 7–9: Sprint 2 – Web Dashboard, Hooking It All Up**
**Goal:** Add a dashboard to the system and make it better for users.
**Main Tasks:**
- Design and build a **web dashboard** that shows attendance data.
- Show check-in and check-out logs that update on their own (using PHP and JavaScript).
- Add indicators and error messages (for example, “Tag Not Registered”).
- Check that the system is stable and data moves smoothly between the frontend and backend.
- Clean up the code and get ready to show off the project.
- Get feedback from classmates or the teacher and make improvements.

**What You’ll Turn In:**
- Web dashboard that works
- System all hooked up (hardware + backend + dashboard)
- Feedback from others and what you changed

---

### **Week 10: Wrapping Up, Handing It In**
**Goal:** Finish, test, and present the complete IoT thing.
**Main Tasks:**
- Do **full testing** of the whole system (RFID → backend → dashboard).
- Finish the project documentation in MkDocs (system setup, UX, learning log, etc.).
- Get the final **portfolio** and **working demo** ready and hand them in.
- Think about what you learned and how you grew.

**What You’ll Turn In:**
- Final portfolio and GitLab place
- IoT system fully tested and ready to be graded
- What you learned and how you rate yourself

---

## 🧭 Quick Timeline

| Phase | Weeks | What We're Doing | What You'll Turn In |
|-------|--------|--------|------------------|
| Sprint Prep | 1–3 | Planning, setup, looking into things | Collaboration contract, research results |
| Sprint 1 | 4–6 | Basic IoT stuff | RFID system + backend + database |
| Sprint 2 | 7–9 | Dashboard ; making it work together | Web dashboard that works |
| Wrapping Up | 10 | Testing ; documentation | Final portfolio and working demo |

---

## 🛠️ Tools and Platforms
- **Hardware:** WeMos D1 Mini, RC522 RFID Reader, RFID tags, LCD Screen, LED
- **Software:** Visual Studio Code, XAMPP (PHP ; MySQL), GitLab, MkDocs
- **How We Work:** Sprint-based, saving changes daily, Definition of Done for each thing to turn in
