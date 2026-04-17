/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/* --- BBS: www.STCAIMCU.com  -----------------------------------------*/
/*---------------------------------------------------------------------*/

#ifndef _UART_H
#define _UART_H

#include "..\..\comm\STC32G144K246.h"

typedef     unsigned char   u8;
typedef     unsigned int    u16;
typedef     unsigned long   u32;

//========================================================================
//                              定义声明
//========================================================================

#define SEL_HPLL1       1
#define SEL_HPLL2       2
#define HPLL_SEL        SEL_HPLL2

#if(HPLL_SEL==SEL_HPLL1)
    #define MAIN_Fosc   120000000L //定义主时钟（超频）
#else
    #define MAIN_Fosc   90000000L  //定义主时钟
#endif

//========================================================================
//                            功能脚切换设置
//========================================================================

#define UART1_SW_P30_P31        0
#define UART1_SW_P36_P37        1
#define UART1_SW_P16_P17        2
#define UART1_SW_P43_P44        3

#define UART2_SW_P10_P11        0
#define UART2_SW_P46_P47        1
#define UART2_SW_P84_P85        2
#define UART2_SW_PA0_PA1        3

#define UART3_SW_P00_P01        0
#define UART3_SW_P50_P51        1
#define UART3_SW_P86_P87        2
#define UART3_SW_PB6_PB7        3

#define UART4_SW_P02_P03        0
#define UART4_SW_P52_P53        1
#define UART4_SW_PA2_PA3        2
#define UART4_SW_PC0_PC1        3

#define UART5_SW_P04_P05        0
#define UART5_SW_P40_P41        1
#define UART5_SW_P14_P15        2
#define UART5_SW_P20_P21        3

#define UART6_SW_P06_P07        0
#define UART6_SW_P62_P63        1
#define UART6_SW_P32_P33        2
#define UART6_SW_P26_P27        3

#define UART7_SW_P50_P51        0
#define UART7_SW_PA4_PA5        1
#define UART7_SW_P90_P91        2
#define UART7_SW_P12_P13        3

#define UART8_SW_P52_P53        0
#define UART8_SW_PA6_PA7        1
#define UART8_SW_P92_P93        2
#define UART8_SW_P60_P61        3

#define UART1_SW(Pin)           P_SW1 = (P_SW1 & 0x3F) | (Pin << 6)

#define UART2_SW(Pin)           do{if(Pin == 0) P_SWX1 &= ~0x20,S2_S  = 0; \
                                   if(Pin == 1) P_SWX1 &= ~0x20,S2_S  = 1; \
                                   if(Pin == 2) P_SWX1 |=  0x20,S2_S  = 0; \
                                   if(Pin == 3) P_SWX1 |=  0x20,S2_S  = 1; \
                                }while(0)

#define UART3_SW(Pin)           do{if(Pin == 0) P_SWX1 &= ~0x40,S3_S  = 0; \
                                   if(Pin == 1) P_SWX1 &= ~0x40,S3_S  = 1; \
                                   if(Pin == 2) P_SWX1 |=  0x40,S3_S  = 0; \
                                   if(Pin == 3) P_SWX1 |=  0x40,S3_S  = 1; \
                                }while(0)

#define UART4_SW(Pin)           do{if(Pin == 0) P_SWX1 &= ~0x80,S4_S  = 0; \
                                   if(Pin == 1) P_SWX1 &= ~0x80,S4_S  = 1; \
                                   if(Pin == 2) P_SWX1 |=  0x80,S4_S  = 0; \
                                   if(Pin == 3) P_SWX1 |=  0x80,S4_S  = 1; \
                                }while(0)

#define UART5_SW(Pin)           P_SWX2 = (P_SWX2 & 0xfc) | (Pin)
#define UART6_SW(Pin)           P_SWX2 = (P_SWX2 & 0xf3) | (Pin << 2)
#define UART7_SW(Pin)           P_SWX5 = (P_SWX5 & 0xcf) | (Pin << 4)
#define UART8_SW(Pin)           P_SWX5 = (P_SWX5 & 0x3f) | (Pin << 6)

//========================================================================
//                             全局变量声明
//========================================================================


//========================================================================
//                             全局函数声明
//========================================================================


#endif