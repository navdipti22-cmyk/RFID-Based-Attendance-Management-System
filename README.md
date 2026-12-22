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
