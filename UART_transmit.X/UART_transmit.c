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
// data transfer 
void main(void)
{
    TXSTA = 0X24;       // transmiter register
    RCSTA = 0X90;       // receiver register
    SPBRG = 25;         // baud rate set
    
    char ch = 'a';
    
    while(1)
    {
        TXREG = ch;         // assign charachter to TXREG
        while(TRMT == 0);       // waiting delay to TSR to empty
        __delay_ms(500);
    }
    return;
}
#endif

#if 0
// data transfer using function

void data(char b)
{
    TXREG = b;
    while(TRMT == 0);
    __delay_ms(500);
}

void main()
{
    //TRISC = 0X00;
    TXSTA = 0X24;
    RCSTA = 0X90;
    SPBRG = 25;
    
    while(1)
    {
        data('a');
    }
    return;
}
#endif

#if 0
// string transfer using loop

void uart_tx(char ch)
{
    TXREG = ch;
    while(TRMT == 0);
}

void main(void)
{
    TXSTA = 0X24;
    RCSTA = 0X90;
    SPBRG = 25;
    
    char str[20] = "hello world ";
    
    while(1)
    {
        for(int i=0; str[i]!='\0'; i++)
        {
            uart_tx(str[i]);
        }
        __delay_ms(350);
    }
}
#endif

#if 1
// 
void uart_tx(char str[20])
{
    for(int i=0; str[i]!='\0'; i++)
    {
        TXREG = str[i];
        while(TRMT == 0);
    }
}

void main(void)
{
    TXSTA = 0X24;
    RCSTA = 0X90;
    SPBRG = 25;
    
    char str[20] = "Hello Arjun ";
    while(1){
        uart_tx(str);
        __delay_ms(1000);
    }
}
#endif