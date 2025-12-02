# Code Documentation

This page explains how the code of my Smart Time Registration project works. I added short code snippets for each important part so that the reader understands how everything functions without showing the full code at once.

---

# 1. Project Structure

```
web/
│── backend/
│     ├── post_data.php
│     ├── get_data.php
│
│── index.html
│── script.js
│── style.css
```

---

# 2. Backend Code (PHP)

The backend contains two main files:
**post_data.php** → receives data from the WeMos
**get_data.php** → sends JSON data to the dashboard

---

## 2.1 post_data.php – Insert Check-in/Check-out Scans

This file receives:

* UID
* IN/OUT state

Then it checks if the tag exists and inserts a new scan.

### *Snippet: Fixing the timestamp issue*

```php
date_default_timezone_set('Europe/Amsterdam');
```

This was needed to correct the 1-hour delay in timestamps.

---

### *Snippet: Receiving data from the WeMos*

```php
$uid = $_POST['uid'] ?? '';
$state = $_POST['state'] ?? '';

if ($uid === '' || $state === '') {
    echo json_encode(["success" => false, "message" => "Missing UID or state"]);
    exit;
}
```

---

### *Snippet: Finding the RFID tag in the database*

```php
$stmt = $conn->prepare("SELECT tag_id, user_id FROM rfid_tags WHERE uid = ?");
$stmt->bind_param("s", $uid);
$stmt->execute();
```

---

### *Snippet: Storing the scan*

```php
$stmt = $conn->prepare(
  "INSERT INTO checkins (tag_id, user_id, status, timestamp) VALUES (?, ?, ?, NOW())"
);
$stmt->bind_param("iis", $tag_id, $user_id, $state);
$stmt->execute();
```

---

### *Snippet: Backend JSON response*

```php
echo json_encode([
  "success" => true,
  "user" => $userName,
  "status" => $state
]);
```

---

## 2.2 get_data.php — Returning Dashboard Data

This endpoint returns:

* Latest state of each user
* Full check-in history
* Used by script.js

---

### *Snippet: Query for latest state*

```php
SELECT u.user_id, u.name, c.status, c.timestamp
FROM checkins c
JOIN users u ON c.user_id = u.user_id
WHERE c.id IN (SELECT MAX(id) FROM checkins GROUP BY user_id)
ORDER BY u.name ASC;
```

---

### *Snippet: Query for full history*

```php
SELECT c.id AS record_id, u.user_id, u.name, c.status, c.timestamp
FROM checkins c
JOIN users u ON c.user_id = u.user_id
ORDER BY c.timestamp DESC;
```

---

### *Snippet: JSON output*

```php
echo json_encode([
  "success" => true,
  "latest" => $latest,
  "history" => $history
]);
```

---

#  3. Frontend (HTML, JS, CSS)

---

## 3.1 index.html – Structure of the Dashboard

The HTML file creates:

✔ Navbar with restart button
✔ Filters
✔ Live statistics cards
✔ Employee table
✔ History table
✔ Chart section

---

###  *Snippet: Restart device button*

```html
<button id="restartDevice" class="btn btn-danger btn-sm">Restart Device</button>
```

---

###  *Snippet: Table for live status*

```html
<table class="table" id="employeeTable">
  <thead>
    <tr>
      <th>ID</th>
      <th>Employee</th>
      <th>Status</th>
      <th>Last Action</th>
    </tr>
  </thead>
  <tbody></tbody>
</table>
```

---

###  *Snippet: Chart container*

```html
<div class="card">
  <div class="card-header">Daily Check-in Overview</div>
  <canvas id="checkinChart"></canvas>
</div>
```

---

## 3.2 script.js – Main Logic


This file handles:

* Fetching JSON from get_data.php
* Rendering tables
* Searching and filtering
* Chart.js
* Dark mode
* Restart button logic

---

###  *Snippet: Fetching data every 5 seconds*

```javascript
setInterval(() => {
  if (!filterActive) fetchCheckins();
}, 5000);
```

---

###  *Snippet: Rendering the main table*

```javascript
row.innerHTML = `
  <td>${emp.user_id}</td>
  <td><a href="#" class="employee-link" data-id="${emp.user_id}">${emp.name}</a></td>
  <td class="status-${emp.status}">${emp.status}</td>
  <td>${emp.timestamp}</td>
`;
```

---

###  *Snippet: Showing full history*

```javascript
const records = allHistory.filter(r => r.user_id === userId);
```

---

###  *Snippet: Chart.js*

```javascript
chart = new Chart(ctx, {
  type: "bar",
  data: {
    labels: ["IN", "OUT"],
    datasets: [{ data: [summary.inCount, summary.outCount] }]
  }
});
```

---

###  *Snippet: Restart device from dashboard*

```javascript
fetch("http://192.168.1.133/restart?ts=" + Date.now(), {
  method: "GET",
  mode: "no-cors"
});
```

---


### 3.2.1 UID Login System

After improving the security and user-friendliness of the dashboard, I added a **login system based on RFID UID codes**.
This means the dashboard now works like this:

* **Normal users** only see **their own check-in/out history**
* **Admin user** (Aghyad Othman) can see **the full dashboard**, including:

  * all employees
  * filters
  * statistics
  * the bar chart
  * full tables

To make this work, I added new logic in **script.js** and updated **get_data.php** so that UID and admin flags are included in the JSON response.

---

### *Snippet: Showing the login modal*

```javascript
document.getElementById("uidSubmit").addEventListener("click", async () => {
  const uid = document.getElementById("uidInput").value.trim().toUpperCase();
  if (!uid) return showUIDError("UID is required");

  await loadData(); 
  const user = allLatest.find(u => u.uid && u.uid.toUpperCase() === uid);

  if (!user) {
    showUIDError(" Unknown UID");
    return;
  }

  loggedInUserId = user.user_id;
  loggedInUserName = user.name;
  isAdmin = (user.is_admin == 1);

  document.getElementById("uidModal").classList.add("d-none");

  if (isAdmin) showAdminDashboard();
  else showUserDashboard();
});
```

This code checks the UID and decides whether the user gets admin access or personal access.

---

### *Snippet: Dashboard for normal users*

```javascript
function showUserDashboard() {
  document.querySelector("#employeeTable").closest(".card").classList.add("d-none");
  document.getElementById("stats-cards").classList.add("d-none");
  document.getElementById("searchInput").classList.add("d-none");
  document.getElementById("statusFilter").classList.add("d-none");
  document.getElementById("checkinChart").closest(".card").classList.add("d-none");

  document.getElementById("historyCard").classList.remove("d-none");

  const userRecords = allHistory.filter(r => r.user_id === loggedInUserId);
  // Render only this user's records
}
```

This hides all admin features and shows only the logged-in user’s own history.

---

### *Snippet: Dashboard for admin users*

```javascript
function showAdminDashboard() {
  document.querySelector("#employeeTable").closest(".card").classList.remove("d-none");
  document.getElementById("stats-cards").classList.remove("d-none");
  document.getElementById("searchInput").classList.remove("d-none");
  document.getElementById("statusFilter").classList.remove("d-none");
  document.getElementById("checkinChart").closest(".card").classList.remove("d-none");

  renderMainTable(allLatest);
  updateStats();
  updateChart();
}
```

Admins get full access to the system.

---

### *Snippet: JSON structure now includes UID + admin flag*

```javascript
// From get_data.php
{
  "user_id": 1,
  "name": "Aghyad Othman",
  "uid": "D3A61632",
  "is_admin": 1,
  "status": "IN",
  "timestamp": "2025-12-01 10:15:00"
}
```

This allows the frontend to authenticate the user correctly.

---


### 3.3 style.css – Styling + Dark Mode

---

###  *Snippet: Light & dark color variables*

```css
:root {
  --bg-color: #f7f9fb;
  --text-color: #333;
}

[data-theme='dark'] {
  --bg-color: #0e1117;
  --text-color: #e6e6e6;
}
```

---

###  *Snippet: Table styling*

```css
table {
  background-color: var(--card-bg);
  color: var(--text-color);
}
```

---

###  *Snippet: Status colors*

```css
.status-IN { color: #2e7d32; font-weight: bold; }
.status-OUT { color: #c62828; font-weight: bold; }
```

---

### 3.4 Modern Web Standards Used

For this project I made sure that the front-end follows modern web development standards. I did not use any outdated techniques or older libraries like jQuery. Instead, everything is built with clean ES6 JavaScript using `fetch()`, arrow functions, template literals, and modular logic. The styling is written using CSS variables, dark-mode data attributes, and Bootstrap 5 components, which are currently the common standards for responsive UI development. All scripts and styles are stored locally in my project structure, and the dashboard loads everything without using any external CDNs. This makes the code easier to maintain and closer to how professional web applications are developed today.


# 4. How Everything Works Together

### 1 WeMos scans RFID → sends data to **post_data.php**

### 2 Backend validates + stores record

### 3 Frontend calls **get_data.php** every 5 seconds

### 4 script.js updates table, history, chart, and stats

### 5 Dashboard can restart the WeMos via HTTP

This flow keeps the system reactive, simple, and reliable.

---

# 5. Repository Link

**[🧾 Full Web Code on GitLab](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/tree/main/web?ref_type=heads)**

---


