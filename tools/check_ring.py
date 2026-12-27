"""Send the board more than it can answer at once, and count what gets through."""
import sys
import time

import serial
from pyocd.core.helpers import ConnectHelper

from check_tick import ELF_PATH, find_address
from check_uart import BAUD, ECHO_TEXT, NUMBERS, STATUS, ask, check, find_port

BURST = 10          # commands at once: polling answered 2
FULL = 60           # just under the 63 that fit
ROUNDS = 10         # 10 x 36 characters: the buffer wraps around 5 times
FLOOD = 200         # far more than fits


def exchange(port, data, quiet=0.3):
    """Send everything at once, then read until the board goes quiet."""
    port.reset_input_buffer()
    port.write(data)
    received = b""
    last = time.perf_counter()
    while time.perf_counter() - last < quiet:
        chunk = port.read(port.in_waiting)
        if chunk:
            received += chunk
            last = time.perf_counter()
        else:
            time.sleep(0.005)
    return received


def count_answers(port, commands):
    text = exchange(port, b"?" * commands).decode("ascii", "replace")
    return len(STATUS.findall(text))


def main():
    dropped = find_address(ELF_PATH, "rx_dropped")
    overruns = find_address(ELF_PATH, "rx_overruns")
    options = {"target_override": "cortex_m", "connect_mode": "attach"}
    session = ConnectHelper.session_with_chosen_probe(options=options)
    if session is None:
        sys.exit("No ST-LINK found")

    name = find_port()
    print(f"Using {name} at {BAUD} baud")
    with session, serial.Serial(name, BAUD, timeout=1) as port:
        target = session.target
        target.reset()
        time.sleep(0.5)

        answers = count_answers(port, BURST)
        results = [check(f"{BURST} commands at once", answers == BURST,
                         f"{answers} answers")]

        data = (ECHO_TEXT * 2)[:FULL].encode("ascii")
        back = exchange(port, data)
        results.append(check(f"{FULL} characters at once", back == data,
                             f"{len(back)} came back, in order: {back == data}"))

        data = ECHO_TEXT.encode("ascii")
        good = sum(exchange(port, data, 0.1) == data for _ in range(ROUNDS))
        results.append(check("wrap-around", good == ROUNDS, f"{good}/{ROUNDS} rounds correct"))

        lost = target.read32(dropped)
        results.append(check("nothing lost so far", lost == 0, f"{lost} dropped"))

        answers = count_answers(port, FLOOD)
        lost = target.read32(dropped)
        results.append(check(f"flood of {FLOOD}", lost > 0 and answers + lost == FLOOD,
                             f"{answers} answered + {lost} dropped = {answers + lost}"))

        late = target.read32(overruns)
        results.append(check("handler always in time", late == 0, f"{late} overruns"))

        answer = ask(port, "n")
        results.append(check("still alive", answer == NUMBERS, repr(answer)))

    print(f"\n{sum(results)}/{len(results)} passed")
    return 0 if all(results) else 1


if __name__ == "__main__":
    sys.exit(main())
