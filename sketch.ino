const int sensorPins[8] = {13, 14, 27, 26, 25, 33, 32, 23};
int weights[8] = {-7, -5, -3, -1, 1, 3, 5, 7};
const int predictivePins[4] = {16, 17, 21, 22};
int predictiveWeights[4] = {-3, -1, 1, 3};

float predictiveError = 0;
// Motor PWM pins
const int leftMotor = 18;
const int rightMotor = 19;

// PID parameters
float Kp = 15.0;
float Ki = 0.1;
float Kd = 0.5;

float error = 0;
float previousError = 0;
float integral = 0;
float derivative = 0;
float correction = 0;

bool previousValid = false;
const float dt = 0.1;

int baseSpeed = 150;
int leftSpeed = 0;
int rightSpeed = 0;
const int trigPin = 4;
const int echoPin = 5;
const int leftEncoder = 34;
const int rightEncoder = 35;

volatile unsigned long leftPulses = 0;
volatile unsigned long rightPulses = 0;

void IRAM_ATTR countLeft() {
  leftPulses++;
}

void IRAM_ATTR countRight() {
  rightPulses++;
}
const int pulsesPerRevolution = 20;

unsigned long previousLeftPulses = 0;
unsigned long previousRightPulses = 0;
unsigned long previousTime = 0;

float leftRPM = 0;
float rightRPM = 0;
bool manualMode = false;
char manualCommand = 'S';
void setup() {
  for (int i = 0; i < 4; i++) {
  pinMode(predictivePins[i], INPUT_PULLUP);
}
  pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
  Serial.begin(115200);
pinMode(leftEncoder, INPUT);
pinMode(rightEncoder, INPUT);

attachInterrupt(digitalPinToInterrupt(leftEncoder),
                countLeft, RISING);

attachInterrupt(digitalPinToInterrupt(rightEncoder),
                countRight, RISING);
  // Initialize IR sensor inputs
  for (int i = 0; i < 8; i++) {
    pinMode(sensorPins[i], INPUT_PULLUP);
  }

  // Initialize motor outputs
  pinMode(leftMotor, OUTPUT);
  pinMode(rightMotor, OUTPUT);

  analogWrite(leftMotor, 0);
  analogWrite(rightMotor, 0);

  Serial.println("PID Line Following Robot");
  Serial.println("System Ready");
}
float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}
void loop() {unsigned long currentTime = millis();

if (currentTime - previousTime >= 1000) {

  unsigned long currentLeft = leftPulses;
  unsigned long currentRight = rightPulses;

  float elapsedTime =
      (currentTime - previousTime) / 1000.0;

  leftRPM = ((currentLeft - previousLeftPulses)
             * 60.0) / (pulsesPerRevolution * elapsedTime);

  rightRPM = ((currentRight - previousRightPulses)
              * 60.0) / (pulsesPerRevolution * elapsedTime);

  previousLeftPulses = currentLeft;
  previousRightPulses = currentRight;
  previousTime = currentTime;
}
// Manual control commands
while (Serial.available() > 0) {
  char command = Serial.read();

  if (command == 'M') {
    manualMode = true;
    manualCommand = 'S';
  }
  else if (command == 'A') {
    manualMode = false;
    integral = 0;
    previousValid = false;
  }
  else if (manualMode &&
          (command == 'F' || command == 'L' ||
           command == 'R' || command == 'S')) {
    manualCommand = command;
  }
}
  float distance = getDistance();

if (distance < 0 || distance <= 20) {

  analogWrite(leftMotor, 0);
  analogWrite(rightMotor, 0);

  integral = 0;
  previousValid = false;

  Serial.println("Obstacle or Sensor Timeout - Robot Stopped");

  delay(100);
  return;
}
// Manual motor control
if (manualMode) {

  leftSpeed = 0;
  rightSpeed = 0;

  if (manualCommand == 'F') {
    leftSpeed = 180;
    rightSpeed = 180;
  }
  else if (manualCommand == 'L') {
    leftSpeed = 60;
    rightSpeed = 180;
  }
  else if (manualCommand == 'R') {
    leftSpeed = 180;
    rightSpeed = 60;
  }

  analogWrite(leftMotor, leftSpeed);
  analogWrite(rightMotor, rightSpeed);

  Serial.print("Manual Mode | Command: ");
  Serial.println(manualCommand);

  delay(100);
  return;
}
  int weightedSum = 0;
  int activeSensors = 0;

  Serial.print("Sensors: ");

  // Read sensor values
  for (int i = 0; i < 8; i++) {
    int value = !digitalRead(sensorPins[i]);

    Serial.print(value);
    Serial.print(" ");

    weightedSum += value * weights[i];
    activeSensors += value;
  }

  if (activeSensors > 0) {

    // Calculate position error
    error = (float)weightedSum / activeSensors;
    // Adaptive speed control
if (abs(error) <= 1.0) {
  baseSpeed = 200;
}
else if (abs(error) <= 3.0) {
  baseSpeed = 150;
}
else {
  baseSpeed = 100;
}
// Predictive curve detection
int predictiveSum = 0;
int predictiveActive = 0;

for (int i = 0; i < 4; i++) {
  int value = !digitalRead(predictivePins[i]);

  predictiveSum += value * predictiveWeights[i];
  predictiveActive += value;
}

predictiveError = 0;

if (predictiveActive > 0) {
  predictiveError =
    (float)predictiveSum / predictiveActive;

  if (abs(predictiveError) >= 2.0) {
    baseSpeed = min(baseSpeed, 100);
  }
}
    // PID calculation
    integral += error * dt;
    integral = constrain(integral, -100.0f, 100.0f);

    derivative = previousValid ?
                 (error - previousError) / dt : 0;

    correction = Kp * error
               + Ki * integral
               + Kd * derivative;

    // Calculate motor speed commands
    leftSpeed = constrain(
      (int)(baseSpeed + correction), 0, 255);

    rightSpeed = constrain(
      (int)(baseSpeed - correction), 0, 255);

    // Generate PWM outputs
    // Wheel speed feedback correction
float targetLeftRPM = leftSpeed * 400.0 / 255.0;
float targetRightRPM = rightSpeed * 400.0 / 255.0;

float speedKp = 0.2;

if (previousTime > 0) {
  if (leftSpeed > 0) {
    leftSpeed = constrain(
      (int)(leftSpeed + speedKp *
      (targetLeftRPM - leftRPM)), 0, 255);
  }

  if (rightSpeed > 0) {
    rightSpeed = constrain(
      (int)(rightSpeed + speedKp *
      (targetRightRPM - rightRPM)), 0, 255);
  }
}
    analogWrite(leftMotor, leftSpeed);
    analogWrite(rightMotor, rightSpeed);

    previousError = error;
    previousValid = true;
Serial.print("| Predictive Error: ");
Serial.print(predictiveError);

Serial.print(" | Base Speed: ");
Serial.print(baseSpeed);
    Serial.print("| Error: ");
    Serial.print(error);

    Serial.print(" | PID: ");
    Serial.print(correction);

    Serial.print(" | Left: ");
    Serial.print(leftSpeed);

    Serial.print(" | Right: ");
Serial.print(rightSpeed);

Serial.print(" | Left Encoder: ");
Serial.print(leftPulses);

Serial.print(" | Right Encoder: ");
Serial.print(rightPulses);

Serial.print(" | Left RPM: ");
Serial.print(leftRPM);

Serial.print(" | Right RPM: ");
Serial.println(rightRPM);
  } else {

    // Stop when the line is lost
    leftSpeed = 0;
    rightSpeed = 0;

    analogWrite(leftMotor, 0);
    analogWrite(rightMotor, 0);

    integral = 0;
    previousValid = false;

    Serial.println("| Line Lost - Motors Stop");
  }

  delay(100);
}