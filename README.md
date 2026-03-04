# RFID_makerspace

# IoT RFID Attendance System with NodeMCU & MySQL

An automated Check-In/Check-Out system using NodeMCU (ESP8266), MFRC522 RFID, and a PHP/MySQL backend. This project logs the exact time a user scans their card and updates their status on a web-based dashboard.


GitHub Repository Structure
Organization of files are as follows:

/src_arduino/rfid_nodemcu.ino (The Arduino code)

/src_php/post_data.php (The API)

/src_php/dashboard.php (The Dashboard)

/database/setup.sql (The SQL table structure)

README.md (The instructions below)

🚀 Features
Automated Logic: The system automatically detects if a scan is a 'Login' or 'Logout' based on the last entry in the database.

Real-time Dashboard: A web interface that auto-refreshes every 5 seconds to show live activity.

IoT Integration: Uses HTTP POST requests to bridge hardware and web servers.

🛠️ Hardware Requirements
NodeMCU ESP8266

RC522 RFID Reader

RFID Tags/Cards

Jumper Wires

💻 Software Requirements
XAMPP (Apache & MySQL)

Arduino IDE (with ESP8266 and MFRC522 libraries)

📋 Setup Instructions
1. Database Setup
Create a database named rfid_system in phpMyAdmin and run the following SQL:

SQL
CREATE TABLE `attendance` (
  `id` INT AUTO_INCREMENT PRIMARY KEY,
  `card_id` VARCHAR(50) NOT NULL,
  `log_date` DATE NOT NULL,
  `login_time` TIME DEFAULT NULL,
  `logout_time` TIME DEFAULT NULL
);
2. Backend Configuration
Place post_data.php and dashboard.php in C:/xampp/htdocs/rfid_system/.
Note: Ensure your database password in the PHP files matches your MySQL root password (e.g., root@123).

3. Firmware Upload
Open rfid_nodemcu.ino in Arduino IDE.

Update your WiFi SSID, Password, and Server IP Address.

Upload to NodeMCU.