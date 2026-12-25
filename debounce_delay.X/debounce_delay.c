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
void main(void)
{
    TRISB1 = 1;                     // RB1 as INPUT
    TRISC = 0X00;                   // PORTC as output
    
    PORTC = 0X00;                   // initialy all led OFF
    
    int flag = 0;           
    
    while(1)
    {
        if(RB1 == 1)                // cheking switch press
        {
            __delay_ms(50);         // debounce delay
            
            if(RB1 == 1)            // confirm switch press
            {
                while(RB1 == 1);    // wait for switch release
                
                __delay_ms(50);     //  release debounce delay
                
                if(flag == 0)
                {
                    PORTC = 0XFF;       // All LED ON
                    flag = 1;
                }else {
                    PORTC = 0x00;       // All LED OFF
                    flag = 0;
                }
                
            }
        }
    }    
    return;
}

#endif

#if 1
void main(void)
{
    TRISB1 = 1;                     // RB1 as INPUT
    TRISC = 0X00;                   // PORTC as output
    
    PORTC = 0X00;                   // initialy all led OFF
    
    int i, flag = 0;           
    
    while(1)
    {
        if(RB1 == 1)                // cheking switch press
        {
            flag++;
            while(RB1==1);
            __delay_ms(50);         // debounce delay
            
                if(flag == 1)
                {
                    // pattern 1
                    PORTC = 0XFF;
                    __delay_ms(250);
                    PORTC = 0X00;
                     __delay_ms(250);
      
                }else if(flag == 2)
                {
                    // pattern 2
                    PORTC = 0XAA;
                    __delay_ms(250);
                    PORTC = 0X55;
                    __delay_ms(250);
     
                }else if(flag == 3)
                {
                    // pattern 3
                    for(i=0; i<=7; i++)
                    {
                        PORTC = (1<<i);
                        __delay_ms(200);
                    }
                    for(i=7; i>=0; i--)
                    {
                        PORTC = (1<<i);
                        __delay_ms(200);
                    }   
                }else
                {
                    flag = 0;
                    PORTC = 0x00;
                }
    
            }
        }
    
    return;
}
#endif