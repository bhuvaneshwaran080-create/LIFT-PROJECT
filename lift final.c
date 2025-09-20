/*
 * File:   lift final.c
 * Author: Admin
 *
 * Created on 20 September, 2025, 12:39 PM
 */
#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSCIO oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.
#include <xc.h>
#define _XTAL_FREQ 4000000
int lift=0,sense=0;
void enable()
{
    RE1=1;
    __delay_ms(100);
    RE1=0;
    __delay_ms(100);
    
}
void lcd(char c,char data)
{
    RE0=c;RE2=0;
    PORTD=data;
    enable();   
}
void str(char name[])
{
    for(int i=0;name[i]!='\0';i++)
    {
   lcd(1,name[i]);
    }
}

void main()
{
    PORTA=0X00;
    PORTB=0X00;
    PORTC=0X00;
    PORTD=0X00;
    PORTE=0X00;
    TRISA=0X0F;
    TRISB=0X0F;
    TRISC=0X00;
    TRISD=0X00;
    TRISE=0X00;
    ANSEL=0X00;
    ANSELH=0X00;
    lcd(0,0x38);
    lcd(0,0x0e);
    
    while(1)
    {
       if(RA0==1)
       {
        lift=0; 
        }      
        if( RA1==1)
       {
          lift=1;
        }
       
        if( RA2==1)
       {
          lift=2;
       }
       
       
        if(RA3==1)
       {
          lift=3;
       }
       
       
     if(RB0==1)                 //grd floor
          {
          sense=0;
          }
    
    
     if(RB1==1)                 //1st floor
          {
          sense=1;
          }
     if(RB2==1)                 //2ND FLOOR
          {
          sense=2;
          }    
      if(RB3==1)                 //3RD FLOOR
          {
          sense=3;
          }
       if(lift>sense)
    {
        
        RC0=1;RC1=0;
        lcd(0,0xc0);
        str("UP");
        lcd(0,0x01);
    }
    if(lift<sense)
    {
        
        RC0=1;RC1=0;
        lcd(0,0xc0);
        str("DOWN");
        lcd(0,0x01);
    }
    if(lift==sense)
    {
      
       RC0=0;RC1=0; 
        lcd(0,0xc0);
        str("STOP");
        lcd(0,0x01);
    }
    }}
