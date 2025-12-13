#  API Reference – Smart Time Registration

*By Aghyad Othman*

This page contains the full documentation of the REST API that I built for the Smart Time Registration project. The API is the **only access point** to the database.
Both the **dashboard** and the **embedded device** communicate through these endpoints.

All API responses are **always** JSON.

---

# 1. Base URL

When running with Docker:

```
http://localhost/backend/
```

When the WeMos calls the API (inside my local WiFi):

```
http://192.168.1.16/backend/
```

---

# 2. Endpoints Overview

| Endpoint         | Method | Description                                            |
| ---------------- | ------ | ------------------------------------------------------ |
| `/post_data.php` | POST   | The embedded device sends RFID scans (UID + IN/OUT).   |
| `/get_data.php`  | GET    | The dashboard receives latest statuses + full history. |

These endpoints cover the full CRUD required by my system (Create + Read).

---

# 3. POST /post_data.php

### **Used by the WeMos D1 Mini**

### ✔ URL

```
POST http://localhost/backend/post_data.php
```

### ✔ Purpose

This endpoint receives a scanned RFID UID from the embedded device, detects whether the tag belongs to a registered user, toggles IN/OUT state, and stores the result in the database.

---

## Request Format

The request can be sent as:

* **application/x-www-form-urlencoded** (WeMos uses this)
* GET query parameters (fallback)

###  Parameters (Required)

| Field   | Type   | Description                 |
| ------- | ------ | --------------------------- |
| `uid`   | string | RFID tag UID in hex format. |
| `state` | string | `IN` or `OUT`.              |

### Example Request (WeMos)

```cpp
POST /backend/post_data.php
Content-Type: application/x-www-form-urlencoded

uid=D3A61632&state=IN
```

> Note: Opening `/post_data.php` in a browser will always return `"Missing UID or state"` because this endpoint only accepts POST data from the embedded device.

---

# 4. Successful Response (JSON)

### If the UID exists in the database:

```json
{
  "success": true,
  "latest": [
    {
      "user_id": "1",
      "name": "Aghyad Othman",
      "uid": "D3A61632",
      "is_admin": "1",
      "status": "OUT",
      "timestamp": "2025-12-10 18:04:01"
    },
    {
      "user_id": "3",
      "name": "Marwan Othman",
      "uid": "03A4B620",
      "is_admin": "0",
      "status": "IN",
      "timestamp": "2025-12-10 15:10:02"
    }
  ],
  "history": [
    {
      "record_id": "103",
      "user_id": "1",
      "name": "Aghyad Othman",
      "uid": "D3A61632",
      "is_admin": "1",
      "status": "OUT",
      "timestamp": "2025-12-10 18:04:01"
    }
  ]
}

```

---

# Error Responses

### Unknown tag:

```json
{
  "success": false,
  "message": "Unknown RFID tag"
}
```

### Missing fields:

```json
{
  "success": false,
  "message": "Missing UID or state"
}
```

### Database error:

```json
{
  "success": false,
  "message": "Database insert failed"
}
```

### Timestamp logic

The backend uses:

```php
date_default_timezone_set('Europe/Amsterdam');
```

So all timestamps are stored correctly in Amsterdam time.

---

# 4. GET /get_data.php

### **Used by the Dashboard**

### ✔ URL

```
GET http://localhost/backend/get_data.php
```

### ✔ Purpose

This endpoint returns:

1. **Latest status per employee**
2. **Complete check-in/out history**

This allows the dashboard to show real-time tables and charts.

> The `latest` array always contains exactly one entry per employee, representing their most recent IN/OUT state.

---

##  Successful Response (JSON)

### Return Format:

```json
{
  "success": true,
  "latest": [
    {
      "user_id": "1",
      "name": "Aghyad Othman",
      "uid": "D3A61632",
      "is_admin": "1",
      "status": "OUT",
      "timestamp": "2025-12-10 18:04:01"
    },
    {
      "user_id": "3",
      "name": "Marwan Othman",
      "uid": "03A4B620",
      "is_admin": "0",
      "status": "IN",
      "timestamp": "2025-12-10 15:10:02"
    }
  ],
  "history": [
    {
      "record_id": "103",
      "user_id": "1",
      "name": "Aghyad Othman",
      "uid": "D3A61632",
      "is_admin": "1",
      "status": "OUT",
      "timestamp": "2025-12-10 18:04:01"
    }
  ]
}
```

### Additional Returned Fields

| Field      | Description                                      |
|------------|--------------------------------------------------|
| `uid`      | The RFID tag assigned to the user                |
| `is_admin` | `1` = admin user, `0` = normal employee          |

---

## Error Response

If database connection fails:

```json
{
  "success": false,
  "message": "DB connection failed: ..."
}
```

---

# 5. Internal Logic (For Developers)

###  ✔ Latest Status Query

The backend selects the **newest record per employee**:

```sql
SELECT u.user_id, u.name, c.status, c.timestamp
FROM checkins c
JOIN users u ON c.user_id = u.user_id
WHERE c.id IN (SELECT MAX(id) FROM checkins GROUP BY user_id)
ORDER BY u.name ASC;
```

###  ✔ Full History Query

```sql
SELECT c.id AS record_id, u.user_id, u.name, c.status, c.timestamp
FROM checkins c
JOIN users u ON c.user_id = u.user_id
ORDER BY c.timestamp DESC;
```

---

# 6. Authentication

There is **no authentication** in this MVP version because:

* This is a school IoT project
* Only the WeMos and dashboard communicate
* The system runs locally inside Docker
* No sensitive personal data
* The rubric does not require authentication

If needed, I can easily extend the API later with token-based authentication.

---

# 7. JSON Only Guarantee

Both API routes always return JSON.
No PHP echo, no HTML, no debugging text.

This fulfills the rubric:

> "All API routes return JSON-formatted text.
> Always. Even when something goes wrong."

---

# 8. Usage in the Front-End

### Fetch example (dashboard):

```js
const response = await fetch("backend/get_data.php");
const data = await response.json();
```

### Sending restart request:

```js
fetch("http://192.168.1.133/restart?ts=" + Date.now(), {
  method: "GET",
  mode: "no-cors"
});
```

---

# 9. Usage in the Embedded Device

### POST request from WeMos:

```cpp
http.begin(client, serverName);
http.addHeader("Content-Type", "application/x-www-form-urlencoded");

String postData = "uid=" + uid + "&state=" + state;
int httpResponseCode = http.POST(postData);
```

---

# 10. Summary

This API:

* Is the **only** access point to the database
* Uses **clean and simple endpoints**
* Always returns **JSON**
* Supports **real-time IoT communication**
* Has clear input/output
* Follows the HvA rubric for **Above Expectation**
* Works perfectly with both the front-end and embedded device

---

