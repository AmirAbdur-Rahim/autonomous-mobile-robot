#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define PI 3.141592653589793
#define constrain(x, l, h) ((x) < (l) ? (l) : ((x) > (h) ? (h) : (x)))
enum { LOW = 0, HIGH = 1, INPUT_PULLUP, OUTPUT, RISING };
inline uint32_t nowMs = 0;
inline int motorWrites = 0;
inline int pins[32] = {};
inline int writeCounts[32] = {};
inline void (*onDigitalWrite)(int, int) = nullptr;
inline void (*isrs[32])() = {};
inline void digitalWrite(int p, int v) {
  if (onDigitalWrite) onDigitalWrite(p, v);
  ++motorWrites;
  ++writeCounts[p];
  pins[p] = v;
}
inline void analogWrite(int p, int v) {
  ++motorWrites;
  ++writeCounts[p];
  pins[p] = v;
}
inline int digitalRead(int p) {
  return pins[p];
}
inline void pinMode(int, int) {
}
inline void analogWriteRange(int) {
}
inline void noInterrupts() {
}
inline void interrupts() {
}
inline int digitalPinToInterrupt(int p) {
  return p;
}
inline void attachInterrupt(int p, void (*f)(), int) {
  isrs[p] = f;
}
inline uint32_t millis() {
  return nowMs;
}
inline void delay(uint32_t n) {
  nowMs += n;
}
inline struct SerialPort {
  void begin(int) {}
  int available() { return 0; }
  int read() { return 0; }
  template <class T>
  void print(T) {}
  template <class T>
  void println(T) {}
} Serial;
