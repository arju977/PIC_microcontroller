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

void main(void)
{
    TRISA0 = 1;   
    TRISB = 0X00;
    TRISC = 0X00;
    RA0 = 0;
    
    // ADCS0 TO 2 = 101 (fosc/16)
    
    ADCON0 = 0X41;
    ADCON1 = 0XC0;
    
    while(1)
    {
        GO_nDONE = 1;                   // GO_nDONE This is the bit used in the xc.h libraray
        while(GO_nDONE == 1);
        PORTC = ADRESH;
        PORTB = ADRESL;
        __delay_ms(1000);
    }
    
    return;
}
