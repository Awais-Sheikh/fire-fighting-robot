// Autonomous fire detection and suppression robot (rebuilt version)
// Arduino Uno + 3 flame sensors + MQ-2 smoke sensor + HC-SR04 + L298N + relay pump

const int FLAME_L = 2, FLAME_C = 3, FLAME_R = 4;   // flame module DO pins
const int TRIG = 12, ECHO = 13;
const int ENA = 5, IN1 = 7, IN2 = 8;               // left motors
const int ENB = 6, IN3 = 9, IN4 = 10;              // right motors
const int PUMP = 11, BUZZER = A1, SMOKE = A0;

const int FLAME_ON = LOW;      // most flame modules output LOW when they see fire
const int PUMP_ON = LOW;       // most relay boards are active LOW
const int SMOKE_LIMIT = 400;   // tune using the Serial Monitor
const int STOP_CM = 20;
const int SPEED = 150;

void wheel(int en, int a, int b, int v) {
  digitalWrite(a, v > 0);
  digitalWrite(b, v < 0);
  analogWrite(en, abs(v));
}

void drive(int left, int right) {
  wheel(ENA, IN1, IN2, left);
  wheel(ENB, IN3, IN4, right);
}

long distanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000);
  return t == 0 ? 400 : t / 58;   // no echo means nothing nearby
}

void pump(bool on) {
  digitalWrite(PUMP, on ? PUMP_ON : !PUMP_ON);
}

void setup() {
  Serial.begin(9600);
  int inputs[] = {FLAME_L, FLAME_C, FLAME_R, ECHO};
  for (int p : inputs) pinMode(p, INPUT);
  digitalWrite(PUMP, !PUMP_ON);   // keep pump off during start-up
  int outputs[] = {TRIG, ENA, IN1, IN2, ENB, IN3, IN4, PUMP, BUZZER};
  for (int p : outputs) pinMode(p, OUTPUT);
}

void loop() {
  bool left = digitalRead(FLAME_L) == FLAME_ON;
  bool centre = digitalRead(FLAME_C) == FLAME_ON;
  bool right = digitalRead(FLAME_R) == FLAME_ON;
  int smoke = analogRead(SMOKE);
  long cm = distanceCm();
  bool fire = left || centre || right;

  Serial.print("flame L/C/R: ");
  Serial.print(left); Serial.print(centre); Serial.print(right);
  Serial.print("  smoke: "); Serial.print(smoke);
  Serial.print("  cm: "); Serial.println(cm);

  digitalWrite(BUZZER, fire || smoke > SMOKE_LIMIT);

  if (centre && cm <= STOP_CM) {        // close to the fire: stop and spray
    drive(0, 0);
    pump(true);
    delay(2000);
    pump(false);
  } else if (centre) {
    if (cm > STOP_CM) drive(SPEED, SPEED);
  } else if (left) {
    drive(-SPEED, SPEED);
  } else if (right) {
    drive(SPEED, -SPEED);
  } else if (smoke > SMOKE_LIMIT) {     // smoke but no flame: turn and search
    drive(SPEED, -SPEED);
  } else {
    drive(0, 0);
  }
  delay(50);
}
