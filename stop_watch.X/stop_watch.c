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
#include <stdio.h>
#define _XTAL_FREQ 4000000

void delay()
{
    for(int i=0; i<=1000; i++)          // for 1 sec delay
    {
        TMR0 = 0;               // set initial value of TMR0 as 0
        while(TMR0IF == 0);     // wait condition for the overflow
        TMR0IF = 0;             
    }   
}

void send_string(char *str)
{
    while(*str)
    {
        TXREG = *str++;         // sending the string pointer char to the TXREG
        while(TRMT == 0);       // waiting condion to send the charachter 
    }
}


void main(void)
{
    TXSTA = 0X24;           // for TX
    RCSTA = 0X90;           // for RX
    SPBRG = 25;             // for baud rate
    
    OPTION_REG = 0X81;         // for timer0
    
    int second=0, minute=0, hour=0;
    char str[20];
    
    while(1)
    {
        second++;
        if(second >= 60)
        {
            second = 0;
            minute++;
        }
        if(minute >= 60)
        {
            minute = 0;
            hour++;
        }
        if(hour >= 25)
        {
            hour = 0;
        }
        
        sprintf(str,"%02d : %02d : %02d \r",hour,minute,second);      // to print in virtual terminal using sprintf
        send_string(str);
        delay();
        
    }
        
    return;
}
