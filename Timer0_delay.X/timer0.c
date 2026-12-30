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
#define _XTAL_FREQ      4000000

#if 0
// delay using timer 0

void delay();

void main(void)
{
    TRISB = 0X00;
    OPTION_REG = 0X81;
    
    while(1)
    {
        PORTB = 0XFF;
        delay();
        PORTB = 0X00;
        delay();
    }
    return;
}

void delay()
{
    TMR0 = 0;                   // making initial value of TMRO = 0
    while(TMR0IF == 0);         // waiting condition flag bit 
    TMR0IF = 0;
}

#endif

#if 1
// ALTERNATE BLINKING USING TIMER DELAY

void delay()
{
    TMR0 = 0; 
    while(TMR0IF == 0);
    TMR0IF = 0;
}

void main()
{
    TRISC = 0X00;
    
    PORTC = 0X00;       
    
    OPTION_REG = 0X87;
    
    while(1)
    {
        PORTC =0XFF;
        delay();
        PORTC = 0X00;
        delay();
    }
    
}
#endif