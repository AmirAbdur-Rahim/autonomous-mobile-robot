"""Send commands from the first Xbox-style gamepad to the reconstructed Pico W firmware."""

import argparse
import math
import socket
import time
from contextlib import suppress

PORT = 8888
REFRESH_SECONDS = 0.05
BUTTONS = ("A", "B", "X", "Y", "LB", "RB")
DRIVE_TRIGGER = 5
STICK_LIMIT = 255


def read_axis(pad, axis):
    value = pad.get_axis(axis)
    if not math.isfinite(value) or not -1.0 <= value <= 1.0:
        raise ValueError(f"Invalid axis {axis} reading. Check the gamepad mapping.")
    return value


def send_commands(pad, sock, pygame):
    selected = pad.get_instance_id()
    trigger_released = False
    while True:
        start = time.monotonic()
        presses = []
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                return
            if getattr(event, "instance_id", None) != selected:
                continue
            if event.type == pygame.JOYDEVICEREMOVED:
                raise ConnectionError("Selected gamepad disconnected.")
            if event.type == pygame.JOYBUTTONDOWN:
                if event.button in (6, 7):
                    return
                if 0 <= event.button < len(BUTTONS):
                    presses.append(BUTTONS[event.button])

        # A trigger already held on startup must be released before enabling drive.
        held = read_axis(pad, DRIVE_TRIGGER) > 0.5
        if not held:
            trigger_released = True
        axes = (0, 0)
        if held and trigger_released:
            axes = tuple(round(STICK_LIMIT * read_axis(pad, i)) for i in (0, 1))

        for axis, value in zip("XY", axes):
            sock.send(f"L Stick {axis} Value {value}".encode("ascii"))
        for name in presses:
            sock.send(f"{name} Button Press".encode("ascii"))

        # Acknowledgements indicate receipt only. Bound work per refresh.
        for _ in range(8):
            try:
                sock.recv(128)
            except BlockingIOError:
                break
        time.sleep(max(0.0, REFRESH_SECONDS - (time.monotonic() - start)))


def run_session(host, pygame):
    try:
        pygame.init()
        if not pygame.joystick.get_count():
            raise ValueError("Connect a gamepad before starting the sender.")
        pad = pygame.joystick.Joystick(0)
        if pad.get_numaxes() <= DRIVE_TRIGGER or pad.get_numbuttons() < 8:
            raise ValueError("Expected at least six axes and eight buttons.")
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
            sock.connect((host, PORT))
            try:
                sock.setblocking(False)
                send_commands(pad, sock, pygame)
            finally:
                # UDP can lose a packet. A failed attempt must not skip cleanup.
                for _ in range(3):
                    with suppress(OSError):
                        sock.send(b"STOP")
    finally:
        pygame.quit()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("host", help="Pico W address printed over USB")
    args = parser.parse_args()
    try:
        import pygame
    except ImportError:
        parser.error("Install pygame with python -m pip install -r firmware/requirements.txt")
    try:
        run_session(args.host, pygame)
    except KeyboardInterrupt:
        return
    except (ValueError, OSError, pygame.error) as error:
        parser.exit(1, f"Gamepad session ended: {error}\n")


if __name__ == "__main__":
    main()
