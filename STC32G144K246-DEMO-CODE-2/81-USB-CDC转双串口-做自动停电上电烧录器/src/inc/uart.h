#ifndef __UART_H__
#define __UART_H__

#define BR(n)                   (65536 - ((FOSC) / (n) + 2)/ 4)

//========================================================================
//                            π¶ƒ‹Ω≈«–ªª…Ë÷√
//========================================================================

#define UART2_SW_P10_P11        0
#define UART2_SW_P46_P47        1
#define UART2_SW_P84_P85        2
#define UART2_SW_PA0_PA1        3

#define UART3_SW_P00_P01        0
#define UART3_SW_P50_P51        1
#define UART3_SW_P86_P87        2
#define UART3_SW_PB6_PB7        3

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

void uart_init();
void uart_set_parity();
void uart_set_baud();
void uart_polling();

extern BOOL Uart3TxBusy;
extern BOOL Uart2TxBusy;

extern BYTE Uart3RxRptr;
extern BYTE Uart2RxRptr;
extern BYTE Uart3RxWptr;
extern BYTE Uart2RxWptr;

extern BYTE Uart3TxRptr;
extern BYTE Uart2TxRptr;
extern BYTE Uart3TxWptr;
extern BYTE Uart2TxWptr;

extern BYTE xdata Uart3RxBuffer[256];
extern BYTE xdata Uart2RxBuffer[256];
extern BYTE xdata Uart3TxBuffer[256];
extern BYTE xdata Uart2TxBuffer[256];

#endif
