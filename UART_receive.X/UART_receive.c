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
// receive character form the virtual terminal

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
    
    char ch;
    while(1)
    {
        while(RCIF == 0);       // wait for data RCIF bit = 1, RSR full , RSR ==> RCREG;
        ch = RCREG;
        __delay_ms(3000);       // 3 sec delay
        uart_tx(ch);
    }
    return;
}
#endif

#if 0
// type the word in the virtual terminal after enter pressed word will print in terminal

void uart_tx(char str[20])
{
    for(int i=0; str[i]!='\r'; i++)
    {
        while(TRMT == 0);       // waiting for transmission
        TXREG = str[i];         // send character
        
    }
}
void main()
{
    TXSTA = 0X24;
    RCSTA = 0X90;
    SPBRG = 25;
    
    char str[20];
    
    while(1)
    {      
        for(int i=0; i<20 ;i++)
        {
            while(RCIF == 0);       // wait for character
            str[i] = RCREG;         // store character
            
            if(str[i] == '\r')      // enter pressed
            {
                break;
            }           
        }  
        uart_tx(str);
    }
    return;
}

#endif

#if 1

// print hello and write any letter in virtual terminal

void uart_tx(char ch)
{
    TXREG = ch;
    while(TRMT == 0);
}

void uart_rx(void)
{
    char ch;
    while(RCIF == 0);       // wait for data RCIF bit = 1, RSR full , RSR ==> RCREG;
    ch = RCREG;
    __delay_ms(100);
    uart_tx(ch);
}

void uart_strn(char ch[])                // function to print hello
{
    for(int i=0; ch[i]!='\0'; i++)
    {
        uart_tx(ch[i]);         // tx fn to print single character 
    }
}

void main()
{
    TXSTA = 0X24;
    RCSTA = 0X90;
    SPBRG = 25;
        
    while(1)
    {
        uart_strn("Hello");            // function for printing hello in the terminal
        uart_rx();              // FUNCTIION FOR RECEIVE data from terminal
    }
}
#endif