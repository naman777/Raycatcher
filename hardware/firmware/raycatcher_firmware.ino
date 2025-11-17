/*
 * RayCatcher - Solar Tracking System Firmware
 *
 * Description: This firmware implements automatic solar tracking using LDR sensors
 *              to detect sun position and control a servo motor to orient the panel
 *              for maximum power output.
 *
 * Hardware:
 *   - Arduino Nano/Uno/ESP32
 *   - 2-4 LDR sensors (Light Dependent Resistors)
 *   - 1 Servo motor (for panel rotation)
 *   - Optional: LCD display for status
 *
 * Author: RayCatcher Team
 * Version: 1.0
 * Date: 2024
 */

#include <Servo.h>

// ========== CONFIGURATION ==========

// Pin definitions
#define LDR_EAST_PIN    A0    // LDR sensor facing East
#define LDR_WEST_PIN    A1    // LDR sensor facing West
#define SERVO_PIN       9     // Servo control pin
#define STATUS_LED_PIN  13    // Built-in LED for status

// Tracking parameters
#define LIGHT_THRESHOLD    50    // Minimum light difference to trigger movement
#define SERVO_MIN_ANGLE    0     // Minimum servo angle (East)
#define SERVO_MAX_ANGLE    180   // Maximum servo angle (West)
#define SERVO_CENTER       90    // Center position (facing up)
#define SERVO_STEP         2     // Degrees to move per adjustment
#define UPDATE_INTERVAL    1000  // Time between sensor reads (ms)

// Servo movement constraints
#define SERVO_SPEED_DELAY  15    // Delay between servo steps (ms) for smooth motion

// ========== GLOBAL VARIABLES ==========

Servo panelServo;
int currentAngle = SERVO_CENTER;
unsigned long lastUpdateTime = 0;

// Sensor readings
int ldrEastValue = 0;
int ldrWestValue = 0;

// Tracking state
enum TrackingMode {
  MODE_AUTO,      // Automatic sun tracking
  MODE_MANUAL,    // Manual control
  MODE_SLEEP      // Night mode (no tracking)
};

TrackingMode currentMode = MODE_AUTO;

// ========== SETUP ==========

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println("=== RayCatcher Solar Tracker ===");
  Serial.println("Initializing...");

  // Configure pins
  pinMode(LDR_EAST_PIN, INPUT);
  pinMode(LDR_WEST_PIN, INPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);

  // Initialize servo
  panelServo.attach(SERVO_PIN);
  panelServo.write(currentAngle);

  Serial.print("Starting position: ");
  Serial.print(currentAngle);
  Serial.println(" degrees");

  // Startup sequence - sweep to calibrate
  calibrateSweep();

  Serial.println("System ready!");
  Serial.println("Mode: AUTO TRACKING");
  Serial.println("---");
}

// ========== MAIN LOOP ==========

void loop() {
  unsigned long currentTime = millis();

  // Update at specified interval
  if (currentTime - lastUpdateTime >= UPDATE_INTERVAL) {
    lastUpdateTime = currentTime;

    // Read sensors
    readSensors();

    // Print sensor values for debugging
    printSensorData();

    // Determine tracking mode
    updateTrackingMode();

    // Execute tracking based on mode
    switch (currentMode) {
      case MODE_AUTO:
        autoTrack();
        break;
      case MODE_MANUAL:
        // Manual control via serial commands (future enhancement)
        break;
      case MODE_SLEEP:
        sleepMode();
        break;
    }

    // Blink status LED
    blinkStatus();
  }
}

// ========== SENSOR FUNCTIONS ==========

void readSensors() {
  // Read LDR values (higher value = more light)
  ldrEastValue = analogRead(LDR_EAST_PIN);
  ldrWestValue = analogRead(LDR_WEST_PIN);

  // Optional: Apply averaging filter for stability
  // This reduces noise in sensor readings
  static int eastHistory[5] = {0};
  static int westHistory[5] = {0};
  static int historyIndex = 0;

  eastHistory[historyIndex] = ldrEastValue;
  westHistory[historyIndex] = ldrWestValue;
  historyIndex = (historyIndex + 1) % 5;

  // Calculate average
  long eastSum = 0, westSum = 0;
  for (int i = 0; i < 5; i++) {
    eastSum += eastHistory[i];
    westSum += westHistory[i];
  }

  ldrEastValue = eastSum / 5;
  ldrWestValue = westSum / 5;
}

void printSensorData() {
  Serial.print("East: ");
  Serial.print(ldrEastValue);
  Serial.print(" | West: ");
  Serial.print(ldrWestValue);
  Serial.print(" | Diff: ");
  Serial.print(ldrEastValue - ldrWestValue);
  Serial.print(" | Angle: ");
  Serial.print(currentAngle);
  Serial.print("° | Mode: ");

  switch (currentMode) {
    case MODE_AUTO:
      Serial.println("AUTO");
      break;
    case MODE_MANUAL:
      Serial.println("MANUAL");
      break;
    case MODE_SLEEP:
      Serial.println("SLEEP");
      break;
  }
}

// ========== TRACKING LOGIC ==========

void updateTrackingMode() {
  // Check if there's enough light to track
  int totalLight = ldrEastValue + ldrWestValue;

  if (totalLight < 100) {
    // Too dark - enter sleep mode
    if (currentMode != MODE_SLEEP) {
      currentMode = MODE_SLEEP;
      Serial.println(">>> Entering SLEEP mode (low light)");
    }
  } else {
    // Enough light - resume auto tracking
    if (currentMode == MODE_SLEEP) {
      currentMode = MODE_AUTO;
      Serial.println(">>> Entering AUTO mode (light detected)");
    }
  }
}

void autoTrack() {
  // Calculate difference between sensors
  int lightDifference = ldrEastValue - ldrWestValue;

  // Deadband - only move if difference is significant
  if (abs(lightDifference) < LIGHT_THRESHOLD) {
    // Light is balanced - panel is optimally positioned
    return;
  }

  // Determine which direction to move
  int targetAngle = currentAngle;

  if (lightDifference > 0) {
    // East side is brighter - rotate towards East (decrease angle)
    targetAngle -= SERVO_STEP;
  } else {
    // West side is brighter - rotate towards West (increase angle)
    targetAngle += SERVO_STEP;
  }

  // Constrain to valid range
  targetAngle = constrain(targetAngle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);

  // Move servo to new position
  if (targetAngle != currentAngle) {
    moveServoSmooth(targetAngle);
    currentAngle = targetAngle;

    Serial.print(">>> Moving to: ");
    Serial.print(currentAngle);
    Serial.println("°");
  }
}

void sleepMode() {
  // In sleep mode, slowly return to sunrise position (East)
  // This prepares for the next day

  static unsigned long lastSleepMove = 0;
  unsigned long currentTime = millis();

  // Move slowly (every 10 seconds)
  if (currentTime - lastSleepMove > 10000) {
    lastSleepMove = currentTime;

    if (currentAngle > SERVO_MIN_ANGLE + 10) {
      currentAngle -= 5;
      panelServo.write(currentAngle);
      Serial.println(">>> Sleep mode: returning to East position");
    }
  }
}

// ========== SERVO CONTROL ==========

void moveServoSmooth(int targetAngle) {
  // Move servo gradually for smooth motion
  int currentPos = panelServo.read();

  if (currentPos < targetAngle) {
    // Move clockwise
    for (int pos = currentPos; pos <= targetAngle; pos++) {
      panelServo.write(pos);
      delay(SERVO_SPEED_DELAY);
    }
  } else if (currentPos > targetAngle) {
    // Move counter-clockwise
    for (int pos = currentPos; pos >= targetAngle; pos--) {
      panelServo.write(pos);
      delay(SERVO_SPEED_DELAY);
    }
  }
}

// ========== CALIBRATION ==========

void calibrateSweep() {
  Serial.println("Calibrating: performing sweep test...");

  // Sweep from center to West
  for (int angle = SERVO_CENTER; angle <= SERVO_MAX_ANGLE; angle += 10) {
    panelServo.write(angle);
    delay(200);
  }

  // Sweep from West to East
  for (int angle = SERVO_MAX_ANGLE; angle >= SERVO_MIN_ANGLE; angle -= 10) {
    panelServo.write(angle);
    delay(200);
  }

  // Return to center
  for (int angle = SERVO_MIN_ANGLE; angle <= SERVO_CENTER; angle += 10) {
    panelServo.write(angle);
    delay(200);
  }

  Serial.println("Calibration complete!");
}

// ========== UTILITY FUNCTIONS ==========

void blinkStatus() {
  // Blink LED to show system is alive
  static bool ledState = false;
  ledState = !ledState;
  digitalWrite(STATUS_LED_PIN, ledState ? HIGH : LOW);
}

// ========== SERIAL COMMANDS (Future Enhancement) ==========

// Add serial command processing for manual control:
// - 'L' or 'l': Move left (East)
// - 'R' or 'r': Move right (West)
// - 'C' or 'c': Center position
// - 'A' or 'a': Auto mode
// - 'M' or 'm': Manual mode
// - 'S' or 's': Print status

void processSerialCommands() {
  if (Serial.available() > 0) {
    char command = Serial.read();

    switch (command) {
      case 'L':
      case 'l':
        currentAngle = constrain(currentAngle - 10, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
        panelServo.write(currentAngle);
        Serial.println(">>> Manual: Move Left");
        break;

      case 'R':
      case 'r':
        currentAngle = constrain(currentAngle + 10, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
        panelServo.write(currentAngle);
        Serial.println(">>> Manual: Move Right");
        break;

      case 'C':
      case 'c':
        currentAngle = SERVO_CENTER;
        panelServo.write(currentAngle);
        Serial.println(">>> Manual: Center Position");
        break;

      case 'A':
      case 'a':
        currentMode = MODE_AUTO;
        Serial.println(">>> Mode: AUTO");
        break;

      case 'M':
      case 'm':
        currentMode = MODE_MANUAL;
        Serial.println(">>> Mode: MANUAL");
        break;

      case 'S':
      case 's':
        printStatus();
        break;
    }
  }
}

void printStatus() {
  Serial.println("\n=== SYSTEM STATUS ===");
  Serial.print("Current Angle: ");
  Serial.print(currentAngle);
  Serial.println("°");
  Serial.print("East Sensor: ");
  Serial.println(ldrEastValue);
  Serial.print("West Sensor: ");
  Serial.println(ldrWestValue);
  Serial.print("Mode: ");

  switch (currentMode) {
    case MODE_AUTO:
      Serial.println("AUTO TRACKING");
      break;
    case MODE_MANUAL:
      Serial.println("MANUAL CONTROL");
      break;
    case MODE_SLEEP:
      Serial.println("SLEEP MODE");
      break;
  }
  Serial.println("====================\n");
}
