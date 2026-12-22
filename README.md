# RFID-Based Attendance Management System

### Project Overview
An automated attendance management system developed using ESP32 and an RC522 RFID reader. The system identifies registered RFID cards and records attendance data in Google Sheets through Wi-Fi connectivity.

### Technologies & Components
- ESP32
- RC522 RFID Reader
- 16×2 I2C LCD Display
- Green and Red LEDs
- Wi-Fi
- Google Sheets
- Arduino IDE
- Embedded C

### Key Features
- Contactless attendance marking using RFID cards.
- Automatic attendance recording in Google Sheets.
- Real-time LCD feedback for card identification.
- Automatic Present and Late status detection based on time.
- LED indicators for attendance status.
- Duplicate attendance prevention during the current device session.
- Wireless communication using ESP32 and Wi-Fi.

### Working Principle
1. The RC522 reader scans an RFID card.
2. ESP32 reads and verifies the card UID.
3. Registered users are identified through stored card information.
4. The system checks the current time and determines attendance status.
5. Attendance details are transmitted to Google Sheets using Wi-Fi.
6. The LCD and LEDs provide feedback to the user.

### Software and Platforms
- Arduino IDE
- Google Sheets
- Google Apps Script
- GitHub

### Project Outcome
Developed an RFID-based attendance system integrating embedded hardware, wireless communication and cloud-based attendance recording.

### Project Contributors
Developed collaboratively as a team project. Individual contributions should be acknowledged.
## Project Images

### 1. System Block Diagram
![System Block Diagram](src/images/rfid-system-diagram.png.png)

### 2. Circuit Diagram
![Circuit Diagram](src/images/circuit-diagram.png.png)

### 3. Hardware Setup
![Hardware Setup](src/images/project-setup.jpg)

### 4. Attendance Confirmation
![Attendance Confirmation](src/images/attendance-present.webp.jpeg)

### 5. Attendance Log
![Attendance Log](src/images/attendance-log.webp.png)

### 6. Daily Attendance Report
![Daily Attendance Report](src/images/daily-report.webp%20%282%29.png)
