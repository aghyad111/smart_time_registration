<?php
/*
  register.php
  Handles the employee registration form submission: creates a user
  and links an RFID tag for use with the Smart Time Registration system.
*/

header('Content-Type: application/json');

// PHP 8.1+ defaults to throwing exceptions on mysqli errors; we rely on
// execute() returning false below to report duplicate keys as JSON.
mysqli_report(MYSQLI_REPORT_OFF);

$host   = getenv('DB_HOST') ?: 'mariadb';
$user   = getenv('DB_USER') ?: 'root';
$pass   = getenv('DB_PASSWORD') ?: '';
$dbname = getenv('DB_NAME') ?: 'ns_registration';

$conn = new mysqli($host, $user, $pass, $dbname);
if ($conn->connect_error) {
    http_response_code(500);
    echo json_encode(["success" => false, "message" => "Databaseverbinding mislukt"]);
    exit;
}

$name       = trim($_POST['name'] ?? '');
$email      = trim($_POST['email'] ?? '');
$department = trim($_POST['department'] ?? '');
$uid        = trim($_POST['uid'] ?? '');

if ($name === '' || $email === '' || $uid === '') {
    http_response_code(400);
    echo json_encode(["success" => false, "message" => "Naam, e-mail en RFID UID zijn verplicht"]);
    exit;
}

if (!filter_var($email, FILTER_VALIDATE_EMAIL)) {
    http_response_code(400);
    echo json_encode(["success" => false, "message" => "Ongeldig e-mailadres"]);
    exit;
}

$stmt = $conn->prepare("INSERT INTO users (name, email, department) VALUES (?, ?, ?)");
$stmt->bind_param("sss", $name, $email, $department);

if (!$stmt->execute()) {
    http_response_code(409);
    echo json_encode(["success" => false, "message" => "Dit e-mailadres is al geregistreerd"]);
    exit;
}

$user_id = $stmt->insert_id;

$tagStmt = $conn->prepare("INSERT INTO rfid_tags (uid, user_id) VALUES (?, ?)");
$tagStmt->bind_param("si", $uid, $user_id);

if (!$tagStmt->execute()) {
    $rollback = $conn->prepare("DELETE FROM users WHERE user_id = ?");
    $rollback->bind_param("i", $user_id);
    $rollback->execute();

    http_response_code(409);
    echo json_encode(["success" => false, "message" => "Deze RFID UID is al in gebruik"]);
    exit;
}

echo json_encode([
    "success" => true,
    "message" => "Registratie voltooid voor $name",
    "user_id" => $user_id,
]);

$conn->close();
