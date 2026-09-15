								#include  <lpc214x.h>              //Includes LPC2148 register definitions

#define LED1_ON() IO1SET=(1<<16)     //Macro Functions to turn ON LED
#define LED1_OFF() IO1CLR=(1<<16)    //Macro Functions to turn OFF LED
void Delay(unsigned int);


void circulate(){
	int i;
	for(i = 16; i <= 31; i++){
	IO1CLR = 0xFFFF0000;
	IO1SET = (1 << i);
	Delay(1000);
	}
}

int  main(void)
{  
    //PINSEL2 = 0x00000000;       // Enable GPIO on all pins

	IO1DIR = 0xFFFF0000;
           // Set P1.16 as Output  to control LEDs
    while(1)    
    {
	circulate();
        //LED1_ON();
        //Delay(1000);
        //LED1_OFF();
        //Delay(1000);
    }
}

void Delay(unsigned int ms)
{
    volatile unsigned int i, j;

    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 1000; j++);
    }
}