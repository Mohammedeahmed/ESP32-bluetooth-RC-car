#include <Bluepad32.h>
#include <ESP32Servo.h>

// ================= MOTOR PINS =================
const int IN1 = 12;
const int IN2 = 14;
const int ENA = 13;

const int IN3 = 27;
const int IN4 = 26;
const int ENB = 25;

// ================= SERVO SETTINGS =================
const int SERVO_PIN = 33;
const int SERVO_CENTER = 85;        // 5° left from center (90 → 85)
const int SERVO_MIN = 70;
const int SERVO_MAX = 100;

// Change this ONE value to control steering speed
const float SERVO_SMOOTHING = 0.08; // smaller = slower, larger = faster

// ================= SPEED SETTINGS =================
const int MAX_MOTOR_SPEED = 200;   // 0–255

// ================= OBJECTS =================
Servo steeringServo;
GamepadPtr myGamepad;

// ================= MOTOR CONTROL =================
void setMotor(int in1, int in2, int pwmChannel, int speed) {
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    ledcWrite(pwmChannel, speed);
  }
  else if (speed < 0) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    ledcWrite(pwmChannel, -speed);
  }
  else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    ledcWrite(pwmChannel, 0);
  }
}

// ================= GAMEPAD EVENTS =================
void onConnectedGamepad(GamepadPtr gp) {
  Serial.println("🎮 Controller connected");
  myGamepad = gp;
}

void onDisconnectedGamepad(GamepadPtr gp) {
  Serial.println("Controller disconnected");
  myGamepad = nullptr;
}

void setup() {
  Serial.begin(115200);

  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Motor PWM
  ledcSetup(0, 20000, 8);
  ledcSetup(1, 20000, 8);
  ledcAttachPin(ENA, 0);
  ledcAttachPin(ENB, 1);

  // Servo setup (MG996R safe)
  ESP32PWM::allocateTimer(3);
  steeringServo.setPeriodHertz(50);
  steeringServo.attach(SERVO_PIN, 500, 2500);
  steeringServo.write(SERVO_CENTER);   // 👈 shifted center

  BP32.setup(&onConnectedGamepad, &onDisconnectedGamepad);

  Serial.println("🚗 Ready – waiting for controller");
}

void loop() {
  BP32.update();

  if (myGamepad && myGamepad->isConnected()) {

    // ================= MOTOR CONTROL =================
    int ly = myGamepad->axisY();
    int deadzone = 100;
    int speed = 0;

    if (abs(ly) > deadzone) {
      float normalized = (float)(abs(ly) - deadzone) / (512 - deadzone);
      normalized = constrain(normalized, 0.0, 1.0);

      float curved = normalized * normalized;
      speed = curved * MAX_MOTOR_SPEED;

      if (ly > 0) speed = -speed;
    }

    setMotor(IN1, IN2, 0, speed);
    setMotor(IN3, IN4, 1, speed);

    // ================= SERVO CONTROL =================
    int rx = myGamepad->axisRX();
    int steerDeadzone = 70;

    static float currentAngle = SERVO_CENTER;
    float targetAngle = SERVO_CENTER;

    if (abs(rx) > steerDeadzone) {
      // Reversed steering, centered offset applied
      targetAngle = map(rx, -512, 512, SERVO_MAX, SERVO_MIN);
    }

    // Smooth steering (adjust with SERVO_SMOOTHING)
    currentAngle += (targetAngle - currentAngle) * SERVO_SMOOTHING;
    steeringServo.write((int)currentAngle);
  }

  delay(15);
}
