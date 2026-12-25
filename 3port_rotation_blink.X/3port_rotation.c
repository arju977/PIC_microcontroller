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
void main(void)
{
    TRISA = 0X00;
    TRISB = 0X00;
    TRISC = 0X00;
    
    PORTA = 0X00;
    PORTB = 0X00;
    PORTC = 0X00;
    
    int i;
    while(1)
    {
        for(i=0; i<6; i++)
        {
            PORTA = (1<<i);
            __delay_ms(500);
        }
        RA5 = 0;
        for(i=7; i>=0; i--)
        {
            PORTC = (1<<i);
            __delay_ms(500);
        }
        RC0 = 0;
        for(i=7; i>=0; i--)
        {
            PORTB = (1<<i);
            __delay_ms(500);
        }
        RB0 = 0;
    }
    return;
}
