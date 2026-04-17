#ifndef __TFT_H__
#define __TFT_H__

//-----------------LCD端口定义----------------
/*	定义接口	*/
							//GND	STC32G144K246实验箱
							//VCC	3~5V
sbit P_LCD_CLK	=  	P2^5;	//D0	SPI or II2 的时钟脚
sbit P_LCD_SDA	=   P2^3;	//D1	SPI or II2 的数据脚
sbit P_LCD_RST	=  	P2^4;	//RES	复位脚, 低电平复位
sbit P_LCD_DC	=  	P2^2;	//DC	数据或命令脚
sbit P_LCD_CS	=	P2^6;	//CS	片选脚

#define USE_HORIZONTAL      3       //设置横屏或者竖屏显示 0或1为竖屏 2或3为横屏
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


#define HSCK_MCLK       0
#define HSCK_PLL        1
#define HSCK_SEL        HSCK_PLL

#define PLL_96M         0
#define PLL_144M        1
#define PLL_SEL         PLL_96M

#define CKMS            0x80
#define HSIOCK          0x40
#define MCK2SEL_MSK     0x0c
#define MCK2SEL_SEL1    0x00
#define MCK2SEL_PLL     0x04
#define MCK2SEL_PLLD2   0x08
#define MCK2SEL_IRC48   0x0c
#define MCKSEL_MSK      0x03
#define MCKSEL_HIRC     0x00
#define MCKSEL_XOSC     0x01
#define MCKSEL_X32K     0x02
#define MCKSEL_IRC32K   0x03

#define ENCKM           0x80
#define PCKI_MSK        0x60
#define PCKI_D1         0x00
#define PCKI_D2         0x20
#define PCKI_D4         0x40
#define PCKI_D8         0x60


void SPI_Init();
void LCD_Init(void);

void TFT_ShowStart();
void TFT_ShowEnd();

#endif
