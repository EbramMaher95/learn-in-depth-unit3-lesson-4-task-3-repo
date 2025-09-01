/*
Unit 3 - Lesson 4 - Lab 3
31/8/2025
Author: Ebram Maher
target mcu: ARM CortexM4
*/

//defining our registers

//define the system control register
#define SYSCTL_RCGC2_R		(*((volatile unsigned long*)0x400FE108))

//define the GPIO port direction (input or output)
#define GPIO_PORTF_DIR_R	(*((volatile unsigned long*)0x40025400))

//define the GPIO port enable
#define GPIO_PORTF_DEN_R	(*((volatile unsigned long*)0x4002551C))

//define the GPIO port output data
#define GPIO_PORTF_DATA_R	(*((volatile unsigned long*)0x400253FC))


int main()
{
	
	volatile unsigned long delay_count;
	
	//enable the module clock
	SYSCTL_RCGC2_R = 0x20;
	
	//add a delay to make sure that the GPIO is up and running
	//note: this for loop is not correct because it has no usage so if the optimization
	// is enabled, this line will be deleted so we made it volatile earlier
	for (delay_count = 0; delay_count < 2000; delay_count++);
	
	//set the direction at pin 3 to be outpot
	GPIO_PORTF_DIR_R |= 1<<3;
	
	//enable pin 3
	GPIO_PORTF_DEN_R |= 1<<3;
	
	//toggle the pin using while (1) loop
	while (1)
	{
		//enable the LED
		GPIO_PORTF_DATA_R  |= 1<<3;
		
		//add a delay
		for (delay_count = 0; delay_count < 200000; delay_count++);
		
		//diable the LED
		GPIO_PORTF_DATA_R &= ~(1<<3);
		
		//add a delay
		for (delay_count = 0; delay_count < 200000; delay_count++);
		
	}
	
	
	return 0;
}