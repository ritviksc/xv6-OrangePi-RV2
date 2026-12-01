OUTPUT_ARCH("riscv")
ENTRY(_entry)

SECTIONS
{
  /*
   * ensure that entry.S / _entry is at 0x11000000
   */
  . = 0x11000000;

  .text : {
    . = ALIGN(16);
    *(.text._entry)
    *(.text .text.*)
    . = ALIGN(0x1000);
    _trampoline = .;
    *(trampsec)
    . = ALIGN(0x1000);
    ASSERT(. - _trampoline == 0x1000, "error: trampoline larger than one page");
    PROVIDE(etext = .);
  }

  .rodata : {
    . = ALIGN(16);
    *(.srodata .srodata.*) /* do not need to distinguish this from .rodata */
    . = ALIGN(16);
    *(.rodata .rodata.*)
  }

  .data : {
    . = ALIGN(16);
    *(.sdata .sdata.*) /* do not need to distinguish this from .data */
    . = ALIGN(16);
    *(.data .data.*)
  }
  
  /* We want the ramdisk to start at a new fresh page and end at a last byte of a page */
  . = ALIGN(4096);
  PROVIDE(rdisk_start = .);
  .ramdisk : {
    *(.ramdisk)
  }
  . = ALIGN(4096);
  PROVIDE(rdisk_end = .); /* address of new page, 1 byte after ram disk end */
  
  .bss : {
    . = ALIGN(16);
    bss_start = .;

    *(.sbss .sbss.*) /* do not need to distinguish this from .bss */
    
    . = ALIGN(16);
    *(.bss .bss.*)

    . = ALIGN(16);
    bss_end = .;
  }
 
  PROVIDE(end = .);
}
