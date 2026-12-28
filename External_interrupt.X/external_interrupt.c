// CONFIG
#pragma config FOSC = XT        // Oscillator Selection bits (XT oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)


#include <xc.h>
#define _XTAL_FREQ 4000000

void __interrupt () isr(void)
{
    INTF = 0;
    GIE = 0;
    
    for(int i=0;i<5;i++)
    {
        for(int j=0;j<8;j++)
        {
            PORTC=(1<<j);
            __delay_ms(300);
        }
        for(int j=7;j>=0;j--)
        {
            PORTC = (1<<j);
            __delay_ms(300);
        }
        PORTC=0X00;
    }
    GIE = 1;
}

void main(void) {
    
    TRISB = 0X01;
    TRISC = 0X00;
    
    PORTC = 0X00;
    PORTB = 0x00;
    
    GIE = 1;
    INTE = 1;
    
    while(1)
    {
        PORTB |= 0XF0;
        __delay_ms(1000);
        PORTB &= 0X0F;
        __delay_ms(1000);
    }
    return;
}