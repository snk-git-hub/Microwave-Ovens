#include <xc.h>
#include "clcd.h"     _
#include "keypad.h"
static unsigned char keypad[4][3] =
{
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'},
    {'*', '0', '#'}
};
void init_matrix(void)
{
    ROWS_DDR &= 0xF0;          
    COL_DDR  |= 0x07;          
    OPTION_REGbits.nRBPU = 0;  
    PORTD |= 0x0F;
}

static unsigned char scan_key(void)
{
    for (unsigned char row = 0; row < 4; row++)
    {
        PORTD |= 0x0F;

        switch (row)
        {
            case 0: RD3 = 0; break;
            case 1: RD2 = 0; break;
            case 2: RD1 = 0; break;
            case 3: RD0 = 0; break;
        }
        __delay_us(10);

        for (unsigned char col = 0; col < 3; col++)
        {
            if ((PORTB & (1 << col)) == 0)
                return keypad[row][col];
        }
    }
    return RELEASED;
}

unsigned char read_key(unsigned char mode)
{
    static unsigned char once = 1;
    unsigned char k = scan_key();

    if (mode == LEVEL)
        return k;

    if (k == RELEASED)
    {
        if(!once){
            __delay_ms(20);
            if(scan_key()==RELEASED){
                once=1;
            }
        }
    }
    else if (once) 
    {
        once = 0;
        __delay_ms(20);        
        return k;
    }
    return RELEASED;
}