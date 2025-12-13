<?php
/* 
  post_data.php  
  Handles RFID scans sent from the embedded device and stores check-in/out data.
  Author: Aghyad Othman
  Date: 13-12-2025
*/


// === Fix timestamp issue: Set PHP timezone to Amsterdam ===
date_default_timezone_set('Europe/Amsterdam');

header('Content-Type: application/json');

// === Database connection ===
$host = "mariadb"; // matches service name in docker-compose.yml
$user = "root";
$pass = "7YKyE8R2AhKzswfN";
$dbname = "smart_time_registration";

$conn = new mysqli($host, $user, $pass, $dbname);
if ($conn->connect_error) {
    die(json_encode(["success" => false, "message" => "DB connection failed: " . $conn->connect_error]));
}

// === Validate data ===
$uid = $_POST['uid'] ?? $_GET['uid'] ?? '';
$state = $_POST['state'] ?? $_GET['state'] ?? '';

if ($uid === '' || $state === '') {
    echo json_encode(["success" => false, "message" => "Missing UID or state"]);
    exit;
}

// === Find tag and user ===
$stmt = $conn->prepare("SELECT tag_id, user_id FROM rfid_tags WHERE uid = ?");
$stmt->bind_param("s", $uid);
$stmt->execute();
$result = $stmt->get_result();

if ($result->num_rows === 0) {
    echo json_encode(["success" => false, "message" => "Unknown RFID tag"]);
    exit;
}

$tagData = $result->fetch_assoc();
$tag_id = $tagData['tag_id'];
$user_id = $tagData['user_id'];

// === Insert check-in/out record ===
$stmt = $conn->prepare("INSERT INTO checkins (tag_id, user_id, status, timestamp) VALUES (?, ?, ?, NOW())");
$stmt->bind_param("iis", $tag_id, $user_id, $state);

if ($stmt->execute()) {
    $resultUser = $conn->query("SELECT name FROM users WHERE user_id = $user_id");
    $userName = ($resultUser->num_rows > 0) ? $resultUser->fetch_assoc()['name'] : "Unknown";

    echo json_encode([
        "success" => true,
        "user" => $userName,
        "status" => $state,
        "time" => date("Y-m-d H:i:s"),  // NEW → time for Blynk + LCD
        "message" => "User $userName checked $state"
    ]);

} else {
    echo json_encode(["success" => false, "message" => "Database insert failed"]);
}

$conn->close();
?>
