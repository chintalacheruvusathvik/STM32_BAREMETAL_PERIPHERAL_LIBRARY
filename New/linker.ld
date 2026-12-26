ENTRY(Reset_Handler)

MEMORY
{
    FLASH(rx): ORIGIN = 0x08000000, LENGTH = 512k
    RAM(rwx): ORIGIN = 0x20000000, LENGTH = 128k
}

_estack = ORIGIN(RAM) + LENGTH(RAM);
_Min_Stack_Size = 0x400;        /* 1 KB kept free for the stack */

SECTIONS
{
	.isr_vector :
		{
			. = ALIGN(4);
            KEEP(*(.isr_vector))
            . = ALIGN(4);
        } > FLASH
	.text :
		{
			. = ALIGN(4);
			*(.text*)
			*(.text)
			KEEP(*(.init))
			KEEP(*(.fini))
			. = ALIGN(4);
		} > FLASH
		
	.rodata :
		{
			. = ALIGN(4);
			*(.rodata)
			*(.rodata*)
			. = ALIGN(4);
		} > FLASH
		
	
	.data :
		{
			. = ALIGN(4);
			_sdata = .;
			*(.data)
			*(.data*)
			. = ALIGN(4);
			_edata = .;
		} > RAM AT > FLASH
		_sidata = LOADADDR(.data);
		
	.bss :
		{
			. = ALIGN(4);
			_sbss = .;
			*(.bss)
			*(.bss*)
			*(COMMON)
			. = ALIGN(4);
			_ebss = .;
			
		}  > RAM
	
		_end =.;
}