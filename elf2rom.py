#!/usr/bin/python3

from elftools.elf.elffile import ELFFile
import argparse
import sys

parser = argparse.ArgumentParser(prog="elf2rom.py", description="Converts an ELF file into a flashable ROM")
parser.add_argument("filename")
parser.add_argument("--machine", choices=["xtfa"])
args = parser.parse_args()

if args.machine == "xtfa":
  ROM_SIZE = 0x40000
  ROM_BASE = 0x0
  rom = bytearray([0 for _ in range(ROM_SIZE)])

  with open(args.filename, "rb") as fp:
    elf = ELFFile(fp)

    for segment in elf.iter_segments(type="PT_LOAD"):
      if segment["p_paddr"] + segment["p_filesz"] > ROM_BASE + ROM_SIZE or segment["p_paddr"] < ROM_BASE:
        print(f"elf2rom.py: segment starting {segment["p_paddr"]} with size {segment["p_filesz"]} doesn't fit in ROM", file=sys.stderr)
        exit(1)
      romaddr = segment["p_paddr"] - ROM_BASE
      romsz = segment["p_filesz"]
      rom[romaddr:romaddr+romsz] = segment.data()
    
    # remove trailing zeroes from rom
    while len(rom) > 0 and rom[-1] == 0:
      rom.pop()

    sys.stdout.buffer.write(rom)
    sys.stdout.buffer.flush()
else:
  print("elf2rom.py: unknown machine", file=sys.stderr)
  exit(1)

