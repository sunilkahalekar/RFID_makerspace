<?php
date_default_timezone_set('Asia/Kolkata'); 

$servername = "localhost";
$username = "root";
$password = "root@123"; // Your specific password
$dbname = "rfid_system";

$conn = new mysqli($servername, $username, $password, $dbname);
if ($conn->connect_error) { die("Database Connection failed"); }

if(isset($_POST['card_id'])) {
    $card_id = $_POST['card_id'];
    $date = date("Y-m-d");
    $time = date("H:i:s");

    // Check if user already scanned today but hasn't logged out
    $check = $conn->query("SELECT * FROM attendance WHERE card_id='$card_id' AND log_date='$date' AND logout_time IS NULL");

    if ($check->num_rows > 0) {
        $sql = "UPDATE attendance SET logout_time='$time' WHERE card_id='$card_id' AND log_date='$date' AND logout_time IS NULL";
        echo "Logout Success";
    } else {
        $sql = "INSERT INTO attendance (card_id, log_date, login_time) VALUES ('$card_id', '$date', '$time')";
        echo "Login Success";
    }
    $conn->query($sql);
}
$conn->close();
?>