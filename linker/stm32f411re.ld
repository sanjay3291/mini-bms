/* Linker script for STM32F411RE: 512 KB flash, 128 KB SRAM.
 * The linker uses this to decide WHERE every section lives (flash or RAM)
 * and to define the symbols the startup code needs. */

ENTRY(Reset_Handler)               /* tells the debugger where execution starts */

_Min_Heap_Size  = 0x1000;          /* 4 KB reserved for malloc (newlib printf uses it) */
_Min_Stack_Size = 0x1000;          /* 4 KB main stack; checked at link time below */

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

/* Initial stack pointer = top of RAM. The stack grows down from here. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
  /* Vector table first: the core reads word 0 (initial SP) and word 1
   * (reset handler address) from the start of flash at reset. */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector))           /* KEEP: never garbage-collect the table */
    . = ALIGN(4);
  } > FLASH

  /* Code and read-only data stay in flash. */
  .text :
  {
    . = ALIGN(4);
    *(.text)
    *(.text*)
    *(.rodata)
    *(.rodata*)
    KEEP(*(.init))
    KEEP(*(.fini))
    . = ALIGN(4);
    _etext = .;
  } > FLASH

  /* Exception-unwind tables (used by C++ and some libgcc routines). */
  .ARM.exidx :
  {
    *(.ARM.exidx* .gnu.linkonce.armexidx.*)
  } > FLASH

  /* Constructor tables, used by __libc_init_array (needed once we add C++ in M11). */
  .preinit_array : { PROVIDE_HIDDEN(__preinit_array_start = .); KEEP(*(.preinit_array*)) PROVIDE_HIDDEN(__preinit_array_end = .); } > FLASH
  .init_array    : { PROVIDE_HIDDEN(__init_array_start = .);    KEEP(*(SORT(.init_array.*))) KEEP(*(.init_array*)) PROVIDE_HIDDEN(__init_array_end = .); } > FLASH
  .fini_array    : { PROVIDE_HIDDEN(__fini_array_start = .);    KEEP(*(SORT(.fini_array.*))) KEEP(*(.fini_array*)) PROVIDE_HIDDEN(__fini_array_end = .); } > FLASH

  /* Load address (LMA) of .data: where its initial values are stored in flash. */
  _sidata = LOADADDR(.data);

  /* Initialized globals: they RUN from RAM (VMA) but their initial values
   * are STORED in flash (LMA). Startup code copies flash -> RAM. */
  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data)
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT> FLASH

  /* Zero-initialized globals: only RAM is reserved; startup code zeroes it. */
  .bss (NOLOAD) :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss)
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > RAM

  /* Heap and stack check: fail the LINK if they do not fit in RAM. */
  ._user_heap_stack (NOLOAD) :
  {
    . = ALIGN(8);
    PROVIDE(end = .);              /* _sbrk() grows the heap from here */
    . = . + _Min_Heap_Size;
    . = . + _Min_Stack_Size;
    . = ALIGN(8);
  } > RAM

}
