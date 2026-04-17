/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/* --- BBS: www.STCAIMCU.com  -----------------------------------------*/
/*---------------------------------------------------------------------*/

#include "uart.h"

bit B_TX1_Busy; //发送忙标志
bit B_TX2_Busy; //发送忙标志
bit B_TX3_Busy; //发送忙标志
bit B_TX4_Busy; //发送忙标志
bit B_TX5_Busy; //发送忙标志
bit B_TX6_Busy; //发送忙标志
bit B_TX7_Busy; //发送忙标志
bit B_TX8_Busy; //发送忙标志

bit B_RX1_TimeOut;  //接收超时标志
bit B_RX2_TimeOut;
bit B_RX3_TimeOut;
bit B_RX4_TimeOut;
bit B_RX5_TimeOut;
bit B_RX6_TimeOut;
bit B_RX7_TimeOut;
bit B_RX8_TimeOut;

u8  RX1_Cnt;    //接收计数
u8  RX2_Cnt;    //接收计数
u8  RX3_Cnt;    //接收计数
u8  RX4_Cnt;    //接收计数
u8  RX5_Cnt;    //接收计数
u8  RX6_Cnt;    //接收计数
u8  RX7_Cnt;    //接收计数
u8  RX8_Cnt;    //接收计数

u8  xdata RX1_Buffer[UART1_BUF_LENGTH]; //接收缓冲
u8  xdata RX2_Buffer[UART2_BUF_LENGTH]; //接收缓冲
u8  xdata RX3_Buffer[UART3_BUF_LENGTH]; //接收缓冲
u8  xdata RX4_Buffer[UART4_BUF_LENGTH]; //接收缓冲
u8  xdata RX5_Buffer[UART5_BUF_LENGTH]; //接收缓冲
u8  xdata RX6_Buffer[UART6_BUF_LENGTH]; //接收缓冲
u8  xdata RX7_Buffer[UART7_BUF_LENGTH]; //接收缓冲
u8  xdata RX8_Buffer[UART8_BUF_LENGTH]; //接收缓冲

//========================================================================

void UART1_TxByte(char dat)
{
    //开中断
    B_TX1_Busy = 1;
    SBUF = dat; 
    while(B_TX1_Busy); 

    //不开中断
//    SBUF = dat; 
//    while(TI == 0); 
//    TI = 0;
}

void UART2_TxByte(char dat)
{
    //开中断
    B_TX2_Busy = 1;
    S2BUF = dat; 
    while(B_TX2_Busy); 

    //不开中断
//    S2BUF = dat; 
//    while(S2TI == 0);
//    S2TI = 0;
}

void UART3_TxByte(char dat)
{
    //开中断
    B_TX3_Busy = 1;
    S3BUF = dat; 
    while(B_TX3_Busy); 

    //不开中断
//    S3BUF = dat; 
//    while(S3TI == 0);
//    S3TI = 0;
}

void UART4_TxByte(char dat)
{
    //开中断
    B_TX4_Busy = 1;
    S4BUF = dat; 
    while(B_TX4_Busy); 

    //不开中断
//    S4BUF = dat; 
//    while(S4TI == 0);
//    S4TI = 0;
}

void UART5_TxByte(char dat)
{
    //开中断
    B_TX5_Busy = 1;
    S5BUF = dat; 
    while(B_TX5_Busy); 

    //不开中断
//    S5BUF = dat; 
//    while((S5CON & 2)== 0);
//    S5CON &= ~0x02;
}

void UART6_TxByte(char dat)
{
    //开中断
    B_TX6_Busy = 1;
    S6BUF = dat; 
    while(B_TX6_Busy); 

    //不开中断
//    S6BUF = dat; 
//    while((S6CON & 2)== 0);
//    S6CON &= ~0x02;
}

void UART7_TxByte(char dat)
{
    //开中断
    B_TX7_Busy = 1;
    S7BUF = dat; 
    while(B_TX7_Busy); 

    //不开中断
//    S7BUF = dat; 
//    while((S7CON & 2)== 0);
//    S7CON &= ~0x02;
}

void UART8_TxByte(char dat)
{
    //开中断
    B_TX8_Busy = 1;
    S8BUF = dat; 
    while(B_TX8_Busy); 

    //不开中断
//    S8BUF = dat; 
//    while((S8CON & 2)== 0);
//    S8CON &= ~0x02;
}

//========================================================================
// 函数: SetTimer2Baudraye(u16 dat)
// 描述: 设置Timer2做波特率发生器。
// 参数: dat: Timer2的重装值.
// 返回: none.
// 版本: VER1.0
// 日期: 2014-11-28
// 备注: 
//========================================================================
void SetTimer2Baudraye(u16 dat)
{
    T2R = 0;    //Timer stop
    T2_CT = 0;    //Timer2 set As Timer
    T2x12 = 1;    //Timer2 set as 1T mode
    T2H = dat / 256;
    T2L = dat % 256;
    ET2 = 0;    //禁止中断
    T2R = 1;    //Timer run enable
}

//========================================================================
// 函数: void UART1_config(u8 brt)
// 描述: UART1初始化函数。
// 参数: brt: 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer1做波特率.
// 返回: none.
// 版本: VER1.0
// 日期: 2014-11-28
// 备注: 
//========================================================================
void UART1_config(u8 brt)    // 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer1做波特率.
{
    /*********** 波特率使用定时器2 *****************/
    if(brt == 2)
    {
        S1BRT = 1;    //S1 BRT Use Timer2;
        SetTimer2Baudraye((u16)(65536UL - (MAIN_Fosc / 4) / Baudrate1));
    }

    /*********** 波特率使用定时器1 *****************/
    else
    {
        TR1 = 0;
        S1BRT = 0;        //S1 BRT Use Timer1;
        T1_CT = 0;        //Timer1 set As Timer
        T1x12 = 1;        //Timer1 set as 1T mode
        TMOD &= ~0x30;  //Timer1_16bitAutoReload;
        TH1 = (u8)((65536UL - (MAIN_Fosc / 4) / Baudrate1) / 256);
        TL1 = (u8)((65536UL - (MAIN_Fosc / 4) / Baudrate1) % 256);
        ET1 = 0;    //禁止中断
        TR1  = 1;
    }
    /*************************************************/

    SCON = (SCON & 0x3f) | 0x40;    //UART1模式, 0x00: 同步移位输出, 0x40: 8位数据,可变波特率, 0x80: 9位数据,固定波特率, 0xc0: 9位数据,可变波特率
//  PS  = 1;    //高优先级中断
    ES  = 1;    //允许中断
    REN = 1;    //允许接收
    UART1_SW(UART1_SW_P36_P37);     //UART1_SW_P30_P31,UART1_SW_P36_P37,UART1_SW_P16_P17,UART1_SW_P43_P44

    UR1TOCR = 0xc0; //bit7:使能超时接收，bit6:使能超时中断，bit5:超时时钟选择 1:系统时钟  0:串口数据位率(波特率)
    UR1TOTL = 0x20;
    UR1TOTH = 0x00; //0x5666 = 22118
    UR1TOTE = 0x00; //需要写 UR1TOTE 后，新的TM值才会生效
}

//========================================================================
// 函数: void UART2_config(u8 brt)
// 描述: UART2初始化函数。
// 参数: brt: 选择波特率, 2: 使用Timer2做波特率, 其它值: 无效.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-07-28
// 备注: 
//========================================================================
void UART2_config(u8 brt)    // 选择波特率, 2: 使用Timer2做波特率, 其它值: 无效.
{
    /*********** 波特率固定使用定时器2 *****************/
    if(brt == 2)
    {
        SetTimer2Baudraye((u16)(65536UL - (MAIN_Fosc / 4) / Baudrate2));

        S2CON = (S2CON & 0x3f) | 0x40;    //UART2模式, 0x00: 同步移位输出, 0x40: 8位数据,可变波特率, 0x80: 9位数据,固定波特率, 0xc0: 9位数据,可变波特率
        ES2   = 1;       //允许中断
        S2REN = 1;         //允许接收
        UART2_SW(UART2_SW_P10_P11);     //UART2_SW_P10_P11,UART2_SW_P46_P47,UART2_SW_P84_P85,UART2_SW_PA0_PA1

        UR2TOCR = 0xc0; //bit7:使能超时接收，bit6:使能超时中断，bit5:超时时钟选择 1:系统时钟  0:串口数据位率(波特率)
        UR2TOTL = 0x20;
        UR2TOTH = 0x00; //0x5666 = 22118
        UR2TOTE = 0x00; //需要写 UR2TOTE 后，新的TO值才会生效
    }
}

//========================================================================
// 函数: void UART3_config(u8 brt)
// 描述: UART3初始化函数。
// 参数: brt: 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer3做波特率.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-07-28
// 备注: 
//========================================================================
void UART3_config(u8 brt)    // 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer3做波特率.
{
    if(brt == 2)
    {
        S3CFG &= ~0x01; //串口3选择定时器2为波特率发生器
        SetTimer2Baudraye((u16)(65536UL - (MAIN_Fosc / 4) / Baudrate3));
        S3CON = 0x50;   //8位数据, 允许接收
    }
    else
    {
        S3CFG |= 0x01;  //串口3选择定时器3为波特率发生器
        S3CON = 0x50;   //8位数据, 允许接收
        T3H = (65536UL - (MAIN_Fosc / 4) / Baudrate3) / 256;
        T3L = (65536UL - (MAIN_Fosc / 4) / Baudrate3) % 256;
        T3x12 = 1;      //Timer3 set as 1T mode
        T3R = 1;        //Timer run enable
    }
    ES3  = 1;       //允许UART3中断
    UART3_SW(UART3_SW_P86_P87);     //UART3_SW_P00_P01,UART3_SW_P50_P51,UART3_SW_P86_P87,UART3_SW_PB6_PB7

    UR3TOCR = 0xc0; //bit7:使能超时接收，bit6:使能超时中断，bit5:超时时钟选择 1:系统时钟  0:串口数据位率(波特率)
    UR3TOTL = 0x40;
    UR3TOTH = 0x00; //0x5666 = 22118
    UR3TOTE = 0x00; //需要写 UR3TOTE 后，新的TO值才会生效
}

//========================================================================
// 函数: void UART4_config(u8 brt)
// 描述: UART4初始化函数。
// 参数: brt: 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer4做波特率.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-07-28
// 备注: 
//========================================================================
void UART4_config(u8 brt)    // 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer4做波特率.
{
    if(brt == 2)
    {
        S4CFG &= ~0x01; //串口4选择定时器2为波特率发生器
        SetTimer2Baudraye((u16)(65536UL - (MAIN_Fosc / 4) / Baudrate4));
        S4CON = 0x50;   //8位数据, 允许接收
    }
    else
    {
        S4CFG |= 0x01;  //串口4选择定时器4为波特率发生器
        S4CON = 0x50;   //8位数据, 允许接收
        T4H = (65536UL - (MAIN_Fosc / 4) / Baudrate4) / 256;
        T4L = (65536UL - (MAIN_Fosc / 4) / Baudrate4) % 256;
        T4_CT = 0;  //Timer4 set As Timer
        T4x12 = 1;  //Timer4 set as 1T mode
        T4R = 1;    //Timer run enable
    }
    ES4  = 1;       //允许UART4中断
    UART4_SW(UART4_SW_P02_P03);     //UART4_SW_P02_P03,UART4_SW_P52_P53,UART4_SW_PA2_PA3,UART4_SW_PC0_PC1

    UR4TOCR = 0xc0; //bit7:使能超时接收，bit6:使能超时中断，bit5:超时时钟选择 1:系统时钟  0:串口数据位率(波特率)
    UR4TOTL = 0x40;
    UR4TOTH = 0x00; //0x5666 = 22118
    UR4TOTE = 0x00; //需要写 UR4TOTE 后，新的TO值才会生效
}

//========================================================================
// 函数: void UART5_config(u8 brt)
// 描述: UART5初始化函数。
// 参数: brt: 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer5做波特率.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-07-28
// 备注: 
//========================================================================
void UART5_config(u8 brt)    // 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer5做波特率.
{
    if(brt == 2)
    {
        S5CFG &= ~0x01; //串口5选择定时器2为波特率发生器
        SetTimer2Baudraye((u16)(65536UL - (MAIN_Fosc / 4) / Baudrate5));
        S5CON = 0x50;   //8位数据, 允许接收
    }
    else
    {
        S5CFG |= 0x01;  //串口5选择定时器5为波特率发生器
        S5CON = 0x50;   //8位数据, 允许接收
        TH5 = (65536UL - (MAIN_Fosc / 4) / Baudrate5) / 256;
        TL5 = (65536UL - (MAIN_Fosc / 4) / Baudrate5) % 256;
        T6T5M &= ~0x0f;
        T6T5M |= 0x0a;
    }
    S5INTR |= 0x80;       //允许UART5中断
    UART5_SW(UART5_SW_P04_P05);     //UART5_SW_P04_P05,UART5_SW_P40_P41,UART5_SW_P14_P15,UART5_SW_P20_P21

    UR5TOCR = 0xc0; //bit7:使能超时接收，bit6:使能超时中断，bit5:超时时钟选择 1:系统时钟  0:串口数据位率(波特率)
    UR5TOTL = 0x40;
    UR5TOTH = 0x00; //0x5666 = 22118
    UR5TOTE = 0x00; //需要写 UR5TOTE 后，新的TO值才会生效
}

//========================================================================
// 函数: void UART6_config(u8 brt)
// 描述: UART6初始化函数。
// 参数: brt: 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer6做波特率.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-07-28
// 备注: 
//========================================================================
void UART6_config(u8 brt)    // 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer6做波特率.
{
    if(brt == 2)
    {
        S6CFG &= ~0x01; //串口6选择定时器2为波特率发生器
        SetTimer2Baudraye((u16)(65536UL - (MAIN_Fosc / 4) / Baudrate6));
        S6CON = 0x50;   //8位数据, 允许接收
    }
    else
    {
        S6CFG |= 0x01;  //串口6选择定时器6为波特率发生器
        S6CON = 0x50;   //8位数据, 允许接收
        TH6 = (65536UL - (MAIN_Fosc / 4) / Baudrate6) / 256;
        TL6 = (65536UL - (MAIN_Fosc / 4) / Baudrate6) % 256;
        T6T5M &= ~0xf0;
        T6T5M |= 0xa0;
    }
    S6INTR |= 0x80;       //允许UART6中断
    UART6_SW(UART6_SW_P06_P07);     //UART6_SW_P06_P07,UART6_SW_P62_P63,UART6_SW_P32_P33,UART6_SW_P26_P27

    UR6TOCR = 0xc0; //bit7:使能超时接收，bit6:使能超时中断，bit5:超时时钟选择 1:系统时钟  0:串口数据位率(波特率)
    UR6TOTL = 0x40;
    UR6TOTH = 0x00; //0x5666 = 22118
    UR6TOTE = 0x00; //需要写 UR6TOTE 后，新的TO值才会生效
}

//========================================================================
// 函数: void UART7_config(u8 brt)
// 描述: UART7初始化函数。
// 参数: brt: 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer7做波特率.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-07-28
// 备注: 
//========================================================================
void UART7_config(u8 brt)    // 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer7做波特率.
{
    if(brt == 2)
    {
        S7CFG &= ~0x01; //串口7选择定时器2为波特率发生器
        SetTimer2Baudraye((u16)(65536UL - (MAIN_Fosc / 4) / Baudrate7));
        S7CON = 0x50;   //8位数据, 允许接收
    }
    else
    {
        S7CFG |= 0x01;  //串口7选择定时器7为波特率发生器
        S7CON = 0x50;   //8位数据, 允许接收
        TH7 = (65536UL - (MAIN_Fosc / 4) / Baudrate7) / 256;
        TL7 = (65536UL - (MAIN_Fosc / 4) / Baudrate7) % 256;
        T8T7M &= ~0x0f;
        T8T7M |= 0x0a;
    }
    S7INTR |= 0x80;       //允许UART7中断
    UART7_SW(UART7_SW_P50_P51);     //UART7_SW_P50_P51,UART7_SW_PA4_PA5,UART7_SW_P90_P91,UART7_SW_P12_P13

    UR7TOCR = 0xc0; //bit7:使能超时接收，bit6:使能超时中断，bit5:超时时钟选择 1:系统时钟  0:串口数据位率(波特率)
    UR7TOTL = 0x40;
    UR7TOTH = 0x00; //0x5666 = 22118
    UR7TOTE = 0x00; //需要写 UR7TOTE 后，新的TO值才会生效
}

//========================================================================
// 函数: void UART8_config(u8 brt)
// 描述: UART8初始化函数。
// 参数: brt: 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer8做波特率.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-07-28
// 备注: 
//========================================================================
void UART8_config(u8 brt)    // 选择波特率, 2: 使用Timer2做波特率, 其它值: 使用Timer8做波特率.
{
    if(brt == 2)
    {
        S8CFG &= ~0x01; //串口8选择定时器2为波特率发生器
        SetTimer2Baudraye((u16)(65536UL - (MAIN_Fosc / 4) / Baudrate8));
        S8CON = 0x50;   //8位数据, 允许接收
    }
    else
    {
        S8CFG |= 0x01;  //串口8选择定时器8为波特率发生器
        S8CON = 0x50;   //8位数据, 允许接收
        TH8 = (65536UL - (MAIN_Fosc / 4) / Baudrate8) / 256;
        TL8 = (65536UL - (MAIN_Fosc / 4) / Baudrate8) % 256;
        T8T7M &= ~0xf0;
        T8T7M |= 0xa0;
    }
    S8INTR |= 0x80;       //允许UART8中断
    UART8_SW(UART8_SW_P52_P53);     //UART8_SW_P52_P53,UART8_SW_PA6_PA7,UART8_SW_P92_P93,UART8_SW_P60_P61

    UR8TOCR = 0xc0; //bit7:使能超时接收，bit6:使能超时中断，bit5:超时时钟选择 1:系统时钟  0:串口数据位率(波特率)
    UR8TOTL = 0x40;
    UR8TOTH = 0x00; //0x5666 = 22118
    UR8TOTE = 0x00; //需要写 UR8TOTE 后，新的TO值才会生效
}

//========================================================================
// 函数: void UART1_int (void) interrupt UART1_VECTOR
// 描述: UART1中断函数。
// 参数: nine.
// 返回: none.
// 版本: VER1.0
// 日期: 2014-11-28
// 备注: 
//========================================================================
void UART1_int (void) interrupt 4
{
    if(RI)
    {
        RI = 0;             //Clear Rx flag
        RX1_Buffer[RX1_Cnt] = SBUF;
        if(++RX1_Cnt >= UART1_BUF_LENGTH)   RX1_Cnt = 0;    //防溢出
    }

    if(TI)
    {
        TI = 0;             //Clear Tx flag
        B_TX1_Busy = 0;
    }

    if(UR1TOSR & 0x01)
    {
        B_RX1_TimeOut = 1;
        UR1TOSR = 0x80;     //设置 RTOCF 清除超时标志位 TOIF
    }
}

//========================================================================
// 函数: void UART2_int (void) interrupt UART2_VECTOR
// 描述: UART2中断函数。
// 参数: nine.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-11-13
// 备注: 
//========================================================================
void UART2_int (void) interrupt UART2_VECTOR
{
    if(S2RI)
    {
        S2RI = 0;           //Clear Rx flag
        RX2_Buffer[RX2_Cnt] = S2BUF;
        if(++RX2_Cnt >= UART2_BUF_LENGTH)   RX2_Cnt = 0;
    }

    if(S2TI)
    {
        S2TI = 0;           //Clear Tx flag
        B_TX2_Busy = 0;
    }

    if(UR2TOSR & 0x01)
    {
        B_RX2_TimeOut = 1;
        UR2TOSR = 0x80;     //设置 RTOCF 清除超时标志位 TOIF
    }
}

//========================================================================
// 函数: void UART3_int (void) interrupt UART3_VECTOR
// 描述: UART3中断函数。
// 参数: nine.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-11-13
// 备注: 
//========================================================================
void UART3_int (void) interrupt UART3_VECTOR
{
    if(S3RI)
    {
        S3RI = 0;           //Clear Rx flag
        RX3_Buffer[RX3_Cnt] = S3BUF;
        if(++RX3_Cnt >= UART3_BUF_LENGTH)   RX3_Cnt = 0;
    }

    if(S3TI)
    {
        S3TI = 0;           //Clear Tx flag
        B_TX3_Busy = 0;
    }

    if(UR3TOSR & 0x01)
    {
        B_RX3_TimeOut = 1;
        UR3TOSR = 0x80;     //设置 RTOCF 清除超时标志位 TOIF
    }
}

//========================================================================
// 函数: void UART4_int (void) interrupt UART4_VECTOR
// 描述: UART4中断函数。
// 参数: nine.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-11-13
// 备注: 
//========================================================================
void UART4_int (void) interrupt UART4_VECTOR
{
    if(S4RI)
    {
        S4RI = 0;           //Clear Rx flag
        RX4_Buffer[RX4_Cnt] = S4BUF;
        if(++RX4_Cnt >= UART4_BUF_LENGTH)   RX4_Cnt = 0;
    }

    if(S4TI)
    {
        S4TI = 0;           //Clear Tx flag
        B_TX4_Busy = 0;
    }

    if(UR4TOSR & 0x01)
    {
        B_RX4_TimeOut = 1;
        UR4TOSR = 0x80;     //设置 RTOCF 清除超时标志位 TOIF
    }
}

//========================================================================
// 函数: void UART5_int (void) interrupt UART5_VECTOR
// 描述: UART5中断函数。
// 参数: nine.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-11-13
// 备注: 
//========================================================================
void UART5_int (void) interrupt UART5_VECTOR
{
    if(S5CON & 0x01)
    {
        S5CON &= ~0x01;     //Clear Rx flag
        RX5_Buffer[RX5_Cnt] = S5BUF;
        if(++RX5_Cnt >= UART5_BUF_LENGTH)   RX5_Cnt = 0;
    }

    if(S5CON & 0x02)
    {
        S5CON &= ~0x02;     //Clear Tx flag
        B_TX5_Busy = 0;
    }

    if(UR5TOSR & 0x01)
    {
        B_RX5_TimeOut = 1;
        UR5TOSR = 0x80;     //设置 RTOCF 清除超时标志位 TOIF
    }
}

//========================================================================
// 函数: void UART6_int (void) interrupt UART6_VECTOR
// 描述: UART6中断函数。
// 参数: nine.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-11-13
// 备注: 
//========================================================================
void UART6_int (void) interrupt UART6_VECTOR
{
    if(S6CON & 0x01)
    {
        S6CON &= ~0x01;     //Clear Rx flag
        RX6_Buffer[RX6_Cnt] = S6BUF;
        if(++RX6_Cnt >= UART6_BUF_LENGTH)   RX6_Cnt = 0;
    }

    if(S6CON & 0x02)
    {
        S6CON &= ~0x02;     //Clear Tx flag
        B_TX6_Busy = 0;
    }

    if(UR6TOSR & 0x01)
    {
        B_RX6_TimeOut = 1;
        UR6TOSR = 0x80;     //设置 RTOCF 清除超时标志位 TOIF
    }
}

//========================================================================
// 函数: void UART7_int (void) interrupt UART7_VECTOR
// 描述: UART7中断函数。
// 参数: nine.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-11-13
// 备注: 
//========================================================================
void UART7_int (void) interrupt UART7_VECTOR
{
    if(S7CON & 0x01)
    {
        S7CON &= ~0x01;     //Clear Rx flag
        RX7_Buffer[RX7_Cnt] = S7BUF;
        if(++RX7_Cnt >= UART7_BUF_LENGTH)   RX7_Cnt = 0;
    }

    if(S7CON & 0x02)
    {
        S7CON &= ~0x02;     //Clear Tx flag
        B_TX7_Busy = 0;
    }

    if(UR7TOSR & 0x01)
    {
        B_RX7_TimeOut = 1;
        UR7TOSR = 0x80;     //设置 RTOCF 清除超时标志位 TOIF
    }
}

//========================================================================
// 函数: void UART8_int (void) interrupt UART8_VECTOR
// 描述: UART8中断函数。
// 参数: nine.
// 返回: none.
// 版本: VER1.0
// 日期: 2024-11-13
// 备注: 
//========================================================================
void UART8_int (void) interrupt UART8_VECTOR
{
    if(S8CON & 0x01)
    {
        S8CON &= ~0x01;     //Clear Rx flag
        RX8_Buffer[RX8_Cnt] = S8BUF;
        if(++RX8_Cnt >= UART8_BUF_LENGTH)   RX8_Cnt = 0;
    }

    if(S8CON & 0x02)
    {
        S8CON &= ~0x02;     //Clear Tx flag
        B_TX8_Busy = 0;
    }

    if(UR8TOSR & 0x01)
    {
        B_RX8_TimeOut = 1;
        UR8TOSR = 0x80;     //设置 RTOCF 清除超时标志位 TOIF
    }
}

//========================================================================
// printf 输出接口选择
//========================================================================
#if(PRINTF_SELECT == UART1)

void UartPutc(char dat)
{
    UART1_TxByte(dat);
}

#elif(PRINTF_SELECT == UART2)

void UartPutc(char dat)
{
    UART2_TxByte(dat);
}

#elif(PRINTF_SELECT == UART3)

void UartPutc(char dat)
{
    UART3_TxByte(dat);
}

#elif(PRINTF_SELECT == UART4)

void UartPutc(char dat)
{
    UART4_TxByte(dat);
}

#elif(PRINTF_SELECT == UART5)

void UartPutc(char dat)
{
    UART5_TxByte(dat);
}

#elif(PRINTF_SELECT == UART6)

void UartPutc(char dat)
{
    UART6_TxByte(dat);
}

#elif(PRINTF_SELECT == UART7)

void UartPutc(char dat)
{
    UART7_TxByte(dat);
}

#elif(PRINTF_SELECT == UART8)

void UartPutc(char dat)
{
    UART8_TxByte(dat);
}

#endif

char putchar(char c)
{
    UartPutc(c);
    return c;
}
