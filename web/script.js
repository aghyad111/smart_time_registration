let allLatest = [];
let allHistory = [];
let chart;

// ⭐ NEW: Track whether a filter is active
let filterActive = false;

// === Fetch data from backend ===
async function fetchCheckins() {
  try {
    const response = await fetch("backend/get_data.php");
    const data = await response.json();

    if (data.success) {
      allLatest = data.latest;
      allHistory = data.history;

      // Update main table ONLY if no filter is active
      if (!filterActive) {
        renderMainTable(allLatest);
      }

      // Update stats & chart always
      updateStatsAndChart({
        inCount: allLatest.filter(e => e.status === "IN").length,
        outCount: allLatest.filter(e => e.status === "OUT").length,
        totalEmployees: allLatest.length
      });
    } else {
      renderEmptyMainTable();
    }
  } catch (error) {
    console.error("Error fetching data:", error);
  }
}

// === Render main employee table (latest only) ===
function renderMainTable(data) {
  const tbody = document.querySelector("#employeeTable tbody");
  tbody.innerHTML = "";

  if (!data || data.length === 0) {
    renderEmptyMainTable();
    return;
  }

  data.forEach(emp => {
    const row = document.createElement("tr");
    row.innerHTML = `
      <td>${emp.user_id}</td>
      <td><a href="#" class="employee-link" data-id="${emp.user_id}" data-name="${emp.name}">${emp.name}</a></td>
      <td class="status-${emp.status}">${emp.status}</td>
      <td>${emp.timestamp}</td>
    `;
    tbody.appendChild(row);
  });

  document.querySelectorAll(".employee-link").forEach(link => {
    link.addEventListener("click", e => {
      e.preventDefault();
      const userId = e.target.dataset.id;
      const userName = e.target.dataset.name;
      showEmployeeHistory(userId, userName);
    });
  });
}

// === Filter Functionality (Main Table Only) ===
function applyFilters() {
  const searchValue = document.getElementById('searchInput').value.toLowerCase();
  const statusValue = document.getElementById('statusFilter').value;

  // ⭐ Mark filter as active only if something is filtered
  filterActive = (searchValue !== "" || statusValue !== "ALL");

  const filtered = allLatest.filter(entry => {
    const matchesName = entry.name.toLowerCase().includes(searchValue);
    const matchesStatus = (statusValue === "ALL") || (entry.status === statusValue);
    return matchesName && matchesStatus;
  });

  renderMainTable(filtered);
}

function renderEmptyMainTable() {
  const tbody = document.querySelector("#employeeTable tbody");
  tbody.innerHTML = `<tr><td colspan="4" class="text-center">No employees found</td></tr>`;
}

// === Show full history for clicked employee ===
function showEmployeeHistory(userId, userName) {
  document.querySelector("#employeeTable").closest(".card").classList.add("d-none");
  document.getElementById("historyCard").classList.remove("d-none");
  document.getElementById("historyTitle").textContent = `${userName} — Full Check-in/Out History`;

  const tbody = document.querySelector("#historyTable tbody");
  tbody.innerHTML = "";

  const records = allHistory.filter(r => r.user_id === userId);
  if (records.length === 0) {
    tbody.innerHTML = `<tr><td colspan="3" class="text-center">No history found</td></tr>`;
    return;
  }

  records.forEach(r => {
    const row = document.createElement("tr");
    row.innerHTML = `
      <td>${r.record_id}</td>
      <td class="status-${r.status}">${r.status}</td>
      <td>${r.timestamp}</td>
    `;
    tbody.appendChild(row);
  });
}

// === Back button to return to main table ===
document.getElementById("backButton").addEventListener("click", () => {
  document.getElementById("historyCard").classList.add("d-none");
  document.querySelector("#employeeTable").closest(".card").classList.remove("d-none");
});

// === Stats + Chart (Current Employee Overview) ===
function updateStatsAndChart(summary) {
  if (!summary) return;

  document.getElementById("inCount").textContent = summary.inCount;
  document.getElementById("outCount").textContent = summary.outCount;
  document.getElementById("totalEmployees").textContent = summary.totalEmployees;

  const ctx = document.getElementById("checkinChart").getContext("2d");

  if (!chart) {
    chart = new Chart(ctx, {
      type: "bar",
      data: {
        labels: ["Checked IN", "Checked OUT"],
        datasets: [
          {
            label: "Current Employees",
            data: [summary.inCount, summary.outCount],
            backgroundColor: [
              "rgba(40, 167, 69, 0.8)",
              "rgba(220, 53, 69, 0.8)"
            ],
            borderRadius: 6
          }
        ]
      },
      options: {
        responsive: true,
        plugins: {
          legend: { display: false },
          title: {
            display: true,
            text: "Current Employee Status",
            color: getComputedStyle(document.body).getPropertyValue("--text-color").trim(),
            font: { size: 16, weight: "bold" }
          }
        },
        scales: {
          y: {
            beginAtZero: true,
            ticks: {
              color: getComputedStyle(document.body).getPropertyValue("--text-color").trim()
            },
            grid: {
              color: getComputedStyle(document.body).getPropertyValue("--table-border").trim()
            }
          },
          x: {
            ticks: {
              color: getComputedStyle(document.body).getPropertyValue("--text-color").trim()
            },
            grid: { display: false }
          }
        }
      }
    });
  } else {
    chart.data.datasets[0].data = [summary.inCount, summary.outCount];
    chart.options.plugins.title.color = getComputedStyle(document.body).getPropertyValue("--text-color").trim();
    chart.update();
  }
}

// === Theme Toggle ===
document.addEventListener("DOMContentLoaded", () => {
  const themeToggle = document.getElementById("themeToggle");
  const body = document.body;
  const savedTheme = localStorage.getItem("theme");

  if (savedTheme) {
    body.setAttribute("data-theme", savedTheme);
    themeToggle.textContent = savedTheme === "dark" ? "☀️ Light Mode" : "🌙 Dark Mode";
  }

  themeToggle.addEventListener("click", () => {
    const isDark = body.getAttribute("data-theme") === "dark";
    body.setAttribute("data-theme", isDark ? "light" : "dark");
    themeToggle.textContent = isDark ? "🌙 Dark Mode" : "☀️ Light Mode";
    localStorage.setItem("theme", isDark ? "light" : "dark");

    Chart.defaults.color = getComputedStyle(document.body).getPropertyValue("--text-color");
    Chart.defaults.borderColor = getComputedStyle(document.body).getPropertyValue("--table-border");
    if (chart) chart.update();
  });
});

// === Auto-refresh every 5 seconds (only if no filter active) ===
setInterval(() => {
  if (!filterActive) {
    fetchCheckins();
  }
}, 5000);

fetchCheckins();


document.getElementById("restartDevice").addEventListener("click", () => {
  if (!confirm("Are you sure you want to restart the device?")) return;

  const url = "http://192.168.1.133/restart?ts=" + Date.now();

  // ⭐ no-cors prevents Firefox popup
  fetch(url, {
    method: "GET",
    mode: "no-cors",
    cache: "no-store"
  });

  alert("Device is restarting… please wait 10 seconds.");
});
