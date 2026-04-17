#include "config.h"
#include "lcm.h"

void LCM_Init()
{
    P0BP &= ~0xff;      //使能LCM的D0~D7 数据脚硬件自动设置端口模式
    P2BP &= ~0xff;      //使能LCM的D8~D15数据脚硬件自动设置端口模式

    P4M0 |= 0x34;       //RS,WR,RD设置成推挽输出
    P4M1 &= ~0x34;

    P5M0 |= 0x02;       //RST设置成推挽输出
    P5M1 &= ~0x02;

    P9M0 |= 0x08;       //CS设置成推挽输出
    P9M1 &= ~0x08;

    LCMIFCR = 0x80|CRMODE;
    LCMIFCFG = 0x02;    //16位模式
    LCMIFCFG2 = 0x04;
    LCMIFSTA = 0x00;
}

void LCM_WriteCmd_CS(WORD cmd)     
{
    LCMIFDATH = cmd>>8;
    LCMIFDATL = cmd;
    LCM_CS_L();
    LCMIFCR = 0x84|CRMODE;
    while (!(LCMIFSTA & 0x01));
    LCMIFSTA = 0x00;
    LCM_CS_H();
}

void LCM_WriteData_CS(WORD dat)     
{
    LCMIFDATH = dat>>8;
    LCMIFDATL = dat;
    LCM_CS_L();
    LCMIFCR = 0x85|CRMODE;
    while (!(LCMIFSTA & 0x01));
    LCMIFSTA = 0x00;
    LCM_CS_H();
}
