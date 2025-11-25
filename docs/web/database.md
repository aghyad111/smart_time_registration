
# 🗄️ Database Documentation

This part explains how I designed and implemented the database for my Smart Time Registration project. The database is the center of the system because every check-in/out action from the WeMos is stored here, and the dashboard reads from this same database.

My goal was to make the structure clean, simple, and flexible, so that the system doesn’t break if more users, tags, or features are added later.

---

## 1. Database Overview

The project uses **three tables**:

1. `users`
2. `rfid_tags`
3. `checkins`

Each table has a clear role:

| Table         | Purpose                                        |
| ------------- | ---------------------------------------------- |
| **users**     | Stores employee information                    |
| **rfid_tags** | Stores the RFID tag UID and links it to a user |
| **checkins**  | Stores every IN/OUT action with a timestamp    |

This setup avoids duplicate data and keeps everything organized.

---

## 2. Database Diagram (ERD)

Below is the diagram I designed in MySQL Workbench:

![Wiring Diagram – Smart Time Registration](../assets/database_erd.JPG)

### Explanation of the Relationships

* **One user can have one RFID tag.**
* **Each RFID tag can be scanned many times**, so all scans go into `checkins`.
* The `checkins` table links back to both `rfid_tags` and `users` with foreign keys.

This makes it easy to get the latest status of every employee and to show their full history.

---

## 3. Table Descriptions

### 3.1 users Table

This table stores the basic employee data.

| Column     | Type         | Description                 |
| ---------- | ------------ | --------------------------- |
| user_id    | INT (PK)     | Unique ID for each employee |
| name       | VARCHAR(100) | Employee name               |
| email      | VARCHAR(100) | Optional                    |
| department | VARCHAR(100) | Optional                    |
| created_at | TIMESTAMP    | Saved automatically         |

**Why I designed it like this:**
I kept the table simple because I only need the name for the dashboard. Email and department are optional for future expansion.

---

### 3.2 rfid_tags Table

This is where each RFID tag UID is stored.

| Column  | Type        | Description                       |
| ------- | ----------- | --------------------------------- |
| tag_id  | INT (PK)    | Unique tag record                 |
| uid     | VARCHAR(50) | The real UID scanned by the WeMos |
| user_id | INT (FK)    | Links the tag to a user           |

**Why I chose this structure:**
Every UID must be unique, so I added a `UNIQUE` constraint.
This prevents duplicate tags in the system.

---

### 3.3 checkins Table

Every scan from the WeMos gets inserted here.

| Column    | Type             | Description                            |
| --------- | ---------------- | -------------------------------------- |
| id        | INT (PK)         | Unique entry                           |
| tag_id    | INT (FK)         | The tag scanned                        |
| user_id   | INT (FK)         | The employee                           |
| status    | ENUM("IN","OUT") | Whether it was a check-in or check-out |
| timestamp | DATETIME         | Exact time of the scan                 |

**Why both tag_id and user_id?**
This makes the system faster and easier to work with:

* The API doesn’t need extra joins
* The dashboard loads instantly
* History stays readable and accurate

---

## 4. Normalization

The database is fully normalized:

### ✔ 1NF

Each column has atomic values.

### ✔ 2NF

All non-key columns depend on the primary key.

### ✔ 3NF

No redundant data.
For example, I don’t store the employee name inside the checkins table.

---

## 5. SQL Creation Script

This is the exact script used in my project:

```sql
CREATE TABLE `users` (
  `user_id` int(11) NOT NULL AUTO_INCREMENT,
  `name` varchar(100) NOT NULL,
  `email` varchar(100) DEFAULT NULL,
  `department` varchar(100) DEFAULT NULL,
  `created_at` timestamp NOT NULL DEFAULT current_timestamp(),
  PRIMARY KEY (`user_id`)
) ENGINE=InnoDB AUTO_INCREMENT=3 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;


CREATE TABLE `rfid_tags` (
  `tag_id` int(11) NOT NULL AUTO_INCREMENT,
  `uid` varchar(50) NOT NULL,
  `user_id` int(11) NOT NULL,
  PRIMARY KEY (`tag_id`),
  UNIQUE KEY `uid` (`uid`),
  KEY `user_id` (`user_id`),
  CONSTRAINT `rfid_tags_ibfk_1` FOREIGN KEY (`user_id`) REFERENCES `users` (`user_id`)
) ENGINE=InnoDB AUTO_INCREMENT=3 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;


CREATE TABLE `checkins` (
  `id` int(11) NOT NULL AUTO_INCREMENT,
  `tag_id` int(11) NOT NULL,
  `user_id` int(11) NOT NULL,
  `status` enum('IN','OUT') NOT NULL,
  `timestamp` datetime DEFAULT current_timestamp(),
  PRIMARY KEY (`id`),
  KEY `tag_id` (`tag_id`),
  KEY `user_id` (`user_id`),
  CONSTRAINT `checkins_ibfk_1` FOREIGN KEY (`tag_id`) REFERENCES `rfid_tags` (`tag_id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `checkins_ibfk_2` FOREIGN KEY (`user_id`) REFERENCES `users` (`user_id`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=7 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
```

---

## 6. Example Data

Here is an example of how employees and tags can be added:

```sql
INSERT INTO users (user_id, name, email, department) VALUES
(1, 'Aghyad Othman', 'aghyad@hva.nl', 'ICT'),
(2, 'Rawan Kaabour', 'rawan@hva.nl', 'Administration');

INSERT INTO rfid_tags (tag_id, uid, user_id) VALUES
(1, 'D3A61632', 1),
(2, 'D7E54165', 2);
```

---

## 7. How the API Uses the Database

### POST request (from the WeMos)

The WeMos sends:

```
uid=xxxxxxx
state=IN/OUT
```

The backend:

* Finds the correct user
* Inserts a new record
* Returns JSON back to the WeMos

### GET request (dashboard)

The dashboard reads:

* Latest status for each employee
* Full history for the details page
* Data for the chart

---

## 8. Fixing the Timestamp Problem

Originally, every check-in came with **one-hour delay**.
To fix this, I added:

```php
date_default_timezone_set('Europe/Amsterdam');
```

This fixed the timestamps permanently.

---

## 9. Why This Database Fits the Project

* Simple but powerful
* Easy to maintain
* Works perfectly with the embedded device
* Dashboard loads fast
* Expandable for future features


---

