"""Crash the board on purpose, then check that its crash report is right."""
import sys
import time

from elftools.elf.elffile import ELFFile
from pyocd.core.helpers import ConnectHelper

from check_tick import ELF_PATH, find_address

FAULT_MAGIC = 0xDEADBEEF
BFAR_VALID = 1 << 15

CAUSES = {
    1 << 0: "code fetched from a forbidden area",
    1 << 8: "bus error fetching an instruction",
    1 << 9: "bus error reading or writing data",
    1 << 10: "bus error on an earlier write",
    1 << 16: "undefined instruction",
    1 << 17: "jump to an address without the Thumb bit",
    1 << 19: "FPU used but not switched on",
    1 << 24: "unaligned access",
    1 << 25: "divide by zero",
}

# request number: (function that crashes, expected CFSR bit)
CRASHES = {
    1: ("crash_bad_read", 1 << 9),
    2: ("crash_undefined", 1 << 16),
    3: ("crash_divide", 1 << 25),
    4: ("crash_bad_call", 1 << 17),
}


def find_function(elf_path, address):
    """Name of the function that contains this address."""
    with open(elf_path, "rb") as f:
        for symbol in ELFFile(f).get_section_by_name(".symtab").iter_symbols():
            start = symbol["st_value"] & ~1
            if (symbol["st_info"]["type"] == "STT_FUNC"
                    and start <= address < start + symbol["st_size"]):
                return symbol.name
    return "unknown"


def find_line(elf_path, address):
    """Source line number for this address."""
    with open(elf_path, "rb") as f:
        dwarf = ELFFile(f).get_dwarf_info()
        for unit in dwarf.iter_CUs():
            previous = None
            for entry in dwarf.line_program_for_CU(unit).get_entries():
                state = entry.state
                if state is None:
                    continue
                if previous and previous.address <= address < state.address:
                    return previous.line
                previous = None if state.end_sequence else state
    return 0


def read_report(target, info):
    """Read fault_info: 4 words, then the 8 saved registers."""
    words = target.read_memory_block32(info, 12)
    return {"magic": words[0], "cfsr": words[1], "bfar": words[3],
            "lr": words[9], "pc": words[10]}


def main():
    info = find_address(ELF_PATH, "fault_info")
    request = find_address(ELF_PATH, "crash_request")
    options = {"target_override": "cortex_m", "connect_mode": "attach"}
    session = ConnectHelper.session_with_chosen_probe(options=options)
    if session is None:
        sys.exit("No ST-LINK found")

    passed = 0
    with session:
        target = session.target
        for number, (function, bit) in CRASHES.items():
            target.reset()
            target.set_vector_catch(0)      # a debugger may halt on faults: switch that off
            time.sleep(0.5)
            clean = target.read32(info) == 0        # no old report left over
            target.write32(request, number)
            time.sleep(0.1)
            report = read_report(target, info)

            if report["magic"] != FAULT_MAGIC:
                print(f"FAIL  {function}: no crash report")
                continue

            # After a bad jump, PC is where it landed. LR says who jumped.
            place = report["pc"]
            if report["cfsr"] & (1 << 17):
                place = (report["lr"] & ~1) - 2
            found = find_function(ELF_PATH, place)
            line = find_line(ELF_PATH, place)
            causes = [text for flag, text in CAUSES.items() if report["cfsr"] & flag]

            ok = clean and bool(report["cfsr"] & bit) and found == function
            passed += ok
            print(f"{'PASS' if ok else 'FAIL'}  {found}, line {line}: {', '.join(causes)}")
            if report["cfsr"] & BFAR_VALID:
                print(f"      bad address: 0x{report['bfar']:08X}")
        target.reset()

    print(f"\n{passed}/{len(CRASHES)} passed")
    return 0 if passed == len(CRASHES) else 1


if __name__ == "__main__":
    sys.exit(main())
