#include <lpc214x.h>

#define RS (1<<10)
#define EN (1<<11)
#define D  0x00FF0000

#define GREEN (1<<16)
#define RED   (1<<17)
#define BUZZER (1<<18)

void delay(int x)
{
    int i,j;
    for(i=0;i<x;i++)
        for(j=0;j<6000;j++);
}

void cmd(char x)
{
    IO0CLR=D|RS;
    IO0SET=x<<16;
    IO0SET=EN;
    delay(1);
    IO0CLR=EN;
}

void data(char x)
{
    IO0CLR=D;
    IO0SET=(x<<16)|RS;
    IO0SET=EN;
    delay(1);
    IO0CLR=EN;
}

void str(char *s)
{
    while(*s)
        data(*s++);
}

int main()
{
    int a,t;

    IO0DIR |= D|RS|EN;
    IO1DIR |= GREEN|RED|BUZZER;

    // P0.28 = AD0.1
    PINSEL1 = (PINSEL1 & ~(3<<24)) | (1<<24);

    // ADC0.1, CLKDIV=14, ADC ON
    AD0CR = (1<<1) | (14<<8) | (1<<21);

    // LCD initialization
    cmd(0x38);
    cmd(0x0C);
    cmd(0x06);
    cmd(0x01);
    delay(20);

    cmd(0x80);
    str("Temperature:");

    while(1)
    {
        // Start ADC
        AD0CR |= (1<<24);
        while(!(AD0GDR & (1UL<<31)));

        a = (AD0GDR>>6) & 1023;
        AD0CR &= ~(7<<24);

        // Convert to Celsius
        t = a*330/1023;

        // LED and buzzer control
        if(t < 60)
        {
            IO1SET = GREEN;
            IO1CLR = RED|BUZZER;
        }
        else
        {
            IO1SET = RED|BUZZER;
            IO1CLR = GREEN;
        }

        // Display temperature
        cmd(0xC0);

        if(t >= 100)
            data(t/100 + '0');
        else
            data(' ');

        data(t/10%10 + '0');
        data(t%10 + '0');
        data(0xDF);
        data('C');

        delay(500);
    }
}