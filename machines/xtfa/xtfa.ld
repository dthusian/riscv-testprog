MEMORY {
  ram(rxw!i)      : org = 0x0, len = 256K
}

SECTIONS {
  .text : {
    *(.rv_entry)
    . = ALIGN(4);
    _ld_stext = .;
    *(.text*)
    _ld_etext = .;
  } > ram

  .rodata : {
    . = ALIGN(4);
    _ld_srodata = .;
    *(.rodata* .srodata*)
    _ld_erodata = .;
  }

  .data : {
    . = ALIGN(4);
    _ld_sdata = .;
    *(.data* .sdata*)
    . = ALIGN(4);
    _ld_edata = .;
  } > ram

  _ld_reloc_src = LOADADDR(.data);

  .bss(NOLOAD) : {
    . = ALIGN(4);
    _ld_sbss = .;
    *(.bss* .sbss*)
    *(COMMON)
    . = ALIGN(4);
    _ld_ebss = .;
  } > ram

  _ld_stack_start = ORIGIN(ram) + LENGTH(ram);
}