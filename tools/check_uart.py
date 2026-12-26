"""Check the UART driver by talking to the board over its COM port."""
import re
import string
import sys
import time

import serial
from pyocd.core.helpers import ConnectHelper
from serial.tools import list_ports

from check_tick import ELF_PATH, find_address

BAUD = 115200
ST_VENDOR_ID = 0x0483
NUMBERS = "0 7 10 4294967295"
ECHO_TEXT = string.ascii_uppercase + string.digits
STATUS = re.compile(r"presses (\d+), period (\d+) ms, up (\d+) ms")
UP_LIMIT_MS = 200
BURST = 10


def find_port():
    """The ST-LINK's COM port, found by its USB vendor number."""
    for port in list_ports.comports():
        if port.vid == ST_VENDOR_ID:
            return port.device
    sys.exit("No ST-LINK COM port found")


def ask(port, text):
    """Send text, return the one-line answer."""
    port.reset_input_buffer()
    port.write(text.encode("ascii"))
    return port.readline().decode("ascii", "replace").strip()


def check(name, passed, detail):
    print(f"{'PASS' if passed else 'FAIL'}  {name}: {detail}")
    return bool(passed)


def check_banner(port, target):
    port.reset_input_buffer()
    target.reset()
    time.sleep(0.5)
    text = port.read(port.in_waiting).decode("ascii", "replace").strip()
    return check("start message", "Bare-metal F446RE ready" in text, repr(text))


def check_echo(port):
    port.reset_input_buffer()
    good = 0
    for letter in ECHO_TEXT.encode("ascii"):
        port.write(bytes([letter]))
        good += port.read(1) == bytes([letter])
    return check("echo, one at a time", good == len(ECHO_TEXT),
                 f"{good}/{len(ECHO_TEXT)} came back")


def check_speed(port, command, word, period):
    answer = ask(port, command)
    status = STATUS.search(ask(port, "?"))
    shown = int(status[2]) if status else None
    return check(f"command {command}", answer == word and shown == period,
                 f"{answer!r}, period {shown} ms")


def check_uptime(port, target):
    """The printed time must match the counter in the board's memory."""
    address = find_address(ELF_PATH, "ms_ticks")
    status = STATUS.search(ask(port, "?"))
    memory = target.read32(address)
    if not status:
        return check("printed time", False, "no status line")
    late = memory - int(status[3])
    return check("printed time", 0 <= late <= UP_LIMIT_MS,
                 f"printed {status[3]} ms, memory {memory} ms")


def show_burst(port):
    """Not a pass/fail check: shows what polling can't do."""
    port.reset_input_buffer()
    port.write(b"?" * BURST)
    time.sleep(1.0)
    text = port.read(port.in_waiting).decode("ascii", "replace")
    print(f"\nINFO  sent {BURST} commands at once, got {len(STATUS.findall(text))} answers")


def main():
    options = {"target_override": "cortex_m", "connect_mode": "attach"}
    session = ConnectHelper.session_with_chosen_probe(options=options)
    if session is None:
        sys.exit("No ST-LINK found")

    name = find_port()
    print(f"Using {name} at {BAUD} baud")
    with session, serial.Serial(name, BAUD, timeout=1) as port:
        target = session.target
        results = [check_banner(port, target), check_echo(port)]
        answer = ask(port, "n")
        results.append(check("number to text", answer == NUMBERS, repr(answer)))
        results.append(check_speed(port, "f", "fast", 100))
        results.append(check_speed(port, "s", "slow", 500))
        results.append(check_uptime(port, target))
        show_burst(port)

    print(f"\n{sum(results)}/{len(results)} passed")
    return 0 if all(results) else 1


if __name__ == "__main__":
    sys.exit(main())
