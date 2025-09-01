/*linker script for CortexM3 and CortexM4
By: Ebram Maher
*/

MEMORY
{
/*
NOTE: change the flash and sram size (LENGTH) according to the hardware
*/
flash(RX) : ORIGIN = 0x00000000, LENGTH = 512M
sram(RWX) : ORIGIN = 0x20000000, LENGTH = 512M
}

SECTIONS
{
	.text : {
			*(.vectors*)
			*(.text*)
			*(.rodata*)
			_E_text = .;
	}> flash
	
	.data : {
	
		_S_DATA = .;
			*(.data)
		. = ALIGN(4);
		_E_DATA = .;
		
	}> sram AT> flash
	
	.bss : {
			_S_bss = .;
			*(.bss*)
			_E_bss = .;
			
	}> sram
}