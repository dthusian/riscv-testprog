#!/bin/bash

set -e

# modify shell script to match your toolchain

TESTFILE="mem_tests.c"
MACHINE="c1"
CC="riscv64-unknown-elf-gcc"
CFLAGS="-ffreestanding -nostdlib -fno-exceptions -fno-unwind-tables -mabi=ilp32 -march=rv32i -O2 -T ../devel/$MACHINE.ld -I ../devel/"
PYTHON3="python3"

build_test() {
  $CC $CFLAGS $1 -o build/$2.elf
  $PYTHON3 ../devel/elf2rom.py --machine $MACHINE build/$2.elf > build/$2.bin
  printf "test $2 => build/$2.bin\n"
}

rm -f build/*
mkdir -p build/

build_test "../devel/${MACHINE}_startup.S testbench.c alu_tests.c" alu_tests
build_test "../devel/${MACHINE}_startup.S testbench.c mem_tests.c" mem_tests
build_test "../devel/${MACHINE}_startup.S cpu_stress_test.c" cpu_stress_test
build_test "fuzz.S" fuzz_test
head -c 1024 /dev/urandom >> build/fuzz_test.bin
if [[ $MACHINE == "c1" ]] ; then
  build_test "../devel/${MACHINE}_startup.S c1_io_tests.c" c1_io_tests
fi