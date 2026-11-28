"""Minimal AArch64 ADRP+ADD string-reference scanner for the duchamp preloader.

No disassembler is installed, so this recovers the one thing the Ghidra
exports care about: which addresses a function references, and whether those
addresses hold printable strings.

The preloader payload is loaded at 0x02001000, so file offset = vaddr - 0x02001000.
"""
import struct
import sys

PAYLOAD = r"C:\Users\Admin\Documents\BTROM\mt6897-unlock-attempt\security\PRELOADER\research\CVE-2026-20435\duchamp_preloader_2024_payload.bin"
BASE = 0x02001000


def sign_extend(v, bits):
    m = 1 << (bits - 1)
    return (v ^ m) - m


def adrp_target(insn, pc):
    immlo = (insn >> 29) & 0x3
    immhi = (insn >> 5) & 0x7FFFF
    imm = sign_extend((immhi << 2) | immlo, 21) << 12
    return (pc & ~0xFFF) + imm


def add_imm(insn):
    """(rd, rn, imm) for ADD (immediate) 64-bit, else None."""
    if (insn & 0x7F000000) != 0x11000000:
        return None
    sf = (insn >> 31) & 1
    op = (insn >> 30) & 1
    S = (insn >> 29) & 1
    if sf != 1 or op != 0 or S != 0:
        return None
    rd = insn & 0x1F
    rn = (insn >> 5) & 0x1F
    imm12 = (insn >> 10) & 0xFFF
    sh = (insn >> 22) & 0x3
    imm = imm12 << (12 if sh == 1 else 0)
    return rd, rn, imm


def ldr_imm_unsigned(insn):
    """(rt, rn, imm) for LDR (immediate, unsigned offset) 64-bit, else None."""
    if (insn & 0xFFC00000) != 0xF9400000:
        return None
    rt = insn & 0x1F
    rn = (insn >> 5) & 0x1F
    imm12 = ((insn >> 10) & 0xFFF) * 8
    return rt, rn, imm12


def adrp_reg(insn):
    """(rd, imm) for ADRP."""
    if (insn & 0x9F000000) != 0x90000000:
        return None
    rd = insn & 0x1F
    immlo = (insn >> 29) & 0x3
    immhi = (insn >> 5) & 0x7FFFF
    imm = sign_extend((immhi << 2) | immlo, 21) << 12
    return rd, imm


def scan(path, funcs):
    d = open(path, "rb").read()
    for name, start, size in funcs:
        print("=" * 70)
        print(f"{name} @ {start:#010x}  ({size} bytes)")
        off = start - BASE
        if off < 0 or off + size > len(d):
            print("  (outside payload)")
            continue
        regs = {}
        for i in range(0, size, 4):
            insn = struct.unpack_from("<I", d, off + i)[0]
            pc = start + i
            a = adrp_reg(insn)
            if a:
                rd, imm = a
                regs[rd] = (pc & ~0xFFF) + imm
                continue
            ad = add_imm(insn)
            if ad:
                rd, rn, imm = ad
                if rn in regs:
                    tgt = regs[rn] + imm
                    regs[rd] = tgt
                    yield_str(d, tgt, pc, regs)
                    continue
            ld = ldr_imm_unsigned(insn)
            if ld:
                rt, rn, imm = ld
                if rn in regs:
                    tgt = regs[rn] + imm
                    yield_str(d, tgt, pc, regs)
    return


def yield_str(d, tgt, pc, regs):
    off = tgt - BASE
    if 0 <= off < len(d):
        # printable run starting here
        run = b""
        j = off
        while j < len(d) and 32 <= d[j] < 127 and len(run) < 120:
            run += bytes([d[j]])
            j += 1
        if len(run) >= 5:
            print(f"  {pc:#010x}: -> {tgt:#010x}  \"{run.decode(errors='replace')}\"")
        else:
            print(f"  {pc:#010x}: -> {tgt:#010x}  (not a string)")
    else:
        print(f"  {pc:#010x}: -> {tgt:#010x}  (outside payload)")


if __name__ == "__main__":
    funcs = [
        ("0xE8/0xC4 handler", 0x020091E8, 0x120),
        ("0xE9 handler", 0x020095C0, 0x100),
        ("0xEA handler", 0x020095D8, 0x100),
        ("GET_ME_ID 0xE1", 0x020095AC, 0x60),
        ("GET_SOC_ID 0xE7", 0x02009260, 0x120),
        ("GET_TARGET_CONFIG 0xD8", 0x02009578, 0x40),
    ]
    scan(PAYLOAD, funcs)
