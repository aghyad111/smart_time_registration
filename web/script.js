async function fetchCheckins() {
  try {
    const response = await fetch('backend/get_data.php');
    const data = await response.json();

    const tableBody = document.querySelector('#checkinTable tbody');
    tableBody.innerHTML = ''; // clear old rows

    if (data.success && data.checkins.length > 0) {
      data.checkins.forEach(entry => {
        const row = document.createElement('tr');
        row.innerHTML = `
          <td>${entry.id}</td>
          <td>${entry.name}</td>
          <td class="status-${entry.status}">${entry.status}</td>
          <td>${entry.timestamp}</td>
        `;
        tableBody.appendChild(row);
      });
    } else {
      tableBody.innerHTML = '<tr><td colspan="4">No data available</td></tr>';
    }

  } catch (error) {
    console.error('Error fetching data:', error);
  }
}

// Fetch data every 5 seconds
setInterval(fetchCheckins, 5000);
fetchCheckins();



let chart;
async function fetchCheckins() {
  try {
    const response = await fetch('backend/get_data.php');
    const data = await response.json();

    const tableBody = document.querySelector('#checkinTable tbody');
    tableBody.innerHTML = '';

    if (data.success && data.checkins.length > 0) {
      let inCount = 0, outCount = 0;
      const timeLabels = {};
      
      data.checkins.forEach(entry => {
        // Count totals
        if (entry.status === "IN") inCount++;
        else if (entry.status === "OUT") outCount++;

        // Group by hour (for chart)
        const hour = new Date(entry.timestamp).getHours();
        if (!timeLabels[hour]) timeLabels[hour] = { IN: 0, OUT: 0 };
        timeLabels[hour][entry.status]++;

        // Add to table
        const row = document.createElement('tr');
        row.innerHTML = `
          <td>${entry.id}</td>
          <td>${entry.name}</td>
          <td class="status-${entry.status}">${entry.status}</td>
          <td>${entry.timestamp}</td>
        `;
        tableBody.appendChild(row);
      });

      // Update counters
      document.getElementById("inCount").textContent = inCount;
      document.getElementById("outCount").textContent = outCount;
      document.getElementById("totalEmployees").textContent = inCount + outCount;

      // Build Chart Data
      const labels = Object.keys(timeLabels).map(h => `${h}:00`);
      const inData = Object.values(timeLabels).map(d => d.IN);
      const outData = Object.values(timeLabels).map(d => d.OUT);

      if (!chart) {
        const ctx = document.getElementById("checkinChart").getContext("2d");
        chart = new Chart(ctx, {
          type: "bar",
          data: {
            labels: labels,
            datasets: [
              { label: "Checked IN", data: inData, backgroundColor: "rgba(0,200,83,0.6)" },
              { label: "Checked OUT", data: outData, backgroundColor: "rgba(229,57,53,0.6)" }
            ]
          },
          options: {
            responsive: true,
            plugins: { legend: { position: "bottom" } },
            scales: { y: { beginAtZero: true } }
          }
        });
      } else {
        chart.data.labels = labels;
        chart.data.datasets[0].data = inData;
        chart.data.datasets[1].data = outData;
        chart.update();
      }

    } else {
      tableBody.innerHTML = '<tr><td colspan="4">No data available</td></tr>';
    }

  } catch (error) {
    console.error('Error fetching data:', error);
  }
}

// Fetch data every 5 seconds
setInterval(fetchCheckins, 5000);
fetchCheckins();

