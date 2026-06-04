// MEMORA - HC-SR04 ultrasonic distance control for Memory Rings
// Wiring: VCC -> 5V, GND -> GND, TRIG -> D9, ECHO -> D10

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

const int MIN_DISTANCE = 5;   // 5cm = fastest
const int MAX_DISTANCE = 50;  // 50cm = slowest
const int CLEAR_SPEED_MIN = 30;
const int CLEAR_SPEED_MAX = 45;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  int distance = duration * 0.034 / 2;

  if (duration == 0) distance = MAX_DISTANCE;
  distance = constrain(distance, MIN_DISTANCE, MAX_DISTANCE);
  int speed = map(distance, MIN_DISTANCE, MAX_DISTANCE, 100, 0);
  bool isClear = speed >= CLEAR_SPEED_MIN && speed <= CLEAR_SPEED_MAX;

  Serial.print("{\"distance\":");
  Serial.print(distance);
  Serial.print(",\"speed\":");
  Serial.print(speed);
  Serial.print(",\"isClear\":");
  Serial.print(isClear ? "true" : "false");
  Serial.println("}");

  delay(50);
}
