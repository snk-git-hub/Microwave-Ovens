#include <xc.h>
#include "clcd.h"

#pragma config FOSC = HS  
#pragma config WDTE = OFF     
#pragma config PWRTE = ON     
#pragma config BOREN = ON
#pragma config LVP = OFF      
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF
#define BLOCK 0xFF
static void draw_block_row(unsigned char line)
{
    for (unsigned char i = 0; i < 16; i++)
        clcd_putch(BLOCK, line + i);
}

void main(void)
{

    ADCON1 = 0x0F;            
    TRISA &= ~0x3C;         
    PORTA &= ~0x3C;     

    init_clcd();
    draw_block_row(LINE1(0));
    clcd_print("  Powering ON", LINE2(0));  
    clcd_print(" Microwave Oven", LINE3(0)); 
    draw_block_row(LINE4(0));
    __delay_ms(2000);   
    clcd_clear();

    clcd_print("1.Micro",      LINE1(0));
    clcd_print("2.Grill",      LINE2(0));
    clcd_print("3.Convection", LINE3(0));
    clcd_print("4.Start",      LINE4(0));
    while (1)
    {
        
    }
}