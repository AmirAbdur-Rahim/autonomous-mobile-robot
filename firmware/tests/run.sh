#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
src=../CompetitionRobot
# Never copy the local Wi-Fi header. Only this directory can see the stubs.
for file in "$src"/*.cpp "$src"/*.ino "$src"/*.h; do
  case "$file" in
    */secrets.h) continue ;;
    */Arduino.h|*/Servo.h|*/WiFi.h|*/WiFiUdp.h) echo "Stub inside sketch: $file" >&2; exit 1 ;;
  esac
  cp "$file" "$work/"
done

build() {
  "${CXX:-g++}" -std=c++17 -Wall -Wextra -Werror -Istubs -I"$work" "$@" \
    checks.cpp "$work"/*.cpp -o "$work/check"
  "$work/check"
}

build -DTEST_OFFLINE -DEXPECT_DRIVE=0 -DEXPECT_SERVOS=0
# Placeholder values exercise the connection branch only against the stub radio.
printf '%s\n' '#define ROBOT_SSID "stub"' '#define ROBOT_PASSWORD "stub"' > "$work/secrets.h"
build -DEXPECT_DRIVE=0 -DEXPECT_SERVOS=0
sed 's/driveEnabled = false/driveEnabled = true/' "$src/config.h" > "$work/config.h"
build -DEXPECT_DRIVE=1 -DEXPECT_SERVOS=0
sed 's/servosEnabled = false/servosEnabled = true/' "$src/config.h" > "$work/config.h"
build -DEXPECT_DRIVE=0 -DEXPECT_SERVOS=1
sed 's/Enabled = false/Enabled = true/g' "$src/config.h" > "$work/config.h"
build -DEXPECT_DRIVE=1 -DEXPECT_SERVOS=1
