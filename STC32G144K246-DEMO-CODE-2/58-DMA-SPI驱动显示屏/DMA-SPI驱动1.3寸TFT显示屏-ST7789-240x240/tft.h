#ifndef __TFT_H__
#define __TFT_H__

#include "..\..\comm\STC32G144K246.h"

typedef 	unsigned char	u8;
typedef 	unsigned int	u16;
typedef 	unsigned long	u32;

#define SEL_HPLL1       1
#define SEL_HPLL2       2
#define HPLL_SEL        SEL_HPLL2

#if(HPLL_SEL==SEL_HPLL1)
    #define MAIN_Fosc   120000000L //定义主时钟（超频）
#else
    #define MAIN_Fosc   90000000L  //定义主时钟
#endif

//-----------------LCD端口定义----------------
/*	定义接口	*/
							//GND	STC32G144K246实验箱
							//VCC	3~5V
sbit P_LCD_CLK	=  	P2^5;	//D0	SPI or II2 的时钟脚
sbit P_LCD_SDA	=   P2^3;	//D1	SPI or II2 的数据脚
sbit P_LCD_RST	=  	P2^4;	//RES	复位脚, 低电平复位
sbit P_LCD_DC	=  	P2^2;	//DC	数据或命令脚
sbit P_LCD_CS	=	P2^6;	//CS	片选脚

#define USE_HORIZONTAL      3   //定义液晶屏顺时针旋转方向     0-0度旋转，1-90度旋转，2-180度旋转，3-270度旋转
#define LCD_W               240
#define LCD_H               240

//画笔颜色
#define WHITE         	 0xFFFF
#define BLACK         	 0x0000
#define BLUE           	 0x001F
#define BRED             0XF81F
#define GRED 	         0XFFE0
#define GBLUE			 0X07FF
#define RED           	 0xF800
#define MAGENTA       	 0xF81F
#define GREEN         	 0x07E0
#define CYAN          	 0x7FFF
#define YELLOW        	 0xFFE0
#define BROWN 			 0XBC40 //棕色
#define BRRED 			 0XFC07 //棕红色
#define GRAY  			 0X8430 //灰色
#define DARKBLUE      	 0X01CF	//深蓝色
#define LIGHTBLUE      	 0X7D7C	//浅蓝色
#define GRAYBLUE       	 0X5458 //灰蓝色
#define LIGHTGREEN     	 0X841F //浅绿色
#define LGRAY 			 0XC618 //浅灰色(PANNEL),窗体背景色
#define LGRAYBLUE        0XA651 //浅灰蓝色(中间层颜色)
#define LBBLUE           0X2B12 //浅棕蓝色(选择条目的反色)


typedef struct  
{                                            
    u16 width;          //LCD 宽度
    u16 height;         //LCD 高度
    u16 id;             //LCD ID
    u8  dir;            //横屏还是竖屏控制：0，竖屏；1，横屏。    
    u16 wramcmd;        //开始写gram指令
    u16 rramcmd;        //开始读gram指令
    u16 setxcmd;        //设置x坐标指令
    u16 setycmd;        //设置y坐标指令     
}_lcd_dev;     


void SPI_Init();
void LCD_Init(void);
void LCD_Fill(u16 xsta,u16 ysta,u16 xend,u16 yend,u16 color);
void TFT_ShowStart();
void TFT_ShowEnd();

#endif
