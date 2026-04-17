
#ifndef __CONFIG_H__
#define __CONFIG_H__
#include "STC32G144K246.H"

#include <def.h>
#include <intrins.h>

#include "stc32g144k246_def.h"
#define PRINTF_USB // printf输出直接重定向到USB接口
#include "usb.h"

#define BASE_Fosc  48000000UL  
#define PLL_Fosc  102400000UL  
#define PLL_I2S1  102400000UL  
#define MAIN_Fosc PLL_Fosc  
#define SYSCLK    MAIN_Fosc


extern void delay_ms(WORD ms);


#endif
