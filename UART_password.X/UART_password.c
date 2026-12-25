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
#include <string.h>
#define _XTAL_FREQ      4000000

char pass[20] = "Arjun@123";

void uart_tx(char str[25])
{
    for(int i=0; str[i]!='\0'; i++)
    {
        while(TRMT == 0);
        TXREG = str[i];
    }   
}

void pass_check(char new_pass[25])
{
    if(strcmp(new_pass,pass)==0)
    {
        uart_tx("\r\nLogin Successful\r\n");
    }else 
    {
        uart_tx("\r\nLogin Failed\r\n");
    }
}
void main(void)
{
    TXSTA = 0X24;
    RCSTA = 0X90;
    SPBRG = 25;
    
    char new_pass[20];
    int i;
       
    while(1)
    { 
        for(i=0; i<20; i++)
        {
            while(RCIF == 0);
            new_pass[i] = RCREG;
            if(new_pass[i] == '\r')
            {
                break;
            }
        }
        new_pass[i] = '\0';
        
        uart_tx(new_pass);
        pass_check(new_pass);
    }
    return;
}
