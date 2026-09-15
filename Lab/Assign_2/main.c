#include <lpc214x.h>

// LCD Data Port
#define LCD_DATA IO0PIN

// LCD Control Pins
#define RS (1<<16)
#define EN (1<<17)

void delay_ms(unsigned int ms);
void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char data);
void lcd_string(char *str);
void lcd_init();

int main()
{
	int i;
    // Configure P0.0-P0.7 as output
    IO0DIR = 0x000300FF;

    lcd_init();

	 while(1)
	 {	   	 	  
    lcd_cmd(0x80);              // First line first position
    lcd_string(" Sushrut Deshpande");
		  delay_ms(1000);
    lcd_cmd(0xC0);              // Second line
    lcd_string("RBT23CB002");

	for(i = 0; i < 32; i++) {
	lcd_cmd(0x18);
	delay_ms(100);
	}
}
}

//-------------------------------

void lcd_init()
{
    delay_ms(20);

    lcd_cmd(0x38);      // 8-bit,2-line,5x7 font
    lcd_cmd(0x0C);      // Display ON Cursor OFF
    lcd_cmd(0x06);      // Auto Increment Cursor
    lcd_cmd(0x01);      // Clear LCD
     delay_ms(2);
}

//-------------------------------

void lcd_cmd(unsigned char cmd)
{
    IO0CLR = 0xFF;          // Clear Data Pins
    IO0SET = cmd;           // Send Command

    IO0CLR = RS;            // RS=0 Command
    IO0SET = EN;            // EN High
    delay_ms(2);
    IO0CLR = EN;            // EN Low
}

//-------------------------------

void lcd_data(unsigned char data)
{
    IO0CLR = 0xFF;          // Clear Data Pins
    IO0SET = data;          // Send Data

    IO0SET = RS;            // RS=1 Data
    IO0SET = EN;            // EN High
    delay_ms(2);
    IO0CLR = EN;            // EN Low
}

//-------------------------------

void lcd_string(char *str)
{
    while(*str)
    {
        lcd_data(*str++);
    }
}

//-------------------------------

void delay_ms(unsigned int ms)
{
    unsigned int i,j;

    for(i=0;i<ms;i++)
    {
        for(j=0;j<250;j++);
    }
}

