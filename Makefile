MACHINE = xtfa

CC ?= riscv64-unknown-elf-gcc
CFLAGS ?= -ffreestanding -nostdlib -fno-exceptions -fno-unwind-tables -mabi=ilp32 -march=rv32i -O2 -T machines/$(MACHINE)/$(MACHINE).ld -I lib/
PYTHON3 ?= python3

SOURCES = lib/alu_tests.c lib/mem_tests.c lib/tests.c machines/$(MACHINE)/$(MACHINE)_startup.S machines/$(MACHINE)/$(MACHINE).c

all: out/test.bin

out/test.elf: $(SOURCES)
	mkdir -p out
	$(CC) $(CFLAGS) $(SOURCES) -o out/test.elf

out/test.bin: out/test.elf
	$(PYTHON3) elf2rom.py out/test.elf --machine $(MACHINE) > out/test.bin

clean:
	rm out/test.elf out/test.bin