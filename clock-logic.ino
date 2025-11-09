#include <Wire.h>
#include "RTClib.h"
#include <Servo.h>

RTC_DS3231 rtc;

// --- CONFIGURATION ---

const int DIGIT_PINS[4][7] = {
  {2, 3, 4, 5, 6, 7, 8},        // 1st digit
  {9, 10, 11, 12, 13, 14, 15},  // 2nd digit
  {22, 23, 24, 25, 26, 27, 28}, // 3rd digit
  {29, 30, 31, 32, 33, 34, 35}  // 4th digit
};

const int COLON_PINS[2] = {38, 39};

// Segment ON/OFF mapping (1 = ON, 0 = OFF)
const int DIGIT_TO_SEGMENT_MAPPING[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

// Motion settings
const int SEGMENT_ON_POS = 90;   // Segment lit
const int SEGMENT_OFF_POS = 180; // Segment off
const int STEP_DELAY = 10;       // milliseconds per smooth step
const int STEP_SIZE = 1;         // degrees per step

Servo digitServos[4][7];
Servo colonServos[2];
int currentAngles[4][7]; // to track smooth motion

// --- FUNCTIONS ---

void smoothMove(Servo &servo, int &currentPos, int targetPos) {
  if (currentPos == targetPos) return;

  int step = (currentPos < targetPos) ? STEP_SIZE : -STEP_SIZE;
  currentPos += step;
  servo.write(currentPos);
}

// --- SETUP ---

void setup() {
  Serial.begin(115200);
  Wire.begin();

  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC!");
    while (1);
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power, setting time from compile time...");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  // Attach digit servos
  for (int d = 0; d < 4; d++) {
    for (int s = 0; s < 7; s++) {
      digitServos[d][s].attach(DIGIT_PINS[d][s]);
      digitServos[d][s].write(SEGMENT_OFF_POS);
      currentAngles[d][s] = SEGMENT_OFF_POS;
    }
  }

  // Attach colon servos (always ON)
  for (int i = 0; i < 2; i++) {
    colonServos[i].attach(COLON_PINS[i]);
    colonServos[i].write(90); // Always ON
  }

  Serial.println("Clock initialized. All segments OFF, colons ON at 90°.");
}

// --- LOOP ---

void loop() {
  static unsigned long lastUpdate = 0;
  static int lastDigits[4] = {-1, -1, -1, -1};

  DateTime now = rtc.now();
  int hour = now.hour();
  int minute = now.minute();

  int digits[4] = {
    hour / 10,
    hour % 10,
    minute / 10,
    minute % 10
  };

  // Only update when time changes
  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();
    Serial.print("Time: ");
    Serial.print(hour);
    Serial.print(":");
    Serial.println(minute);
  }

  // Smoothly move servos toward their target angles
  for (int d = 0; d < 4; d++) {
    int num = digits[d];

    for (int s = 0; s < 7; s++) {
      int targetAngle = (DIGIT_TO_SEGMENT_MAPPING[num][s] == 1)
                            ? SEGMENT_ON_POS
                            : SEGMENT_OFF_POS;
      smoothMove(digitServos[d][s], currentAngles[d][s], targetAngle);
    }
  }

  delay(STEP_DELAY);
}
