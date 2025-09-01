//startup.c
//author: Ebram
//Date: 1/9/2025


#include <stdint.h>

void Reset_Handler();

extern int main(void);

void Default_Handler()
{
	Reset_Handler();
	
}
void Reset_Handler();
void NMI_Handler() __attribute__((weak, alias ("Default_Handler")));
void H_Fault_Handler()__attribute__((weak, alias ("Default_Handler")));

// booking for 1024 bytes located by .bss through unintialized array of int 256 elements
// (256 * 4 = 1024)
static unsigned long stack_top[256];


// g_p_fn_Vectors[] is an array of constant pointers to function that takes nothing and returns void
//the part __attribute__((section(".vectors"))) is to indicate that it shall be in the .vectors section
void (* const g_p_fn_Vectors[]) () __attribute__((section(".vectors"))) =
{
	
	//the first element is the stack pointer
	//(void (*) ()) is the casting for the numerical value
	//if it was kept (uint32_t) it would have worked but will give a warning
	(void (*) ()) ((unsigned long)stack_top + sizeof(stack_top)),
	
	//Reset_Handler is already a function so it doesnot need any casting
	// the same for the NMI_Handler and H_Fault_Handler
	&Reset_Handler,
	&NMI_Handler,
	&H_Fault_Handler
		
};


extern unsigned int _E_text ;
extern unsigned int _S_DATA ;
extern unsigned int _E_DATA ;
extern unsigned int _S_bss ;
extern unsigned int _E_bss ;

void Reset_Handler()
{
	//copy data section from flash to ram
	unsigned int DATA_size = (unsigned char*)&_E_DATA - (unsigned char*)&_S_DATA;
	
	unsigned char * P_src = (unsigned char*)&_E_text;
	unsigned char * P_dst = (unsigned char*)&_S_DATA;
	
	for (int i = 0; i < DATA_size; i++)
	{
		*((unsigned char*)P_dst++) = *((unsigned char*)P_src++);
	
	}
	
	//init .bss section in SRAM = 0
	unsigned int bss_size = (unsigned char*)&_E_bss - (unsigned char*)&_S_bss;
	P_dst = (unsigned char*)&_S_bss;
	for (int i = 0; i < bss_size; i++)
	{
		*((unsigned char*)P_dst++) = (unsigned char)0;
	
	}
	
	//jump to main()
	main();
}

