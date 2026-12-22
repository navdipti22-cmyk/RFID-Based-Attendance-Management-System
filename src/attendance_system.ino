/*
  Project: RFID-Based Attendance Management System
  Microcontroller: ESP32
  RFID Reader: RC522
  Display: 16x2 I2C LCD
  Connectivity: Wi-Fi
  Cloud Storage: Google Sheets
  IDE: Arduino IDE

  Features:
  - RFID card identification
  - Automatic attendance recording
  - Present/Late status detection
  - LCD feedback
  - LED status indicators
  - Session-based duplicate prevention

  Configuration:
  1. Enter your Wi-Fi credentials.
  2. Enter your Google Apps Script URL.
  3. Configure the late attendance threshold.
  4. Add student details and RFID identifiers.
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <time.h>

// ================= PIN CONFIGURATION =================

#define SS_PIN     5
#define RST_PIN    4
#define GREEN_LED  25
#define RED_LED    26

// ================= HARDWARE OBJECTS =================

MFRC522 rfid(SS_PIN, RST_PIN);

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ================= WIFI CONFIGURATION =================

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// ================= GOOGLE SHEETS CONFIGURATION =================

String GOOGLE_SCRIPT_URL = "YOUR_GOOGLE_APPS_SCRIPT_URL";

// ================= ATTENDANCE TIMING =================

const int LATE_HOUR = 13;
const int LATE_MINUTE = 22;

// ================= STUDENT DATABASE =================

struct Student {
  const char* uidFragment;
  const char* name;
  const char* enrollment;
  bool marked;
};

// Sample student data for demonstration.
// Replace with actual details on your private device.

Student students[] = {
  { "A1 B2 C3 D4", "Student One",   "0000001", false },
  { "E5 F6 A7 B8", "Student Two",   "0000002", false },
  { "12 34 56 78", "Student Three", "0000003", false },
  { "AB CD EF 12", "Student Four",  "0000004", false }
};

const int NUM_STUDENTS =
    sizeof(students) / sizeof(students[0]);

// ================= CUSTOM LCD CHARACTERS =================

byte smiley[8] = {
  B00000, B01010, B01010, B00000,
  B10001, B01110, B00000, B00000
};

byte sad[8] = {
  B00000, B01010, B01010, B00000,
  B01110, B10001, B00000, B00000
};

byte tick[8] = {
  B00000, B00001, B00010, B10100,
  B01000, B00000, B00000, B00000
};

byte cross[8] = {
  B00000, B10001, B01010, B00100,
  B01010, B10001, B00000, B00000
};

// ================= WIFI CONNECTION =================

void connectWiFi()
{
  lcd.clear();
  lcd.print("Connecting...");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  delay(500);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(300);
  }

  WiFi.setSleep(false);

  // Indian Standard Time (UTC +5:30)
  configTime(19800, 0, "pool.ntp.org");

  lcd.clear();
  lcd.print("WiFi Connected");

  delay(700);
}

// ================= RFID UID READING =================

String getUID()
{
  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++)
  {
    uid += String(rfid.uid.uidByte[i], HEX);
    uid += " ";
  }

  uid.toUpperCase();
  uid.trim();

  return uid;
}

// ================= GOOGLE SHEETS UPLOAD =================

void sendToGoogleSheet(
  String name,
  String enrollment,
  String semester,
  String division,
  String checkin,
  String status)
{
  if (WiFi.status() != WL_CONNECTED)
    return;

  HTTPClient http;

  String url = GOOGLE_SCRIPT_URL +
               "?name=" + name +
               "&enrollment=" + enrollment +
               "&semester=" + semester +
               "&division=" + division +
               "&time=" + checkin +
               "&status=" + status;

  url.replace(" ", "%20");

  http.setConnectTimeout(3000);
  http.setTimeout(3000);

  http.begin(url);
  http.GET();
  http.end();
}

// ================= PRESENT STATUS =================

void showPresent(String name, String timeNow)
{
  lcd.clear();

  lcd.print(name.substring(0, min(16, (int)name.length())));

  lcd.setCursor(0, 1);
  lcd.print("Punctual ");
  lcd.write(byte(0));

  digitalWrite(GREEN_LED, HIGH);
  delay(1100);
  digitalWrite(GREEN_LED, LOW);

  lcd.clear();
  lcd.print("Have A Nice Day!");

  lcd.setCursor(0, 1);
  lcd.print(timeNow);

  delay(700);
}

// ================= LATE STATUS =================

void showLate(String name, String timeNow)
{
  lcd.clear();

  lcd.print(name.substring(0, min(16, (int)name.length())));

  lcd.setCursor(0, 1);
  lcd.print("Late ");
  lcd.write(byte(1));

  digitalWrite(RED_LED, HIGH);
  delay(1100);
  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.print("Agli Baar");

  lcd.setCursor(0, 1);
  lcd.print("Jaldi Aana  " + timeNow);

  delay(900);
}

// ================= SETUP =================

void setup()
{
  Serial.begin(115200);

  SPI.begin();
  rfid.PCD_Init();

  // Increase RFID antenna gain
  rfid.PCD_SetAntennaGain(MFRC522::RxGain_max);
  rfid.PCD_AntennaOn();

  // I2C communication
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.createChar(0, smiley);
  lcd.createChar(1, sad);
  lcd.createChar(2, tick);
  lcd.createChar(3, cross);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  connectWiFi();

  lcd.clear();
  lcd.print("RFID Attendance");

  lcd.setCursor(0, 1);
  lcd.print("Ready Scan");

  delay(1000);
}

// ================= MAIN LOOP =================

void loop()
{
  // Check for a new RFID card

  if (!rfid.PICC_IsNewCardPresent())
  {
    delay(20);

    if (!rfid.PICC_IsNewCardPresent())
      return;
  }

  if (!rfid.PICC_ReadCardSerial())
    return;

  // Read RFID UID

  String uid = getUID();

  Serial.print("UID: ");
  Serial.println(uid);

  // Get current time

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo))
  {
    rfid.PICC_HaltA();
    return;
  }

  String currentTime =
    String(timeinfo.tm_hour) + ":" +
    (timeinfo.tm_min < 10 ? "0" : "") +
    String(timeinfo.tm_min);

  // Determine attendance status

  bool isLate =
    (timeinfo.tm_hour > LATE_HOUR) ||
    (timeinfo.tm_hour == LATE_HOUR &&
     timeinfo.tm_min >= LATE_MINUTE);

  // ================= STUDENT IDENTIFICATION =================

  int matchIndex = -1;

  for (int i = 0; i < NUM_STUDENTS; i++)
  {
    if (uid.indexOf(students[i].uidFragment) >= 0)
    {
      matchIndex = i;
      break;
    }
  }

  // ================= UNKNOWN CARD =================

  if (matchIndex == -1)
  {
    lcd.clear();
    lcd.print("Access Denied");
    lcd.write(byte(3));

    lcd.setCursor(0, 1);
    lcd.print("Unknown Card");

    digitalWrite(RED_LED, HIGH);
    delay(1000);
    digitalWrite(RED_LED, LOW);

    rfid.PICC_HaltA();
    return;
  }

  // ================= DUPLICATE PREVENTION =================

  if (students[matchIndex].marked)
  {
    lcd.clear();
    lcd.print("Already Marked");

    lcd.setCursor(0, 1);
    lcd.print("Try Tomorrow");

    delay(1000);

    rfid.PICC_HaltA();
    return;
  }

  // ================= MARK ATTENDANCE =================

  students[matchIndex].marked = true;

  String name = students[matchIndex].name;
  String enrollment = students[matchIndex].enrollment;

  String statusText;

  if (isLate)
  {
    statusText = "Late";
    showLate(name, currentTime);
  }
  else
  {
    statusText = "Present";
    showPresent(name, currentTime);
  }

  // ================= SEND TO GOOGLE SHEETS =================

  sendToGoogleSheet(
    name,
    enrollment,
    "6",
    "B",
    currentTime,
    statusText
  );

  // ================= READY FOR NEXT SCAN =================

  lcd.clear();
  lcd.print("Ready Scan");

  lcd.setCursor(0, 1);
  lcd.print("Next Student");

  rfid.PICC_HaltA();
}
