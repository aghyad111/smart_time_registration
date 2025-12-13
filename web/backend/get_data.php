<?php
/*
  get_data.php
  Returns latest statuses and full history in JSON format for the dashboard.
  Author: Aghyad Othman
  Date: 2025-12-01
*/

header('Content-Type: application/json');

$host = "mariadb";
$user = "root";
$pass = "7YKyE8R2AhKzswfN";
$dbname = "smart_time_registration";

$conn = new mysqli($host, $user, $pass, $dbname);
if ($conn->connect_error) {
    die(json_encode(["success" => false, "message" => "DB connection failed: " . $conn->connect_error]));
}

// === Latest record per employee (now includes UID) ===
$query_latest = "
    SELECT 
        u.user_id,
        u.name,
        t.uid,
        u.is_admin,
        c.status,
        c.timestamp
    FROM checkins c
    JOIN users u ON c.user_id = u.user_id
    JOIN rfid_tags t ON t.user_id = u.user_id
    WHERE c.id IN (
        SELECT MAX(id) FROM checkins GROUP BY user_id
    )
    ORDER BY u.name ASC
";

$result_latest = $conn->query($query_latest);
$latest = [];
if ($result_latest) {
    while ($row = $result_latest->fetch_assoc()) {
        $latest[] = $row;
    }
}

// === Full history (now includes UID) ===
$query_history = "
    SELECT 
        c.id AS record_id,
        u.user_id,
        u.name,
        t.uid,
        u.is_admin,
        c.status,
        c.timestamp
    FROM checkins c
    JOIN users u ON c.user_id = u.user_id
    JOIN rfid_tags t ON t.user_id = u.user_id
    ORDER BY c.timestamp DESC
";

$result_history = $conn->query($query_history);
$history = [];
if ($result_history) {
    while ($row = $result_history->fetch_assoc()) {
        $history[] = $row;
    }
}

echo json_encode([
    "success" => true,
    "latest" => $latest,
    "history" => $history
]);

$conn->close();
?>
