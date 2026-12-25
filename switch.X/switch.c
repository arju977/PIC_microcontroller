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

//  PULL DOWN SWITCH

 void main(void)
{
    TRISB2 = 1;                 // RB2 AS INPUT
    TRISC = 0X00;               // PORTC AS OUTPUT
    
    RB2 = 0;
    PORTC = 0X00;
    
    if(RB2 == 1)                // pull down switch
    {
        PORTC = 0XFF;
        __delay_ms(250);
    }else
    {
       PORTC = 0X00;
       __delay_ms(250);
    }
    return;
}

#endif

 
#if 0
 
// PULL UP SWITCH
 
void main(void)
{
    TRISB3 = 1;                 // RB3 AS INPUT 
    TRISC = 0X00;               // PORTC AS OUTPUT
    
    RB3 = 0;
    PORTC = 0X00;
    
    if(RB3 == 0)                // pull up switch
    {
        PORTC = 0XFF;
        __delay_ms(250);
    }else
    {
       PORTC = 0X00;
       __delay_ms(250);
    }
    return;
}

#endif

#if 0

// SAME PORT SWITCH AND LED
void main(void)
{
    TRISB = 0X01;                   // bit 0 input , all other output
    PORTB = 0X00;
    
    if(RB0 == 1)
    {
        PORTB = 0XF0;               // BIT 4-7 HIGH
        __delay_ms(250);
    }else 
    {
        PORTB = 0X00;               // BIT 4-7 LOW
        __delay_ms(250);
    }
    return;
}

#endif

#if 1

// Switch and the led are on the single pin of port B, C
// RB0 - SWITCH     RC7 - LED

void main(void)
{
    TRISB0 = 1;                 // RB0 INPUT
    TRISC7 = 0;                 // RC7 OUTPUT
    
    RB0 = 0;
    RC7 = 0;
    
    while(1)
    {
        if(RB0 == 1)
        {
            RC7 = 1;
            __delay_ms(50);
        }else
        {
            RC7 = 0;
            __delay_ms(50);
        }
    }
    
    return;
}
        
#endif


