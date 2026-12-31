"""Check the timers: PWM on the LED pin, and a function called at a fixed rate."""
import random
import sys
import time

import serial
from pyocd.core.helpers import ConnectHelper

from check_ring import exchange
from check_tick import ELF_PATH, find_address
from check_uart import BAUD, ask, check, find_port

GPIOA_MODER = 0x40020000
GPIOA_IDR = 0x40020010
GPIOA_AFRL = 0x40020020
TIM2_PSC = 0x40000028
TIM2_ARR = 0x4000002C
TIM2_CCR1 = 0x40000034
LED_PIN = 5

FADE_HZ = 100
RATE_SECONDS = 5
RATE_LIMIT = 1.0        # percent
SAMPLES = 600           # looks at the pin per brightness level
PIN_LIMIT = 8.0         # percentage points: this is a rough measurement
COMMANDS = 60           # fits in the ring buffer
ROUNDS = 10


def check_setup(target):
    psc, arr = target.read32(TIM2_PSC), target.read32(TIM2_ARR)
    mode = (target.read32(GPIOA_MODER) >> (2 * LED_PIN)) & 3
    function = (target.read32(GPIOA_AFRL) >> (4 * LED_PIN)) & 0xF
    return check("setup", (psc, arr, mode, function) == (89, 999, 2, 1),
                 f"PSC {psc}, ARR {arr}, PA5 mode {mode}, AF{function}")


def check_rate(name, target, updates, ticks, wait):
    """Count the calls while wait() runs, timed by the board's own millisecond counter."""
    count, start = target.read32(updates), target.read32(ticks)
    wait()
    count = target.read32(updates) - count
    ms = target.read32(ticks) - start
    expected = ms * FADE_HZ / 1000
    limit = expected * RATE_LIMIT / 100 + 1         # + 1: a call can fall just outside
    return check(name, abs(count - expected) <= limit,
                 f"{count} calls in {ms} ms, expected {expected:.0f}")


def keep_printing(port):
    for _ in range(ROUNDS):
        exchange(port, b"?" * COMMANDS, 0.05)


def check_levels(port, target):
    """Down to 0, then up in steps of 10. CCR1 must be level squared / 10."""
    for _ in range(10):
        ask(port, "-")
    wrong = []
    if target.read32(TIM2_CCR1) != 0:
        wrong.append(0)
    for level in range(10, 101, 10):
        answer = ask(port, "+")
        if answer != f"level {level}" or target.read32(TIM2_CCR1) != level * level // 10:
            wrong.append(level)
    return check("brightness levels", not wrong, f"wrong: {wrong}" if wrong else "11/11 correct")


def pin_high_percent(target):
    """Look at the real pin at random moments. The share of 'high' is the duty cycle."""
    high = 0
    for _ in range(SAMPLES):
        end = time.perf_counter() + random.uniform(0, 0.002)
        while time.perf_counter() < end:
            pass
        high += (target.read32(GPIOA_IDR) >> LED_PIN) & 1
    return high / SAMPLES * 100


def check_pin(port, target):
    """Level 100 now. Go down to 70, 50 and 0, and measure each."""
    results = []
    steps = {100: 0, 70: 3, 50: 2, 0: 5}
    for level, presses in steps.items():
        for _ in range(presses):
            ask(port, "-")
        expected = level * level / 100
        measured = pin_high_percent(target)
        limit = 0 if level in (0, 100) else PIN_LIMIT
        results.append(check(f"pin at level {level}", abs(measured - expected) <= limit,
                             f"high {measured:.1f}% of the time, expected {expected:.0f}%"))
    return results


def watch_brightness(target, seconds):
    values = set()
    end = time.perf_counter() + seconds
    while time.perf_counter() < end:
        values.add(target.read32(TIM2_CCR1))
    return values


def main():
    updates = find_address(ELF_PATH, "timer_updates")
    ticks = find_address(ELF_PATH, "ms_ticks")
    options = {"target_override": "cortex_m", "connect_mode": "attach"}
    session = ConnectHelper.session_with_chosen_probe(options=options)
    if session is None:
        sys.exit("No ST-LINK found")

    name = find_port()
    print(f"Using {name} at {BAUD} baud. This takes about 20 s.")
    with session, serial.Serial(name, BAUD, timeout=1) as port:
        target = session.target
        target.reset()
        time.sleep(0.5)

        results = [check_setup(target)]
        results.append(check_rate("timer rate", target, updates, ticks,
                                  lambda: time.sleep(RATE_SECONDS)))
        results.append(check_levels(port, target))
        results += check_pin(port, target)

        answer = ask(port, "b")
        values = watch_brightness(target, 4.2)
        results.append(check("breathing", answer == "breathe" and min(values) <= 10
                             and max(values) >= 990,
                             f"CCR1 from {min(values)} to {max(values)}, {len(values)} values seen"))
        results.append(check_rate("timer rate while main prints", target, updates, ticks,
                                  lambda: keep_printing(port)))

        for _ in range(10):
            ask(port, "+")
        answer = ask(port, "f")
        values = watch_brightness(target, 1.0)
        results.append(check("blinking again", answer == "fast" and values == {0, 1000},
                             f"CCR1 values {sorted(values)}"))

    print(f"\n{sum(results)}/{len(results)} passed")
    return 0 if all(results) else 1


if __name__ == "__main__":
    sys.exit(main())
