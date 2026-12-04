#include <xc.h>
#include "timers.h"

void __interrupt() isr(void)
{
    if (TMR2IF)
    {
        TMR2IF = 0;

        if (++ms_count >= 1000)
        {
            ms_count = 0;
            one_sec_flag = 1;
        }
    }
}