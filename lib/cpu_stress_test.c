
#include<stdint.h>

volatile uint32_t array[256];

// synthetic benchmark designed to use a mix of memory accesses and ALU operations
void main() {
  for(uint32_t i = 0; i < 255; i++) {
    array[i] = i;
  }
  uint8_t i = 0;
  uint32_t state = 0xcccccccc;
  while(1) {
    state += array[(uint8_t)(i - 2)] / 4;
    state += array[(uint8_t)(i - 1)] / 2;
    state += array[i];
    state += array[(uint8_t)(i + 1)] / 2;
    state += array[(uint8_t)(i + 2)] / 4;
    array[(uint8_t)(i - 1)] ^= state;
    array[i] ^= 0x12345678;
    array[(uint8_t)(i + 1)] ^= state; 
    i += 1;
  }
}