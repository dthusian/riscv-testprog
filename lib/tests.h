#ifndef TESTS_H
#define TESTS_H

extern volatile int test_maj_number;
extern volatile int test_min_number;

void test_min(int x);
void test_maj(int x);

void alu_tests();
void mem_tests();

void all_tests();

#endif // TESTS_H