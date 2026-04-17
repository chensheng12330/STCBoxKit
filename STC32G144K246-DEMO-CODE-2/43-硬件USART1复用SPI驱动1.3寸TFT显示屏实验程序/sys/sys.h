#ifndef __SYS_H
#define __SYS_H	

#include "..\..\comm\STC32G144K246.h"

#define	u8 unsigned char
#define	u16 unsigned int
#define	u32 unsigned long

/****************  用户定义宏  ****************/

#define SEL_HPLL1       1
#define SEL_HPLL2       2
#define HPLL_SEL        SEL_HPLL2

#if(HPLL_SEL==SEL_HPLL1)
    #define MAIN_Fosc   120000000L //定义主时钟（超频）
#else
    #define MAIN_Fosc   90000000L  //定义主时钟
#endif


void delay_ms(int count);
void delay_us(int count);

	  		 
#endif  
	 
	 



