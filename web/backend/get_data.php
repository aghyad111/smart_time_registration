<?php
header('Content-Type: application/json');

$host = "mariadb";
$user = "root";
$pass = getenv('MYSQL_ROOT_PASSWORD') ?: 'root';
$dbname = "smart_time_registration";

$conn = new mysqli($host, $user, $pass, $dbname);
if ($conn->connect_error) {
    die(json_encode(["success" => false, "message" => "DB connection failed: " . $conn->connect_error]));
}

// Fetch last 20 check-ins
$query = "
    SELECT c.id, u.name, c.status, c.timestamp 
    FROM checkins c
    JOIN users u ON c.user_id = u.user_id
    ORDER BY c.timestamp DESC
    LIMIT 20
";
$result = $conn->query($query);

$data = [];
while ($row = $result->fetch_assoc()) {
    $data[] = $row;
}

echo json_encode(["success" => true, "checkins" => $data]);

$conn->close();
?>
