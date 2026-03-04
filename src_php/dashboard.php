<!DOCTYPE html>
<html>
<head>
    <title>RFID Attendance</title>
    <meta http-equiv="refresh" content="5">
    <style>
        body { font-family: Arial; background: #f4f4f4; text-align: center; }
        table { width: 60%; margin: 20px auto; border-collapse: collapse; background: white; }
        th, td { padding: 10px; border: 1px solid #ddd; }
        th { background: #333; color: white; }
        .status-in { color: green; font-weight: bold; }
        .status-out { color: red; font-weight: bold; }
    </style>
</head>
<body>
    <h2>RFID Attendance Logs</h2>
    <table>
        <tr><th>Card ID</th><th>Date</th><th>Login</th><th>Logout</th><th>Status</th></tr>
        <?php
        $conn = new mysqli("localhost", "root", "root@123", "rfid_system");
        $result = $conn->query("SELECT * FROM attendance ORDER BY id DESC");
        while($row = $result->fetch_assoc()) {
            $status = ($row['logout_time'] == NULL) ? "<span class='status-in'>IN</span>" : "<span class='status-out'>OUT</span>";
            echo "<tr>
                    <td>{$row['card_id']}</td>
                    <td>{$row['log_date']}</td>
                    <td>{$row['login_time']}</td>
                    <td>" . ($row['logout_time'] ?? "--:--") . "</td>
                    <td>$status</td>
                  </tr>";
        }
        ?>
    </table>
</body>
</html>