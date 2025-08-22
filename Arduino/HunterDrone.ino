#include <Servo.h>

Servo panServo;
Servo tiltServo;
Servo gunServo;

const int firePin = 7;
const int laserPin = 5;
const int buzzerPin = 6;
const int gunServoPin = 10;

int currentGunAngle = 90;
int rotationStep = 10;  // Increased for faster sweeping
unsigned long lastRotateTime = 0;
unsigned long rotationInterval = 10; // Faster sweep

int panAngle = 90;
int tiltAngle = 70;
const int idealTilt = 70;

bool droneDetected = false;
int fireInput = 0;

unsigned long lastDetectionTime = 0;
const unsigned long patrolDelay = 2000;

bool patrolMode = false;
bool patrolDirection = true;
unsigned long lastPatrolMove = 0;
const unsigned long patrolInterval = 80;
const int patrolStep = 1;

bool needTiltReset = false;

void setup() {
  Serial.begin(9600);

  panServo.attach(8);
  tiltServo.attach(9);
  gunServo.attach(gunServoPin);

  pinMode(firePin, OUTPUT);
  pinMode(laserPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(firePin, LOW);
  digitalWrite(laserPin, HIGH);
  digitalWrite(buzzerPin, LOW);

  gunServo.write(currentGunAngle);
  panServo.write(panAngle);
  tiltServo.write(tiltAngle);
}

void loop() {
  unsigned long currentTime = millis();
  bool receivedValidCommand = false;

  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    int comma1 = input.indexOf(',');
    int comma2 = input.indexOf(',', comma1 + 1);

    if (comma1 > 0 && comma2 > comma1) {
      String panStr = input.substring(0, comma1);
      String tiltStr = input.substring(comma1 + 1, comma2);
      fireInput = input.substring(comma2 + 1).toInt();

      if (panStr != "-1" && tiltStr != "-1") {
        panAngle = panStr.toInt();
        tiltAngle = tiltStr.toInt();

        panServo.write(panAngle);
        tiltServo.write(tiltAngle);

        droneDetected = true;
        lastDetectionTime = currentTime;
        patrolMode = false;
        needTiltReset = true;
      }

      receivedValidCommand = true;
    }
  }

  // === Firing Logic ===
if (droneDetected && fireInput == 1) {
  digitalWrite(firePin, HIGH);
  digitalWrite(buzzerPin, HIGH);

  // Sweep fast between 60 and 120
  if (currentTime - lastRotateTime >= rotationInterval) {
    lastRotateTime = currentTime;

    if (currentGunAngle == 60) {
      currentGunAngle = 120;
    } else {
      currentGunAngle = 60;
    }

    gunServo.write(currentGunAngle);
  }
} else {
  digitalWrite(firePin, LOW);
  digitalWrite(buzzerPin, LOW);
  currentGunAngle = 90;
  gunServo.write(currentGunAngle);
}

  // === Reset detection flag ===
  if (droneDetected && currentTime - lastDetectionTime > 300) {
    droneDetected = false;
  }

  // === Trigger patrol ===
  if (!droneDetected && (currentTime - lastDetectionTime > patrolDelay)) {
    if (needTiltReset && tiltAngle != idealTilt) {
      tiltAngle = idealTilt;
      tiltServo.write(tiltAngle);
      needTiltReset = false;
    } else {
      patrolMode = true;
    }
  }

  // === Patrol Movement ===
  if (patrolMode) {
    if (currentTime - lastPatrolMove >= patrolInterval) {
      lastPatrolMove = currentTime;

      if (patrolDirection) {
        panAngle += patrolStep;
        if (panAngle >= 130) patrolDirection = false;
      } else {
        panAngle -= patrolStep;
        if (panAngle <= 50) patrolDirection = true;
      }

      panServo.write(panAngle);
    }
  }
}
