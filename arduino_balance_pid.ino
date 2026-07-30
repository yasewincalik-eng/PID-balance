
/*
  Balance Arm PID control example for Arduino Uno
  Components:
  - Servo (signal to D9, V+ to external 5V, GND common)
  - Potentiometer (wiper to A0, ends to 5V and GND)
  - Optional Laser sensor (analog out to A1)
  - 100uF capacitor between servo V+ and GND (near servo)

  Libraries: Servo.h (built-in)
*/

#include <Servo.h>

// Pins
const int servoPin = 9;    // PWM pin to servo signal
const int potPin = A0;     // Potentiometer wiper
const int laserPin = A1;   // Optional laser analog out

Servo myServo;

// PID parameters (start values, tune these)
double Kp = 6.0;
double Ki = 1.0;
double Kd = 0.5;

// PID state
double integral = 0.0;
double lastError = 0.0;
unsigned long lastTime = 0;

double referenceAngle = 0.0; // desired angle in degrees (0 = upright)

// Utility mapping: raw pot (0-1023) to angle (-90 to +90)
// Adjust mapping to match mechanical assembly
double readAngle() {
  int raw = analogRead(potPin);
  // For many potentiometers mounted across 0-5V use this mapping.
  // Adjust minRaw/maxRaw experimentally if needed.
  double angle = map(raw, 0, 1023, -90, 90);
  return angle;
}

void setup() {
  Serial.begin(115200);
  myServo.attach(servoPin);
  pinMode(potPin, INPUT);
  pinMode(laserPin, INPUT);
  lastTime = millis();
  // Center servo initially (mechanical adjust after upload)
  myServo.write(90); // 90 corresponds to 0 degrees in many setups
  delay(500);
}

void loop() {
  unsigned long now = millis();
  double dt = (now - lastTime) / 1000.0;
  if (dt <= 0.0) return;

  // Read sensors
  double measuredAngle = readAngle();         // from potentiometer
  int laserRaw = analogRead(laserPin);       // optional

  // Compute error
  double error = referenceAngle - measuredAngle;

  // PID calculations
  integral += error * dt;
  double derivative = (error - lastError) / dt;
  double output = Kp * error + Ki * integral + Kd * derivative;

  // Convert PID output to servo angle command
  // Tweak scaling if response is too big/small.
  double servoCommand = 90 + output; // center at 90
  if (servoCommand < 0) servoCommand = 0;
  if (servoCommand > 180) servoCommand = 180;

  // Actuate
  myServo.write((int)servoCommand);

  // Debug print
  if (millis() % 200 == 0) {
    Serial.print("Angle: "); Serial.print(measuredAngle);
    Serial.print(" | Error: "); Serial.print(error);
    Serial.print(" | Out: "); Serial.println(output);
  }

  // Update state
  lastError = error;
  lastTime = now;

  delay(10); // control loop interval ~10 ms (100 Hz)
}
