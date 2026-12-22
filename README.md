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

## Hardware Connections

### 1. ESP32 and RFID RC522 Module

| RC522 Pin | ESP32 Pin |
|-----------|-----------|
| SDA (SS)  | GPIO 5    |
| SCK       | GPIO 18   |
| MOSI      | GPIO 23   |
| MISO      | GPIO 19   |
| RST       | GPIO 4    |
| 3.3V      | 3.3V      |
| GND       | GND       |
| IRQ       | Not Connected |

### 2. ESP32 and 16x2 I2C LCD

| LCD Pin | ESP32 Pin |
|---------|-----------|
| VCC     | VIN (5V)  |
| GND     | GND       |
| SDA     | GPIO 21   |
| SCL     | GPIO 22   |

### 3. LED Connections

| Component | ESP32 Pin |
|-----------|-----------|
| Green LED | GPIO 25   |
| Red LED   | GPIO 26   |
| LED Cathodes | GND   |

Each LED is connected through a current-limiting resistor.

### 4. Power Supply

- The ESP32 is powered through a laptop's USB port.
- The RFID RC522 module operates at 3.3V.
- The LCD is powered through the ESP32 VIN pin.
- All components share a common ground.

**Note:** The RC522 must be powered at 3.3V. Check the LCD's I2C voltage compatibility before connecting it to the ESP32.


## Installation and Setup

### Software Requirements
- Arduino IDE
- ESP32 Board Package
- MFRC522 Library
- LiquidCrystal_I2C Library
- Google Sheets

### Setup Instructions

1. Clone or download this GitHub repository.
2. Open the `attendance_system.ino` file in Arduino IDE.
3. Install the required ESP32 board package and libraries.
4. Connect the hardware according to the circuit diagram.
5. Enter your Wi-Fi SSID and password in the source code.
6. Configure the Google Sheets integration.
7. Select the appropriate ESP32 board and COM port.
8. Upload the code to the ESP32.
9. Scan an authorized RFID card to record attendance.
10. Verify the attendance record in Google Sheets.





## Future Scope

- Integrate a fingerprint scanner to verify student identity before marking attendance.
- Explore facial recognition as a contactless alternative to RFID cards.
- Add a web dashboard to view attendance history and generate reports.
- Enable offline attendance recording with automatic synchronization when Wi-Fi is restored.
