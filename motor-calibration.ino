#include <Servo.h>

#define NUM_SERVOS 30

// Store servo instances and pin mapping
Servo servos[NUM_SERVOS];
int servoPins[NUM_SERVOS] = {
  2, 3, 4, 5, 6, 7, 8, 
  9, 10, 11, 12, 13, 14, 15, 
  22, 23, 24, 25, 26, 27, 28, 
  29, 30, 31, 32, 33, 34, 35, 
  38, 39
};

void setup() {
  Serial.begin(9600);
  Serial.println("=== Servo Control Mode ===");
  Serial.println("Type: PIN DEGREE (example: 23 180)");
  Serial.println("Moves the servo on that pin to the given degree.");
  Serial.println();
}

void loop() {
  if (Serial.available()) {
    int pin = Serial.parseInt();     // Read the first integer (servo pin)
    int degree = Serial.parseInt();  // Read the second integer (angle)

    if (pin > 0 && degree >= 0 && degree <= 180) {
      int servoIndex = findServoIndex(pin);

      if (servoIndex >= 0) {
        Serial.print("Moving servo on pin ");
        Serial.print(pin);
        Serial.print(" to ");
        Serial.print(degree);
        Serial.println(" degrees...");

        // Create a temporary servo just for this action
        Servo tempServo;
        tempServo.attach(pin);
        delay(100);
        tempServo.write(degree);
        delay(800); // give servo time to move
        tempServo.detach();

        Serial.println("Done. Servo detached.");
      } else {
        Serial.println("⚠️  Pin not found in servo list.");
      }
    } else {
      Serial.println("⚠️  Invalid input. Use format: PIN DEGREE (e.g. 23 90)");
    }

    // Clear serial buffer
    while (Serial.available()) Serial.read();
  }
}

// Find servo index from pin number
int findServoIndex(int pin) {
  for (int i = 0; i < NUM_SERVOS; i++) {
    if (servoPins[i] == pin) return i;
  }
  return -1;
}