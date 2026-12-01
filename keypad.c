
#include <xc.h>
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
    ROWS_DDR = 0x00;  
    COL_DDR |= 0x07;  

    PORTD |= 0x0F;
}

unsigned char read_key(unsigned char MODE)
{
    unsigned char row, col;

    for (row = 0; row < 4; row++)
    {
        PORTD |= 0x0F;

        switch (row)
        {
            case 0: RD3 = 0; break;
            case 1: RD2 = 0; break;
            case 2: RD1 = 0; break;
            case 3: RD0 = 0; break;
        }

        for (col = 0; col < 3; col++)
        {
            if ((PORTB & (1 << col)) == 0)
            {
                return keypad[row][col];
            }
        }
    }

    return RELEASED;
}
