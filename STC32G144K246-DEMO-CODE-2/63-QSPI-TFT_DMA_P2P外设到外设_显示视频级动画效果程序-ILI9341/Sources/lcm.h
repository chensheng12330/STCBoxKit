#ifndef __LCM_H__
#define __LCM_H__

#define CRMODE           0x00   //bit6:Boost, bit5:Endian(Write), bit4:XRam Endian(Read)

//#define DATH             P2
//#define DATL             P0

//sbit    LCM_CS      =   P9^3;
sbit    LCM_RS      =   P4^5;
sbit    LCM_WR      =   P4^2;
sbit    LCM_RD      =   P4^4;
sbit    LCM_RST     =   P5^1;

#define LCM_CS_H()  P9SETB  = 0x08  //P93 = 1
#define LCM_CS_L()  P9CLRB  = 0x08  //P93 = 0

void LCM_Init();
void LCM_WriteCmd_CS(WORD cmd);
void LCM_WriteData_CS(WORD dat);    

#endif
