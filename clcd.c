#include "clcd.h"

static void clcd_write(unsigned char byte, unsigned char mode)
{
    CLCD_RS = mode;
    CLCD_DATA_PORT = byte;

    CLCD_EN = 1;
    __delay_us(2);          
    CLCD_EN = 0;

    __delay_us(100);        
    if (mode == INST_MODE && byte <= 0x03)
        __delay_ms(2);  
}   

void init_clcd(void)
{
    CLCD_DATA_PORT_DDR = 0x00;
    CLCD_RS_DDR = 0;
    CLCD_EN_DDR = 0;

#ifdef ADCON1
    ADCON1 = 0x0F;         
#endif

    CLCD_EN = 0;
    __delay_ms(20);         

    clcd_write(EIGHT_BIT_MODE, INST_MODE);
    __delay_ms(5);
    clcd_write(EIGHT_BIT_MODE, INST_MODE);
    __delay_ms(1);

    clcd_write(TWO_LINES_5x8_8_BIT_MODE, INST_MODE);
    clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
    clcd_write(ENTRY_MODE_INC, INST_MODE);
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
}

void clcd_putch(const char data, unsigned char addr)
{
    clcd_write(addr, INST_MODE);        
    clcd_write((unsigned char)data, DATA_MODE);
}

void clcd_print(const char *str, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    while (*str)
        clcd_write((unsigned char)*str++, DATA_MODE);
}
void clcd_clear(void)
{
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
}