/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/*---------------------------------------------------------------------*/

#include "timer.h"

//========================================================================

#define Timer0_Reload   (MAIN_Fosc / 1000)      //Timer 0 中断频率, 1000次/秒
#define Timer1_Reload   (MAIN_Fosc / 2000)      //Timer 1 中断频率, 2000次/秒
#define Timer2_Reload   (MAIN_Fosc / 3000)      //Timer 2 中断频率, 3000次/秒
#define Timer3_Reload   (MAIN_Fosc / 4000)      //Timer 3 中断频率, 4000次/秒
#define Timer4_Reload   (MAIN_Fosc / 5000)      //Timer 4 中断频率, 5000次/秒

#define Timer5_Reload   (MAIN_Fosc / 900)       //Timer 5 中断频率, 900次/秒
#define Timer6_Reload   (MAIN_Fosc / 800)       //Timer 6 中断频率, 800次/秒
#define Timer7_Reload   (MAIN_Fosc / 700)       //Timer 7 中断频率, 700次/秒
#define Timer8_Reload   (MAIN_Fosc / 600)       //Timer 8 中断频率, 600次/秒
#define Timer9_Reload   (MAIN_Fosc / 500)       //Timer 9 中断频率, 500次/秒
#define Timer10_Reload  (MAIN_Fosc / 400)       //Timer 10 中断频率, 400次/秒
#define Timer11_Reload  (MAIN_Fosc / 300)       //Timer 11 中断频率, 300次/秒
#define Timer17_Reload  (MAIN_Fosc / 200)       //Timer 17 中断频率, 200次/秒
#define Timer18_Reload  (MAIN_Fosc / 100)       //Timer 18 中断频率, 100次/秒

//========================================================================
// 函数: void Timer0_init(void)
// 描述: timer0初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer0_init(void)
{
        TR0 = 0;        //停止计数

    #if (Timer0_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer0设置的中断太快!"

    #elif ((Timer0_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
        ET0 = 1;        //允许中断
    //  PT0 = 1;        //高优先级中断
        TMOD &= ~0x03;
        TMOD |= 0;      //工作模式, 0: 16位自动重装, 1: 16位定时/计数, 2: 8位自动重装, 3: 16位自动重装, 不可屏蔽中断
    //  T0_CT = 1;      //计数
        T0_CT = 0;      //定时
    //  T0CLKO = 1;     //输出时钟
        T0CLKO = 0;     //不输出时钟

        #if (Timer0_Reload < 65536UL)
            T0x12 = 1;  //1T mode
            TH0 = (u8)((65536UL - Timer0_Reload) / 256);
            TL0 = (u8)((65536UL - Timer0_Reload) % 256);
        #else
            T0x12 = 0;  //12T mode
            TH0 = (u8)((65536UL - Timer0_Reload/12) / 256);
            TL0 = (u8)((65536UL - Timer0_Reload/12) % 256);
        #endif

        TR0 = 1;        //开始运行

    #else
        #error "Timer0设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer1_init(void)
// 描述: timer1初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer1_init(void)
{
        TR1 = 0;        //停止计数

    #if (Timer1_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer1设置的中断太快!"

    #elif ((Timer1_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
        ET1 = 1;        //允许中断
    //  PT1 = 1;        //高优先级中断
        TMOD &= ~0x30;
        TMOD |= (0 << 4);   //工作模式, 0: 16位自动重装, 1: 16位定时/计数, 2: 8位自动重装
    //  T1_CT = 1;      //计数
        T1_CT = 0;      //定时
    //  T1CLKO = 1;     //输出时钟
        T1CLKO = 0;     //不输出时钟

        #if (Timer1_Reload < 65536UL)
            T1x12 = 1;  //1T mode
            TH1 = (u8)((65536UL - Timer1_Reload) / 256);
            TL1 = (u8)((65536UL - Timer1_Reload) % 256);
        #else
            T1x12 = 0;  //12T mode
            TH1 = (u8)((65536UL - Timer1_Reload/12) / 256);
            TL1 = (u8)((65536UL - Timer1_Reload/12) % 256);
        #endif

        TR1 = 1;        //开始运行

    #else
        #error "Timer1设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer2_init(void)
// 描述: timer2初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer2_init(void)
{
        T2R = 0;        //停止计数

    #if (Timer2_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer2设置的中断太快!"

    #elif ((Timer2_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
        ET2 = 1;        //允许中断
    //  T2_CT = 1;      //计数
        T2_CT = 0;      //定时
    //  T2CLKO = 1;     //输出时钟
        T2CLKO = 0;     //不输出时钟

        #if (Timer2_Reload < 65536UL)
            T2x12 = 1;  //1T mode
            T2H = (u8)((65536UL - Timer2_Reload) / 256);
            T2L = (u8)((65536UL - Timer2_Reload) % 256);
        #else
            T2x12 = 0;  //12T mode
            T2H = (u8)((65536UL - Timer2_Reload/12) / 256);
            T2L = (u8)((65536UL - Timer2_Reload/12) % 256);
        #endif

        T2R = 1;        //开始运行

    #else
        #error "Timer2设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer3_init(void)
// 描述: timer3初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer3_init(void)
{
        T3R = 0;        //停止计数

    #if (Timer3_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer3设置的中断太快!"

    #elif ((Timer3_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
        ET3 = 1;        //允许中断
    //  T3_CT = 1;      //计数
        T3_CT = 0;      //定时
    //  T3CLKO = 1;     //输出时钟
        T3CLKO = 0;     //不输出时钟

        #if (Timer3_Reload < 65536UL)
            T3x12 = 1;  //1T mode
            T3H = (u8)((65536UL - Timer3_Reload) / 256);
            T3L = (u8)((65536UL - Timer3_Reload) % 256);
        #else
            T3x12 = 0;  //12T mode
            T3H = (u8)((65536UL - Timer3_Reload/12) / 256);
            T3L = (u8)((65536UL - Timer3_Reload/12) % 256);
        #endif

        T3R = 1;        //开始运行

    #else
        #error "Timer3设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer4_init(void)
// 描述: timer4初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer4_init(void)
{
        T4R = 0;        //停止计数

    #if (Timer4_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer4设置的中断太快!"

    #elif ((Timer4_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
        ET4 = 1;        //允许中断
    //  T4_CT = 1;      //计数
        T4_CT = 0;      //定时
    //  T4CLKO = 1;     //输出时钟
        T4CLKO = 0;     //不输出时钟

        #if (Timer4_Reload < 65536UL)
            T4x12 = 1;  //1T mode
            T4H = (u8)((65536UL - Timer4_Reload) / 256);
            T4L = (u8)((65536UL - Timer4_Reload) % 256);
        #else
            T4x12 = 0;  //12T mode
            T4H = (u8)((65536UL - Timer4_Reload/12) / 256);
            T4L = (u8)((65536UL - Timer4_Reload/12) % 256);
        #endif

        T4R = 1;        //开始运行

    #else
        #error "Timer4设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer5_init(void)
// 描述: timer5初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer5_init(void)
{
        T6T5M &= ~0x0f;         //停止计数, 定时模式, 12T模式, 不输出时钟

    #if (Timer5_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer5设置的中断太快!"

    #elif ((Timer5_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
    //  T6T5CFG &= ~0x01;       //禁止中断
        T6T5CFG |=  0x01;       //允许中断
    //  T6T5M |=  0x01;         //输出时钟

        #if (Timer5_Reload < 65536UL)
            T6T5M |=  (1<<1);    //1T mode
            TH5 = (u8)((65536UL - Timer5_Reload) / 256);
            TL5 = (u8)((65536UL - Timer5_Reload) % 256);
        #else
            TH5 = (u8)((65536UL - Timer5_Reload/12) / 256);
            TL5 = (u8)((65536UL - Timer5_Reload/12) % 256);
        #endif

            T6T5M |=  (1<<3);    //开始运行

    #else
        #error "Timer5设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer6_init(void)
// 描述: timer6初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer6_init(void)
{
        T6T5M &= ~0xf0;         //停止计数, 定时模式, 12T模式, 不输出时钟

    #if (Timer6_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer6设置的中断太快!"

    #elif ((Timer6_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
    //  T6T5CFG &= ~0x10;       //禁止中断
        T6T5CFG |=  0x10;       //允许中断
    //  T6T5M |=  0x10;         //输出时钟

        #if (Timer6_Reload < 65536UL)
            T6T5M |=  (1<<5);    //1T mode
            TH6 = (u8)((65536UL - Timer6_Reload) / 256);
            TL6 = (u8)((65536UL - Timer6_Reload) % 256);
        #else
            TH6 = (u8)((65536UL - Timer6_Reload/12) / 256);
            TL6 = (u8)((65536UL - Timer6_Reload/12) % 256);
        #endif

            T6T5M |=  (1<<7);    //开始运行

    #else
        #error "Timer6设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer7_init(void)
// 描述: Timer7初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer7_init(void)
{
        T8T7M &= ~0x0f;     //停止计数, 定时模式, 12T模式, 不输出时钟

    #if (Timer7_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer7设置的中断太快!"

    #elif ((Timer7_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
    //  T8T7CFG &= ~0x01;   //禁止中断
        T8T7CFG |=  0x01;   //允许中断
    //  T8T7M |=  0x01;     //输出时钟

        #if (Timer7_Reload < 65536UL)
            T8T7M |=  (1<<1);    //1T mode
            TH7 = (u8)((65536UL - Timer7_Reload) / 256);
            TL7 = (u8)((65536UL - Timer7_Reload) % 256);
        #else
            TH7 = (u8)((65536UL - Timer7_Reload/12) / 256);
            TL7 = (u8)((65536UL - Timer7_Reload/12) % 256);
        #endif

            T8T7M |=  (1<<3);    //开始运行

    #else
        #error "Timer7设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer8_init(void)
// 描述: Timer8初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer8_init(void)
{
        T8T7M &= ~0xf0;         //停止计数, 定时模式, 12T模式, 不输出时钟

    #if (Timer8_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer8设置的中断太快!"

    #elif ((Timer8_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
    //  T8T7CFG &= ~0x10;       //禁止中断
        T8T7CFG |=  0x10;       //允许中断
    //  T8T7M |=  0x10;         //输出时钟

        #if (Timer8_Reload < 65536UL)
            T8T7M |=  (1<<5);    //1T mode
            TH8 = (u8)((65536UL - Timer8_Reload) / 256);
            TL8 = (u8)((65536UL - Timer8_Reload) % 256);
        #else
            TH8 = (u8)((65536UL - Timer8_Reload/12) / 256);
            TL8 = (u8)((65536UL - Timer8_Reload/12) % 256);
        #endif

            T8T7M |=  (1<<7);    //开始运行

    #else
        #error "Timer8设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer9_init(void)
// 描述: Timer9初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer9_init(void)
{
        T10T9M &= ~0x0f;        //停止计数, 定时模式, 12T模式, 不输出时钟

    #if (Timer9_Reload < 64)    //如果用户设置值不合适， 则不启动定时器
        #error "Timer9设置的中断太快!"

    #elif ((Timer9_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
    //  T10T9CFG &= ~0x01;      //禁止中断
        T10T9CFG |=  0x01;      //允许中断
    //  T10T9M |=  0x01;        //输出时钟

        #if (Timer9_Reload < 65536UL)
            T10T9M |=  (1<<1);  //1T mode
            TH9 = (u8)((65536UL - Timer9_Reload) / 256);
            TL9 = (u8)((65536UL - Timer9_Reload) % 256);
        #else
            TH9 = (u8)((65536UL - Timer9_Reload/12) / 256);
            TL9 = (u8)((65536UL - Timer9_Reload/12) % 256);
        #endif

            T10T9M |=  (1<<3);  //开始运行

    #else
        #error "Timer9设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer10_init(void)
// 描述: Timer10初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer10_init(void)
{
        T10T9M &= ~0xf0;        //停止计数, 定时模式, 12T模式, 不输出时钟

    #if (Timer10_Reload < 64)   //如果用户设置值不合适， 则不启动定时器
        #error "Timer10设置的中断太快!"

    #elif ((Timer10_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
    //  T10T9CFG &= ~0x10;      //禁止中断
        T10T9CFG |=  0x10;      //允许中断
    //  T10T9M |=  0x10;        //输出时钟

        #if (Timer10_Reload < 65536UL)
            T10T9M |=  (1<<5);  //1T mode
            TH10 = (u8)((65536UL - Timer10_Reload) / 256);
            TL10 = (u8)((65536UL - Timer10_Reload) % 256);
        #else
            TH10 = (u8)((65536UL - Timer10_Reload/12) / 256);
            TL10 = (u8)((65536UL - Timer10_Reload/12) % 256);
        #endif

            T10T9M |=  (1<<7);  //开始运行

    #else
        #error "Timer10设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer11_init(void)
// 描述: Timer11初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer11_init(void)
{
        T11CR = 0x00;       //停止计数, 定时模式, 12T模式, 不输出时钟, 禁止中断

    #if (Timer11_Reload < 64)   //如果用户设置值不合适， 则不启动定时器
        #error "Timer11设置的中断太快!"

    #elif ((Timer11_Reload/12) < 65536UL)    //如果用户设置值不合适， 则不启动定时器
    //  T11CR &= ~0x02;     //禁止中断
        T11CR |=  0x02;     //允许中断
    //  T11CR |=  0x20;     //输出时钟

        #if (Timer11_Reload < 65536UL)
            T11CR |=  (1<<4);  //1T mode
            T11H = (u8)((65536UL - Timer11_Reload) / 256);
            T11L = (u8)((65536UL - Timer11_Reload) % 256);
        #else
            T11H = (u8)((65536UL - Timer11_Reload/12) / 256);
            T11L = (u8)((65536UL - Timer11_Reload/12) % 256);
        #endif

            T11CR |=  (1<<7);  //开始运行

    #else
        #error "Timer11设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer17_init(void)
// 描述: Timer17初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer17_init(void)
{
        T18T17M &= ~0x0f;       //停止计数, 定时模式, 12T模式, 不输出时钟

    #if (Timer17_Reload < 64)   //如果用户设置值不合适， 则不启动定时器
        #error "Timer17设置的中断太快!"

    #elif ((Timer17_Reload/12) < 65536UL)   //如果用户设置值不合适， 则不启动定时器
    //  T18T17CFG &= ~0x01;     //禁止中断
        T18T17CFG |=  0x01;     //允许中断
    //  T18T17M |=  0x01;       //输出时钟

        #if (Timer17_Reload < 65536UL)
            T18T17M |=  (1<<1);  //1T mode
            TH17 = (u8)((65536UL - Timer17_Reload) / 256);
            TL17 = (u8)((65536UL - Timer17_Reload) % 256);
        #else
            TH17 = (u8)((65536UL - Timer17_Reload/12) / 256);
            TL17 = (u8)((65536UL - Timer17_Reload/12) % 256);
        #endif

            T18T17M |=  (1<<3);  //开始运行

    #else
        #error "Timer17设置的中断太慢!"
    #endif
}

//========================================================================
// 函数: void Timer18_init(void)
// 描述: Timer18初始化函数.
// 参数: none.
// 返回: none.
// 版本: V1.0, 2025-11-12
//========================================================================
void Timer18_init(void)
{
        T18T17M &= ~0xf0;       //停止计数, 定时模式, 12T模式, 不输出时钟

    #if (Timer18_Reload < 64)   //如果用户设置值不合适， 则不启动定时器
        #error "Timer18设置的中断太快!"

    #elif ((Timer18_Reload/12) < 65536UL)   //如果用户设置值不合适， 则不启动定时器
    //  T18T17CFG &= ~0x10;     //禁止中断
        T18T17CFG |=  0x10;     //允许中断
    //  T18T17M |=  0x10;       //输出时钟

        #if (Timer18_Reload < 65536UL)
            T18T17M |=  (1<<5);  //1T mode
            TH18 = (u8)((65536UL - Timer18_Reload) / 256);
            TL18 = (u8)((65536UL - Timer18_Reload) % 256);
        #else
            TH18 = (u8)((65536UL - Timer18_Reload/12) / 256);
            TL18 = (u8)((65536UL - Timer18_Reload/12) % 256);
        #endif

            T18T17M |=  (1<<7); //开始运行

    #else
        #error "Timer18设置的中断太慢!"
    #endif
}

//==========================================================================

void tm0isr() interrupt 1
{
    P00 = ~P00;
}

void tm1isr() interrupt 3
{
    P01 = ~P01;
}

void tm2isr() interrupt 12
{
    P02 = ~P02;
}

void tm3isr() interrupt 19
{
    P03 = ~P03;
}

void tm4isr() interrupt 20
{
    P04 = ~P04;
}

void tm56isr() interrupt TMR5_TMR6_VECTOR
{
    if(T6T5CFG & 0x08)
    {
        T6T5CFG &= ~0x08;   //Clear T5IF Flag
        P05 = ~P05;
    }

    if(T6T5CFG & 0x80)
    {
        T6T5CFG &= ~0x80;   //Clear T6IF Flag
        P06 = ~P06;
    }
}

void tm78isr() interrupt TMR7_TMR8_VECTOR
{
    if(T8T7CFG & 0x08)
    {
        T8T7CFG &= ~0x08;   //Clear T7IF Flag
        P07 = ~P07;
    }

    if(T8T7CFG & 0x80)
    {
        T8T7CFG &= ~0x80;   //Clear T8IF Flag
        P20 = ~P20;
    }
}

void tm910isr() interrupt TMR9_TMR10_VECTOR
{
    if(T10T9CFG & 0x08)
    {
        T10T9CFG &= ~0x08;   //Clear T9IF Flag
        P21 = ~P21;
    }

    if(T10T9CFG & 0x80)
    {
        T10T9CFG &= ~0x80;   //Clear T10IF Flag
        P22 = ~P22;
    }
}

void tm11isr() interrupt TMR11_VECTOR
{
    P23 = ~P23;
}

void tm1718isr() interrupt TMR17_TMR18_VECTOR
{
    if(T18T17CFG & 0x08)
    {
        T18T17CFG &= ~0x08;   //Clear T17IF Flag
        P24 = ~P24;
    }

    if(T18T17CFG & 0x80)
    {
        T18T17CFG &= ~0x80;   //Clear T18IF Flag
        P25 = ~P25;
    }
}

