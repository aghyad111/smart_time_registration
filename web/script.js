/*
  script.js
  Controls dashboard logic: table rendering, filters, charts, login system, restart feature.
  Author: Aghyad Othman
  Date: 2025-12-01
*/



let allLatest = [];
let allHistory = [];
let chart;

// Logged-in user
let loggedInUserId = null;
let loggedInUserName = null;
let loggedInUID = null;
let isAdmin = false;

// ===============================
//  Load Data From Backend
// ===============================
async function loadData() {
  try {
    const response = await fetch("backend/get_data.php");
    const data = await response.json();

    if (!data.success) return;

    allLatest = data.latest;
    allHistory = data.history;

  } catch (err) {
    console.error("Load error:", err);
  }
}

// Run on page load
document.addEventListener("DOMContentLoaded", async () => {
  await loadData();
  initTheme();
});

// ===============================
//  UID Login (Modal)
// ===============================
document.getElementById("uidSubmit").addEventListener("click", async () => {
  const uid = document.getElementById("uidInput").value.trim().toUpperCase();

  if (!uid) return showUIDError("UID is required");

  await loadData();

  const user = allLatest.find(u => u.uid && u.uid.toUpperCase() === uid);

  if (!user) {
    showUIDError("❌ Unknown UID");
    return;
  }

  loggedInUserId = user.user_id;
  loggedInUserName = user.name;
  loggedInUID = uid;
  isAdmin = (user.is_admin == 1);

  document.getElementById("uidModal").classList.add("d-none");

  if (isAdmin) {
    showAdminDashboard();
  } else {
    showUserDashboard();
  }
});

function showUIDError(msg) {
  const e = document.getElementById("uidError");
  e.textContent = msg;
  e.classList.remove("d-none");
}

// ===============================
//  USER DASHBOARD
// ===============================
function showUserDashboard() {
  document.querySelector("#employeeTable").closest(".card").classList.add("d-none");
  document.getElementById("stats-cards").classList.add("d-none");
  document.getElementById("filtersRow").classList.add("d-none");
  document.getElementById("chartCard").classList.add("d-none");

  document.getElementById("historyCard").classList.remove("d-none");

  const tbody = document.querySelector("#historyTable tbody");
  tbody.innerHTML = "";

  const records = allHistory.filter(r => r.user_id === loggedInUserId);

  records.forEach(r => {
    const row = document.createElement("tr");
    row.innerHTML = `
      <td>${r.record_id}</td>
      <td class="status-${r.status}">${r.status}</td>
      <td>${r.timestamp}</td>
    `;
    tbody.appendChild(row);
  });

  document.getElementById("historyTitle").textContent =
    `${loggedInUserName} — Your Check-in/Out History`;
}

// ===============================
//  ADMIN DASHBOARD
// ===============================
function showAdminDashboard() {
  document.querySelector("#employeeTable").closest(".card").classList.remove("d-none");
  document.getElementById("stats-cards").classList.remove("d-none");
  document.getElementById("filtersRow").classList.remove("d-none");
  document.getElementById("historyCard").classList.add("d-none");
  document.getElementById("chartCard").classList.remove("d-none");

  applyFilters();   // always render according to current filters
  updateStats();
  updateChart();
}

// ===============================
// Show history for a specific employee (admin view)
// ===============================
function showEmployeeHistory(userId, name) {
  // Hide admin dashboard components
  document.querySelector("#employeeTable").closest(".card").classList.add("d-none");
  document.getElementById("stats-cards").classList.add("d-none");
  document.getElementById("filtersRow").classList.add("d-none");
  document.getElementById("chartCard").classList.add("d-none");

  // Show history card
  document.getElementById("historyCard").classList.remove("d-none");

  const tbody = document.querySelector("#historyTable tbody");
  tbody.innerHTML = "";

  const records = allHistory.filter(r => r.user_id == userId);

  records.forEach(r => {
    const row = document.createElement("tr");
    row.innerHTML = `
      <td>${r.record_id}</td>
      <td class="status-${r.status}">${r.status}</td>
      <td>${r.timestamp}</td>
    `;
    tbody.appendChild(row);
  });

  document.getElementById("historyTitle").textContent =
    `${name} — Check-in/Out History`;

  // Back button returns to admin dashboard
  document.getElementById("backButton").onclick = () => {
    showAdminDashboard();
  };
}

// ===============================
// Search + Status Filter
// ===============================
function applyFilters() {
  const search = document.getElementById("searchInput").value.toLowerCase();
  const status = document.getElementById("statusFilter").value;

  let filtered = allLatest;

  if (search) {
    filtered = filtered.filter(e =>
      e.name.toLowerCase().includes(search) ||
      String(e.user_id).includes(search)
    );
  }

  if (status !== "ALL") {
    filtered = filtered.filter(e => e.status === status);
  }

  renderMainTable(filtered);
}

// ===============================
// Render Main Table (Admin)
// ===============================
function renderMainTable(data) {
  const tbody = document.querySelector("#employeeTable tbody");
  tbody.innerHTML = "";

  if (!data.length) {
    tbody.innerHTML = `<tr><td colspan="4" class="text-center">No data</td></tr>`;
    return;
  }

  data.forEach(emp => {
    const row = document.createElement("tr");
    row.innerHTML = `
      <td>${emp.user_id}</td>
      <td class="employee-link text-primary" style="cursor:pointer;"
          data-user-id="${emp.user_id}" data-user-name="${emp.name}">
        ${emp.name}
      </td>
      <td class="status-${emp.status}">${emp.status}</td>
      <td>${emp.timestamp}</td>
    `;
    tbody.appendChild(row);
  });

  // Attach click handlers AFTER rows are in the DOM
  tbody.querySelectorAll(".employee-link").forEach(cell => {
    const id = cell.dataset.userId;
    const name = cell.dataset.userName;
    cell.addEventListener("click", () => {
      showEmployeeHistory(id, name);
    });
  });
}

// ===============================
// Stats (Admin)
// ===============================
function updateStats() {
  document.getElementById("inCount").textContent =
    allLatest.filter(e => e.status === "IN").length;

  document.getElementById("outCount").textContent =
    allLatest.filter(e => e.status === "OUT").length;

  document.getElementById("totalEmployees").textContent = allLatest.length;
}

// ===============================
// Chart (Admin)
// ===============================
function updateChart() {
  const ctx = document.getElementById("checkinChart");

  const inCount = allLatest.filter(e => e.status === "IN").length;
  const outCount = allLatest.filter(e => e.status === "OUT").length;

  if (!chart) {
    chart = new Chart(ctx, {
      type: "bar",
      data: {
        labels: ["Checked IN", "Checked OUT"],
        datasets: [{
          label: "Employees",
          data: [inCount, outCount],
          backgroundColor: ["green", "red"],
        }]
      }
    });
  } else {
    chart.data.datasets[0].data = [inCount, outCount];
    chart.update();
  }
}

// ===============================
// Auto-refresh every 5 seconds
// ===============================
setInterval(async () => {
  if (!loggedInUserId) return;

  await loadData();

  if (isAdmin) {
    // Only update data; keep current view (dashboard or history)
    updateStats();
    updateChart();
    applyFilters();   // keeps search & filter active
  } else {
    showUserDashboard();
  }
}, 5000);

// ===============================
// Dark/Light theme Toggle
// ===============================
function initTheme() {
  const themeToggle = document.getElementById("themeToggle");
  const body = document.body;
  const saved = localStorage.getItem("theme");

  if (saved) {
    body.setAttribute("data-theme", saved);
    themeToggle.textContent =
      saved === "dark" ? "☀️ Light Mode" : "🌙 Dark Mode";
  }

  themeToggle.addEventListener("click", () => {
    const newTheme = (body.getAttribute("data-theme") === "dark") ? "light" : "dark";
    body.setAttribute("data-theme", newTheme);
    localStorage.setItem("theme", newTheme);
    themeToggle.textContent =
      newTheme === "dark" ? "☀️ Light Mode" : "🌙 Dark Mode";
  });
}

// ===============================
// Restart device
// ===============================
document.getElementById("restartDevice").addEventListener("click", () => {
  if (!confirm("Restart device?")) return;

  fetch("http://192.168.1.133/restart?ts=" + Date.now(), {
    method: "GET",
    mode: "no-cors",
  });

  alert("Device restarting…");
});
