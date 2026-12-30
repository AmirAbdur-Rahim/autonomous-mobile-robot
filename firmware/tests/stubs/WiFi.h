#pragma once
constexpr int WL_CONNECTED = 3;
inline struct Radio {
  bool connected = true;
  void begin(const char*, const char*) {}
  int status() { return connected ? WL_CONNECTED : 0; }
  int localIP() { return 0; }
} WiFi;
