#include"tests.h"
#include<stdint.h>

uint32_t data1[3] = {
  0xff00ff00u,
  0x11223344u,
  0x77878777u,
};

uint32_t data2;

#define TEST_LOAD(min, instr, offs, expect) \
  test_min(min); \
  __asm__ volatile ( \
    "la a0,data1\n" \
    #instr " a1," #offs "(a0)\n" \
    "li a2," #expect "\n" \
    "beq a1,a2,br_%=\n" \
    "ebreak\n" \
    "br_%=: nop\n" \
    : : : "a0", "a1", "a2" \
  )

#define TEST_STORE(min, instr, base_pattern, st_pattern, offs, expect) \
  test_min(min); \
  __asm__ volatile ( \
    "la a0,data2\n" \
    "li a1," #base_pattern "\n" \
    "li a2," #st_pattern "\n" \
    "li a3," #expect "\n" \
    "sw a1,0(a0)\n" \
    #instr " a2," #offs "(a0)\n" \
    "lw a4,0(a0)\n" \
    "beq a4,a3,br_%=\n" \
    "ebreak\n" \
    "br_%=: nop\n" \
    : : : "a0", "a1", "a2", "a3", "a4" \
  )

void lb_test() {
  test_maj(26);

  TEST_LOAD(1, lb, 0, 0x00);
  TEST_LOAD(2, lb, 1, 0xffffffff);
  TEST_LOAD(3, lb, 2, 0x00);
  TEST_LOAD(4, lb, 3, 0xffffffff);
  TEST_LOAD(5, lb, 4, 0x44);
  TEST_LOAD(6, lb, 5, 0x33);
  TEST_LOAD(7, lb, 6, 0x22);
  TEST_LOAD(8, lb, 7, 0x11);
  TEST_LOAD(9, lb, 8, 0x77);
  TEST_LOAD(10, lb, 9, 0xffffff87);
  TEST_LOAD(11, lb, 10, 0xffffff87);
  TEST_LOAD(12, lb, 11, 0x77);
}

void lbu_test() {
  test_maj(27);

  TEST_LOAD(1, lbu, 0, 0x00);
  TEST_LOAD(2, lbu, 1, 0xff);
  TEST_LOAD(3, lbu, 2, 0x00);
  TEST_LOAD(4, lbu, 3, 0xff);
  TEST_LOAD(5, lbu, 4, 0x44);
  TEST_LOAD(6, lbu, 5, 0x33);
  TEST_LOAD(7, lbu, 6, 0x22);
  TEST_LOAD(8, lbu, 7, 0x11);
  TEST_LOAD(9, lbu, 8, 0x77);
  TEST_LOAD(10, lbu, 9, 0x87);
  TEST_LOAD(11, lbu, 10, 0x87);
  TEST_LOAD(12, lbu, 11, 0x77);
}

void lh_test() {
  test_maj(28);

  TEST_LOAD(1, lh, 0, 0xffffff00);
  TEST_LOAD(2, lh, 2, 0xffffff00);
  TEST_LOAD(3, lh, 4, 0x3344);
  TEST_LOAD(4, lh, 6, 0x1122);
  TEST_LOAD(5, lh, 8, 0xffff8777);
  TEST_LOAD(6, lh, 10, 0x7787);
}

void lhu_test() {
  test_maj(29);

  TEST_LOAD(1, lhu, 0, 0xff00);
  TEST_LOAD(2, lhu, 2, 0xff00);
  TEST_LOAD(3, lhu, 4, 0x3344);
  TEST_LOAD(4, lhu, 6, 0x1122);
  TEST_LOAD(5, lhu, 8, 0x8777);
  TEST_LOAD(6, lhu, 10, 0x7787);
}

void lw_test() {
  test_maj(30);

  TEST_LOAD(1, lw, 0, 0xff00ff00);
  TEST_LOAD(2, lw, 4, 0x11223344);
  TEST_LOAD(3, lw, 8, 0x77878777);
}

void sb_test() {
  test_maj(31);

  TEST_STORE(1, sb, 0xf0f0f0f0, 0x0f, 0, 0xf0f0f00f);
  TEST_STORE(2, sb, 0xf0f0f0f0, 0x0f, 1, 0xf0f00ff0);
  TEST_STORE(3, sb, 0xf0f0f0f0, 0x0f, 2, 0xf00ff0f0);
  TEST_STORE(4, sb, 0xf0f0f0f0, 0x0f, 3, 0x0ff0f0f0);
  TEST_STORE(5, sb, 0x12345678, 0xcc, 0, 0x123456cc);
  TEST_STORE(6, sb, 0x12345678, 0xcc, 1, 0x1234cc78);
  TEST_STORE(7, sb, 0x12345678, 0xcc, 2, 0x12cc5678);
  TEST_STORE(8, sb, 0x12345678, 0xcc, 3, 0xcc345678);
}

void sh_test() {
  test_maj(32);

  TEST_STORE(1, sh, 0xf0f0f0f0, 0xff0f, 0, 0xf0f0ff0f);
  TEST_STORE(2, sh, 0xf0f0f0f0, 0xff0f, 2, 0xff0ff0f0);
  TEST_STORE(3, sh, 0x12345678, 0xcddc, 0, 0x1234cddc);
  TEST_STORE(4, sh, 0x12345678, 0xcddc, 2, 0xcddc5678);
}

void sw_test() {
  test_maj(33);

  TEST_STORE(1, sw, 0xf0f0f0f0, 0xff0ff0ff, 0, 0xff0ff0ff);
  TEST_STORE(2, sw, 0x12345678, 0xcddcddcc, 0, 0xcddcddcc);
}

void mem_tests() {
  lb_test();
  lbu_test();
  lh_test();
  lhu_test();
  lw_test();
  
  sb_test();
  sh_test();
  sw_test();
}