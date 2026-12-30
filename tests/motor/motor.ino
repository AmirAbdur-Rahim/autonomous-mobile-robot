
const int STBY = 19;  // Standby pin
const int AIN1 = 18;  // Direction input 1
const int AIN2 = 17;  // Direction input 2
const int PWMA = 16;  // PWM input

const int SPEED = 100;  // 0..255

void motorForward(int spd) {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, spd);
}

void motorReverse(int spd) {
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, spd);
}

// "Stop"
void motorStop() {
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, 0);  // PWM low
}

void setup() {
  pinMode(STBY, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);

  digitalWrite(STBY, HIGH);  // enables driver
  motorStop();
}

void loop() {
  motorForward(SPEED);
  delay(3000);

  motorStop();
  delay(3000);

  motorReverse(SPEED);
  delay(3000);

  motorStop();
  delay(3000);
}
