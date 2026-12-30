"""Gamepad regression tests without a display, physical joystick or network."""

import unittest
from types import SimpleNamespace
from unittest.mock import Mock, patch

from firmware import gamepad_controller as controller


class GamepadTests(unittest.TestCase):
    def setUp(self):
        self.pg = SimpleNamespace(
            QUIT=1, JOYDEVICEREMOVED=2, JOYBUTTONDOWN=3,
            init=Mock(), quit=Mock(), joystick=Mock(), event=Mock(),
        )
        self.pg.joystick.get_count.return_value = 2
        self.pad = self.pg.joystick.Joystick.return_value
        self.pad.get_instance_id.return_value = 42
        self.pad.get_numaxes.return_value = 6
        self.pad.get_numbuttons.return_value = 8
        self.pad.get_axis.return_value = 0
        self.socket = self.start_patch("socket.socket")
        self.sock = self.socket.return_value.__enter__.return_value
        self.sock.recv.side_effect = BlockingIOError
        self.sleep = self.start_patch("time.sleep")
        self.quit_event = SimpleNamespace(type=self.pg.QUIT)

    def start_patch(self, name):
        patcher = patch("firmware.gamepad_controller." + name)
        self.addCleanup(patcher.stop)
        return patcher.start()

    def button(self, number, device=42):
        return SimpleNamespace(type=self.pg.JOYBUTTONDOWN, instance_id=device, button=number)

    def removed(self, device):
        return SimpleNamespace(type=self.pg.JOYDEVICEREMOVED, instance_id=device)

    def session(self, *events):
        self.pg.event.get.side_effect = events
        try:
            controller.run_session("board.invalid", self.pg)
        finally:
            self.pg.quit.assert_called_once()
            if self.socket.called:
                self.socket.return_value.__exit__.assert_called_once()
                self.assertEqual(self.packets[-3:], [b"STOP"] * 3)

    @property
    def packets(self):
        return [call.args[0] for call in self.sock.send.call_args_list]

    def test_only_selected_device_controls_session(self):
        self.session(
            [self.button(0, 9), self.button(7, 9), self.removed(9), self.button(5)],
            [self.quit_event],
        )
        self.assertEqual(self.packets[:-3], [
            b"L Stick X Value 0", b"L Stick Y Value 0", b"RB Button Press",
        ])
        self.sock.connect.assert_called_once_with(("board.invalid", 8888))

    def test_selected_disconnect_discards_queued_commands(self):
        with self.assertRaisesRegex(ConnectionError, "disconnected"):
            self.session([self.button(0), self.removed(42)])
        self.assertEqual(self.packets, [b"STOP"] * 3)

    def test_stop_takes_priority_over_buttons(self):
        self.session([self.button(1), self.button(6)])
        self.assertEqual(self.packets, [b"STOP"] * 3)

    def test_trigger_requires_release_and_refreshes_both_axes(self):
        self.pad.get_axis.side_effect = [1, 0.5, 1, -1, 0.5, 0]
        self.session([], [], [], [], [self.button(7)])
        neutral = [b"L Stick X Value 0", b"L Stick Y Value 0"]
        motion = [b"L Stick X Value -255", b"L Stick Y Value 128"]
        self.assertEqual(self.packets[:-3], neutral * 2 + motion + neutral)

    def test_invalid_axis_stops_session(self):
        self.pad.get_axis.return_value = float("nan")
        with self.assertRaisesRegex(ValueError, "axis"):
            self.session([])

    def test_exit_on_send_failure_even_if_stop_fails(self):
        self.sock.send.side_effect = OSError("unreachable")
        with self.assertRaisesRegex(OSError, "unreachable"):
            self.session([])
        self.assertEqual(len(self.packets), 4)

    def test_receive_error_requests_stop(self):
        self.sock.recv.side_effect = ConnectionRefusedError
        with self.assertRaises(ConnectionRefusedError):
            self.session([])

    def test_keyboard_interrupt_requests_stop(self):
        with self.assertRaises(KeyboardInterrupt):
            self.session(KeyboardInterrupt)

    def test_missing_pad_or_incompatible_mapping_never_opens_socket(self):
        for count, axes, buttons in [(0, 6, 8), (1, 5, 8), (1, 6, 7)]:
            with self.subTest(count=count, axes=axes, buttons=buttons):
                self.pg.quit.reset_mock()
                self.pg.joystick.get_count.return_value = count
                self.pad.get_numaxes.return_value = axes
                self.pad.get_numbuttons.return_value = buttons
                with self.assertRaises(ValueError):
                    self.session()
                self.socket.assert_not_called()

    def test_refresh_accounts_for_processing_time_and_bounds_ack_drain(self):
        self.sock.recv.side_effect = None
        self.start_patch("time.monotonic").side_effect = [0.0, 0.01, 0.05]
        self.session([self.button(i) for i in range(6)], [self.quit_event])
        self.assertEqual(self.sock.recv.call_count, 8)
        self.assertAlmostEqual(self.sleep.call_args.args[0], 0.04)
        self.assertEqual(self.packets[2:-3], [
            b"A Button Press", b"B Button Press", b"X Button Press", b"Y Button Press",
            b"LB Button Press", b"RB Button Press",
        ])


if __name__ == "__main__":
    unittest.main()
