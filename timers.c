#include <xc.h>
#include "timers.h"

volatile unsigned int ms_count = 0;
volatile unsigned char one_sec_flag = 0;

void init_timer2(void)
{
    T2CON = 0x21;           
    PR2 = 249;             
    TMR2IF = 0;
    TMR2IE = 1;
    PEIE = 1;
    GIE = 1;
}

void start_timer(void)
{
    TMR2ON = 0;
    TMR2 = 0;
    ms_count = 0;
    one_sec_flag = 0;
    TMR2ON = 1;
}

void resume_timer(void)
{
    TMR2ON = 1;
}

void stop_timer(void)
{
    TMR2ON = 0;
}