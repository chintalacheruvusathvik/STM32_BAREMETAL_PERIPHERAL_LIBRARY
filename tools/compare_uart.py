"""Time the same commands sent two ways: one at a time, and all at once.

A polling receiver loses commands that arrive while it prints, so the PC has to
wait for each answer. With the ring buffer, the PC can send them all together.
"""
import statistics
import sys
import time

import serial

from check_uart import BAUD, STATUS, find_port

COMMANDS = 50       # fits in the 63 free slots
ROUNDS = 10
BITS_PER_CHAR = 10


def read_answers(port, wanted):
    """Read up to `wanted` lines. Returns (good answers, bytes received)."""
    good = size = 0
    for _ in range(wanted):
        line = port.readline()
        if not line:                # nothing for 1 s: the rest was lost
            break
        size += len(line)
        good += bool(STATUS.search(line.decode("ascii", "replace")))
    return good, size


def one_at_a_time(port):
    good = size = 0
    for _ in range(COMMANDS):
        port.write(b"?")
        answers, received = read_answers(port, 1)
        good += answers
        size += received
    return good, size


def all_at_once(port):
    port.write(b"?" * COMMANDS)
    return read_answers(port, COMMANDS)


def measure(port, name, method):
    """Run one method ROUNDS times. Returns its median time, or None if answers were lost."""
    times = []
    fewest = COMMANDS
    for _ in range(ROUNDS):
        port.reset_input_buffer()
        start = time.perf_counter()
        good, size = method(port)
        times.append((time.perf_counter() - start) * 1000)
        fewest = min(fewest, good)
        if good < COMMANDS:
            break
    if fewest < COMMANDS:
        print(f"{name:15} {fewest:3}/{COMMANDS}   answers lost, so no fair time")
        return None
    median = statistics.median(times)
    wire = size * BITS_PER_CHAR / BAUD * 1000
    print(f"{name:15} {fewest:3}/{COMMANDS} {median:9.1f} ms {median / COMMANDS:9.2f} ms"
          f" {wire / median * 100:8.0f} %")
    return median


def main():
    name = find_port()
    print(f"{COMMANDS} commands, {ROUNDS} rounds, {name} at {BAUD} baud\n")
    print(f"{'':15} {'answers':>6} {'total':>11} {'each':>12} {'wire busy':>10}")
    with serial.Serial(name, BAUD, timeout=1) as port:
        slow = measure(port, "one at a time", one_at_a_time)
        fast = measure(port, "all at once", all_at_once)

    if slow is None or fast is None:
        return 1
    print(f"\nAll at once is {slow / fast:.2f}x as fast")
    return 0


if __name__ == "__main__":
    sys.exit(main())
