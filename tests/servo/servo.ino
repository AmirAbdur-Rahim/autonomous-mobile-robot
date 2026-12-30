// MREN 303 bench sketch. Disconnect the linkage before applying power.
#include <Servo.h>

Servo testServo;

void setup() {
  testServo.attach(2, 600, 2500);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  testServo.write(0);
}

void loop() {
  const int angles[] = {90, 180, 90, 0};
  for (int angle : angles) {
    testServo.write(angle);
    delay(700);
  }
}
