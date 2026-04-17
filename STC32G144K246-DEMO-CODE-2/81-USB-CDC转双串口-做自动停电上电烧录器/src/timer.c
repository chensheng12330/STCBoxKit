/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/*---------------------------------------------------------------------*/

#include "stc.h"
#include "timer.h"

#define T1MS                (65536 - ((FOSC) / 12 / 1000))

BOOL f1ms;
BOOL f10ms;

static BYTE cnt10;

void timer_init()
{
    TMOD &= ~0x0f;
    TL0 = T1MS;
    TH0 = T1MS >> 8;
    TR0 = 1;
    ET0 = 1;
    
    cnt10 = 10;
}

void tm0_isr() interrupt 1
{
    f1ms = 1;
    
    if (!--cnt10)
    {
        cnt10 = 10;
        f10ms = 1;
    }
}

