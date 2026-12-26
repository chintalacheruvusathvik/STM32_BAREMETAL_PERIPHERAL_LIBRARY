"""Test the button interrupt on the real board, through the ST-LINK."""
import sys
import time

from pyocd.core.helpers import ConnectHelper

from check_tick import ELF_PATH, LIMIT_PERCENT, find_address, sample

LINE_13 = 1 << 13
FAKE_EDGES = 100
PRESSES = 10

VECTOR_56 = 0x080000E0
EXTICR4 = 0x40013814
EXTI_IMR = 0x40013C00
EXTI_RTSR = 0x40013C08
EXTI_FTSR = 0x40013C0C
EXTI_SWIER = 0x40013C10
NVIC_ISER1 = 0xE000E104
NVIC_IPR40 = 0xE000E428

results = []


def check(name, passed, detail=""):
    """Print one result and remember it."""
    results.append(passed)
    print(f"{'PASS' if passed else 'FAIL'}  {name}  {detail}")


def test_setup(target):
    """Is every gate between the pin and the CPU open?"""
    handler = find_address(ELF_PATH, "EXTI15_10_IRQHandler") | 1
    check("Vector slot 56 = handler", target.read32(VECTOR_56) == handler)
    check("SYSCFG: line 13 = port C", (target.read32(EXTICR4) >> 4) & 0xF == 2)
    check("EXTI: line 13 on", bool(target.read32(EXTI_IMR) & LINE_13))
    check("EXTI: rising edge on", bool(target.read32(EXTI_RTSR) & LINE_13))
    check("EXTI: falling edge on", bool(target.read32(EXTI_FTSR) & LINE_13))
    check("NVIC: IRQ 40 enabled", bool(target.read32(NVIC_ISER1) & (1 << 8)))
    check("NVIC: priority 5", target.read8(NVIC_IPR40) == 5 << 4)


def test_fake_edges(target, edges, presses):
    """Trigger the interrupt from the PC. Nobody touches the button."""
    edges_before, presses_before = target.read32(edges), target.read32(presses)
    for _ in range(FAKE_EDGES):
        target.write32(EXTI_SWIER, LINE_13)
        time.sleep(0.002)
    new_edges = target.read32(edges) - edges_before
    new_presses = target.read32(presses) - presses_before
    check("Handler ran every time", new_edges == FAKE_EDGES, f"{new_edges}/{FAKE_EDGES}")
    check("No false presses", new_presses == 0, f"{new_presses} counted")


def test_real_presses(target, edges, presses, ticks):
    """Real presses: count them, look for bounce, and check the tick."""
    input(f"\nPress Enter here, then press the blue button {PRESSES} times...")
    edges_before, presses_before = target.read32(edges), target.read32(presses)
    pc_start, board_start = sample(target, ticks)
    input("Finished pressing? Press Enter again...")
    pc_end, board_end = sample(target, ticks)
    new_edges = target.read32(edges) - edges_before
    new_presses = target.read32(presses) - presses_before

    pc_ms = pc_end - pc_start
    error = (((board_end - board_start) & 0xFFFFFFFF) - pc_ms) / pc_ms * 100
    check("Every press counted once", new_presses == PRESSES, f"{new_presses}/{PRESSES}")
    check("Tick still accurate", abs(error) <= LIMIT_PERCENT, f"{error:+.3f} %")
    print(f"INFO  Extra edges from bounce: {new_edges - 2 * new_presses}")


def main():
    edges = find_address(ELF_PATH, "edges")
    presses = find_address(ELF_PATH, "presses")
    ticks = find_address(ELF_PATH, "ms_ticks")
    options = {"target_override": "cortex_m", "connect_mode": "attach"}
    session = ConnectHelper.session_with_chosen_probe(options=options)
    if session is None:
        sys.exit("No ST-LINK found")

    with session:
        test_setup(session.target)
        test_fake_edges(session.target, edges, presses)
        test_real_presses(session.target, edges, presses, ticks)

    print(f"\n{sum(results)}/{len(results)} passed")
    return 0 if all(results) else 1


if __name__ == "__main__":
    sys.exit(main())