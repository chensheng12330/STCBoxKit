#include "uart.h"


BYTE xdata pRxBuffer[256];    // UART串口数据接收缓冲区
BYTE xdata pFlashBuffer[256]; // Flash数据缓冲区
BYTE bReadPtr;                // 缓冲区读数据指针
BYTE bWritePtr;               // 缓冲区写数据指针
BOOL bTxBusy;                 // UART串口发送忙标志
void putchar(char dat){
		
		if(ES){
			while (bTxBusy)
					;
			SBUF = dat;
			bTxBusy = TRUE;
		}else{
			SBUF = dat;
			while (!TI);
			TI = 0;
		}
    
}
void UART_Isr() interrupt UART1_VECTOR
{
    if (TI)
    {
        TI = 0;
        bTxBusy = FALSE;
    }

    if (RI)
    {
        RI = 0;
        pRxBuffer[bWritePtr++] = SBUF;
    }
}

void UART_Flush()
{
    bReadPtr = 0;
    bWritePtr = 0;
}

void UART_SendData(BYTE *dat, int size)
{
    while (size--)
        putchar(*dat++);
}
void UART_SendStr(char * str)
{
    while (*str != '\0')
        putchar(*str++);
}
//char _getkey()
//{
//    while (bReadPtr == bWritePtr)
//        ;

//    return pRxBuffer[bReadPtr++];
//}

#define BAUD (65536 - MAIN_Fosc / 4 / 115200UL)

void usart1_init()
{
    P_SW1 |= 0x00;  //UART1 switch to, 0x00: P3.0 P3.1, 0x40: P3.6 P3.7, 0x80: P1.6 P1.7, 0xC0: P4.3 P4.4
    //P3M0 = 0x80; P3M1 = 0x7f; 

    SCON = 0x50;  // 8位数据,可变波特率
    T1x12 = 1;    // 定时器时钟1T模式
    S1BRT = 0;    // 串口1选择定时器1为波特率发生器
    TMOD &= 0x0F; // 设置定时器模式

    TL1 = BAUD;
    TH1 = BAUD >> 8;
    TR1 = 1; // 定时器1开始计时
    TI = 0;
    ES = 1; // 使能串口1中断
    PS = 1;
		PSH = 1;
		ES = 0; // 禁止串口1中断
    UART_Flush();
    bTxBusy = FALSE;
}