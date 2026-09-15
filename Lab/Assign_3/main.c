#include <LPC214x.h>

unsigned char cc[]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
unsigned char ca[]={0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90};

void d(unsigned int ms)
{
    unsigned long t=T0TC;
    while(T0TC-t<ms);
}

void show(unsigned int n)
{
    unsigned int a=n/10,b=n%10;

    /* Tens */
    IO0SET=0x300; IO1CLR=0x03000000;
    IO0CLR=0xFF; IO0SET=cc[a]; IO0CLR=0x100;
    IO1CLR=0x00FF0000; IO1SET=(unsigned long)ca[a]<<16; IO1SET=0x01000000;
    d(2);

    /* Units */
    IO0SET=0x300; IO1CLR=0x03000000;
    IO0CLR=0xFF; IO0SET=cc[b]; IO0CLR=0x200;
    IO1CLR=0x00FF0000; IO1SET=(unsigned long)ca[b]<<16; IO1SET=0x02000000;
    d(2);
}

int main()
{
    unsigned int n,i;

    PINSEL0&=~0xFFFFF;
    PINSEL2&=~0x3FF;
    IO0DIR|=0x3FF;
    IO1DIR|=0x03FF0000;

    VPBDIV=0;
    T0TCR=2; T0PR=14999; T0TC=0; T0TCR=1;

    while(1)
        for(n=0;n<100;n++)
            for(i=0;i<250;i++)
                show(n);
}