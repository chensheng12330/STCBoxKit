/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/* --- BBS: www.STCAIMCU.com  -----------------------------------------*/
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

#define MAIN_Fosc       48000000UL

#define UART1    1
#define UART2    2
#define UART3    3
#define UART4    4
#define UART5    5
#define UART6    6
#define UART7    7
#define UART8    8

#define PRINTF_SELECT  UART1    //选择 printf 函数所使用的串口，参数 UART1~UART4

//#define Baudrate1       115200L
//#define Baudrate2       115200L
//#define Baudrate3       115200L
//#define Baudrate4       115200L
//#define Baudrate5       115200L
//#define Baudrate6       115200L
//#define Baudrate7       115200L
//#define Baudrate8       115200L

#define UART1_BUF_LENGTH    128     //串口数据缓冲区长度
#define UART2_BUF_LENGTH    128
#define UART3_BUF_LENGTH    128
#define UART4_BUF_LENGTH    128
#define UART5_BUF_LENGTH    128
#define UART6_BUF_LENGTH    128
#define UART7_BUF_LENGTH    128
#define UART8_BUF_LENGTH    128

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

//extern bit B_RX1_TimeOut;
//extern bit B_RX2_TimeOut;
//extern bit B_RX3_TimeOut;
//extern bit B_RX4_TimeOut;
//extern bit B_RX5_TimeOut;
//extern bit B_RX6_TimeOut;
//extern bit B_RX7_TimeOut;
//extern bit B_RX8_TimeOut;

//extern u8  RX1_Cnt;    //接收计数
//extern u8  RX2_Cnt;    //接收计数
//extern u8  RX3_Cnt;    //接收计数
//extern u8  RX4_Cnt;    //接收计数
//extern u8  RX5_Cnt;    //接收计数
//extern u8  RX6_Cnt;    //接收计数
//extern u8  RX7_Cnt;    //接收计数
//extern u8  RX8_Cnt;    //接收计数

//extern u8  xdata RX1_Buffer[UART1_BUF_LENGTH]; //接收缓冲
//extern u8  xdata RX2_Buffer[UART2_BUF_LENGTH]; //接收缓冲
//extern u8  xdata RX3_Buffer[UART3_BUF_LENGTH]; //接收缓冲
//extern u8  xdata RX4_Buffer[UART4_BUF_LENGTH]; //接收缓冲
//extern u8  xdata RX5_Buffer[UART5_BUF_LENGTH]; //接收缓冲
//extern u8  xdata RX6_Buffer[UART6_BUF_LENGTH]; //接收缓冲
//extern u8  xdata RX7_Buffer[UART7_BUF_LENGTH]; //接收缓冲
//extern u8  xdata RX8_Buffer[UART8_BUF_LENGTH]; //接收缓冲

//========================================================================
//                             全局函数声明
//========================================================================

//void UART1_config(u8 brt);
//void UART2_config(u8 brt);
//void UART3_config(u8 brt);
//void UART4_config(u8 brt);
//void UART5_config(u8 brt);
//void UART6_config(u8 brt);
//void UART7_config(u8 brt);
//void UART8_config(u8 brt);

//void UART1_TxByte(char dat);
//void UART2_TxByte(char dat);
//void UART3_TxByte(char dat);
//void UART4_TxByte(char dat);
//void UART5_TxByte(char dat);
//void UART6_TxByte(char dat);
//void UART7_TxByte(char dat);
//void UART8_TxByte(char dat);

#endif