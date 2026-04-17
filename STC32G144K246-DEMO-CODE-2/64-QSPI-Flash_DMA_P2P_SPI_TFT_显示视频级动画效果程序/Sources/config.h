#ifndef __CONFIG_H__
#define __CONFIG_H__

#include "STC32G144K246.h"
#include <stdarg.h>
#include <string.h>

typedef bit BOOL;
typedef unsigned char BYTE;
typedef unsigned int WORD;
typedef unsigned long DWORD;

typedef unsigned char	u8;
typedef unsigned int	u16;
typedef unsigned long	u32;

#define SEL_HPLL1       1
#define SEL_HPLL2       2
#define HPLL_SEL        SEL_HPLL1

#if(HPLL_SEL==SEL_HPLL1)
    #define MAIN_Fosc   60000000L  //定义主时钟
#else
    #define MAIN_Fosc   60000000L  //定义主时钟
#endif

//#define SEL_HPLL1        1
//#define SEL_HPLL2        2
//#define HPLL_SEL         SEL_HPLL2  //SPI接口使用HPLL2时钟

//#if(HPLL_SEL==SEL_HPLL1)
//    #define MAIN_Fosc        120000000L //定义主时钟（超频）
//#else
//    #define MAIN_Fosc        60000000L  //定义主时钟
//#endif

#define min(a, b)       (a) < (b) ? (a) : (b)
#define max(a, b)       (a) > (b) ? (a) : (b)

#define FALSE           0
#define TRUE            1

void delay_ms(WORD ms);


#endif
