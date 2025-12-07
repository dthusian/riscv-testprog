#include"tests.h"

void all_tests() {
  alu_tests();
  mem_tests();
}

volatile int test_maj_number;
volatile int test_min_number;

void test_maj(int x) {
  test_maj_number = x;
}

void test_min(int x) {
  test_min_number = x;
}