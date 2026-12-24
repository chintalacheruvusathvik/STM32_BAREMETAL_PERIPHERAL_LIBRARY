"""Check the STM32's 1 ms tick against the PC clock, through the ST-LINK."""
import sys
import time

from elftools.elf.elffile import ELFFile
from pyocd.core.helpers import ConnectHelper

ELF_PATH = r"D:\STM projects - new\New\Debug\New.elf"
TEST_SECONDS = 30
LIMIT_PERCENT = 1.0


def find_address(elf_path, name):
    """Look up a variable's address in the ELF file."""
    with open(elf_path, "rb") as f:
        found = ELFFile(f).get_section_by_name(".symtab").get_symbol_by_name(name)
    if not found:
        sys.exit(f"{name} not found in {elf_path}")
    return found[0]["st_value"]


def sample(target, address):
    """Read the counter; return (PC time in ms, board ticks)."""
    before = time.perf_counter()
    ticks = target.read32(address)
    after = time.perf_counter()
    return (before + after) / 2 * 1000, ticks


def main():
    address = find_address(ELF_PATH, "ms_ticks")
    options = {"target_override": "cortex_m", "connect_mode": "attach"}
    session = ConnectHelper.session_with_chosen_probe(options=options)
    if session is None:
        sys.exit("No ST-LINK found")

    with session:
        pc_start, board_start = sample(session.target, address)
        print(f"Measuring for {TEST_SECONDS} s...")
        time.sleep(TEST_SECONDS)
        pc_end, board_end = sample(session.target, address)

    pc_ms = pc_end - pc_start
    board_ms = (board_end - board_start) & 0xFFFFFFFF   # safe across wrap-around
    error = (board_ms - pc_ms) / pc_ms * 100
    passed = abs(error) <= LIMIT_PERCENT

    print(f"PC clock : {pc_ms:.1f} ms")
    print(f"Board    : {board_ms} ms")
    print(f"Error    : {error:+.3f} %")
    print("PASS" if passed else "FAIL")
    return 0 if passed else 1


if __name__ == "__main__":
    sys.exit(main())