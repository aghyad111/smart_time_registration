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
