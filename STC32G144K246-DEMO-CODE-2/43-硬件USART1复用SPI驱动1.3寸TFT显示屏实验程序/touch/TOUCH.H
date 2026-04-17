#ifndef __TOUCH_H
#define __TOUCH_H    
    
/* touch panel interface define */
#define  CMD_RDX  0xD0      //触摸IC读坐标积存器
#define  CMD_RDY  0x90

//IO连接
//sbit DCLK      =    P3^2;   
//sbit TCS       =    P1^5;
//sbit DIN       =    P3^4;   //MOSI
//sbit DOUT      =    P3^3;   //MISO
//sbit Penirq    =    P1^4;   //检测触摸屏响应信号

//sbit DCLK      =    PB^4;   //CLK
//sbit TCS       =    PB^1;   //SS
//sbit DIN       =    PB^2;   //MOSI
//sbit DOUT      =    PB^3;   //MISO
//sbit Penirq    =    PB^0;   //检测触摸屏响应信号

#define T_CLK_H()   PBSETB  = 0x10  //PB4 = 1
#define T_CLK_L()   PBCLRB  = 0x10  //PB4 = 0

#define T_CS_H()    PBSETB  = 0x02  //PB1 = 1
#define T_CS_L()    PBCLRB  = 0x02  //PB1 = 0

#define T_DIN_H()   PBSETB  = 0x04  //PB2 = 1
#define T_DIN_L()   PBCLRB  = 0x04  //PB2 = 0

#define T_DOUT_H()  PBSETB  = 0x08  //PB3 = 1
#define T_DOUT_L()  PBCLRB  = 0x08  //PB3 = 0

#define T_PEN_H()   PBSETB  = 0x01  //PB0 = 1
#define T_PEN_L()   PBCLRB  = 0x01  //PB0 = 0

#define DOUT        (PBIN & 0x08)
#define Penirq      (PBIN & 0x01)

struct tp_pix_
{
    u16 x;
    u16 y;
};
struct tp_pixu32_
{
    u32 x;
    u32 y;
};
extern struct tp_pix_  tp_pixad,tp_pixlcd;     //当前触控坐标的AD值,前触控坐标的像素值   
extern u16 vx,vy;  //比例因子，此值除以1000之后表示多少个AD值代表一个像素点
extern u16 chx,chy;//默认像素点坐标为0时的AD起始值
u8 tpstate(void);
void spistar(void);  
void Touch_Adjust(void);
void point(void); //绘图函数
u16 ReadFromCharFrom7843();         //SPI 读数据
void TP_Draw_Big_Point(u16 x,u16 y,u16 color);
u8 Convert_Pos(void);
#endif  
     
     



