# Startup asm for xtfa

.global _entry
.section .rv_entry
_entry:
  # setup stack ptr
  la sp,_ld_stack_start

  # copy .data to ram
  la a0,_ld_reloc_src # memcpy src
  la a1,_ld_sdata # memcpy dest start
  la a2,_ld_edata # memcpy dest end
  beq a1,a2,loop0end
loop0:
  lw a3,0(a0)
  sw a3,0(a1)
  addi a0,a0,4
  addi a1,a1,4
  blt a1,a2,loop0
loop0end:

  # zero bss
  la a0,_ld_sbss # memset start
  la a1,_ld_ebss # memset end
  beq a0,a1,loop1end
loop1:
  sw x0,0(a0)
  addi a0,a0,4
  blt a0,a1,loop1
loop1end:

  # call real entrypoint
  call main

  # halt if returned from main
  li a0,0x40000000
  li a1,1
  sw a1,4(a0)

  unimp