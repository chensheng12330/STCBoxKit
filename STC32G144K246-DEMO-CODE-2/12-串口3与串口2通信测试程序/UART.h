/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/*---------------------------------------------------------------------*/

#ifndef _UART_H
#define _UART_H

#include "..\comm\STC32G144K246.h"

typedef     unsigned char   u8;
typedef     unsigned int    u16;
typedef     unsigned long   u32;

//========================================================================
//                              定义声明
//========================================================================

#define Baudrate1       115200L
#define Baudrate2       115200L
#define Baudrate3       115200L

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

//========================================================================
//                             全局变量声明
//========================================================================


//========================================================================
//                             全局函数声明
//========================================================================

void UART1_config(u8 brt);
void UART2_config(u8 brt);
void UART3_config(u8 brt);

#endif