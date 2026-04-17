#include "config.h"
#include "tft.h"

//========================================================================
// 描述: SPI初始化函数
// 参数: 无
// 返回: 无
//========================================================================
void SPI_Init()
{
    P_LCD_CLK = 1;  //SCLK
    P_LCD_SDA = 1;  //MOSI
    P_LCD_RST = 1;  //RES
    P_LCD_DC  = 1;  //DC
    P_LCD_CS  = 1;  //CS

    P2M1 &= ~0x28;  //P2.3(MOSI) P2.5(SCLK)设置成推挽输出
    P2M0 |= 0x28;
    
    P2SR &= ~0x28;  //P2.3(MOSI) P2.5(SCLK)设置成高速模式
    P2PU |= 0x54;   //SPI接口使能上拉电阻

    SPI_S1 = 0;     //00: P1.2 P1.3 P1.4 P1.5, 01: P2.2 P2.3 P2.4 P2.5, 10: P5.4 P4.0 P4.1 P4.2, 11: P3.5 P3.4 P3.3 P3.2
    SPI_S0 = 1;

    SSIG = 1;       //1: 忽略SS脚，由MSTR位决定主机还是从机        0: SS脚用于决定主机还是从机。
    SPEN = 1;       //1: 允许SPI，                                0: 禁止SPI，所有SPI管脚均为普通IO
    DORD = 0;       //1: LSB先发，                                0: MSB先发
    MSTR = 1;       //1: 设为主机                                 0: 设为从机
    CPOL = 1;       //1: 空闲时SCLK为高电平，                     0: 空闲时SCLK为低电平
    CPHA = 1;       //1: 数据在SCLK前沿驱动,后沿采样.              0: 数据在SCLK前沿采样,后沿驱动.
    SPCTL = (SPCTL & ~3) | 3;   //SPI 时钟频率选择, 0: 4T, 1: 8T,  2: 16T,  3: 2T

    SPI_CLKDIV = 2; //SPI_CLKDIV时钟分频

    SPIF = 1;       //清SPIF标志
    WCOL = 1;       //清WCOL标志

    HSSPI_CFG = 0;
    DMA_SPI_ITVH = 0;
    DMA_SPI_ITVL = 0;
}

//========================================================================
// 描述: 写SPI一个字节函数
// 参数: 无
// 返回: 无
//========================================================================
void LCD_SendByte(u8 dat)
{
    SPDAT = dat;            //发送一个字节
    while(SPIF == 0);       //等待发送完成
    SPSTAT = 0x80 + 0x40;   //清0 SPIF和WCOL标志
}

/******************************************************************************
      函数说明：LCD写入数据
      入口数据：dat 写入的数据
      返回值：  无
******************************************************************************/
void LCD_WR_DATA8(u8 dat)
{
    P_LCD_CS = 0;
    LCD_SendByte(dat);
    P_LCD_CS = 1;
}

/******************************************************************************
      函数说明：LCD写入数据
      入口数据：dat 写入的数据
      返回值：  无
******************************************************************************/
void LCD_WR_DATA16(u16 dat)
{
    P_LCD_CS = 0;
    LCD_SendByte((u8)(dat>>8));
    LCD_SendByte((u8)dat);
    P_LCD_CS = 1;
}

/******************************************************************************
      函数说明：LCD写入命令
      入口数据：dat 写入的命令
      返回值：  无
******************************************************************************/
void LCD_WR_REG(u8 dat)
{
    P_LCD_DC = 0;//写命令
    P_LCD_CS = 0;
    LCD_SendByte(dat);
    P_LCD_CS = 1;
    P_LCD_DC = 1;//写数据
}

/******************************************************************************
      函数说明：设置起始和结束地址
      入口数据：x1,x2 设置列的起始和结束地址
               y1,y2 设置行的起始和结束地址
      返回值：  无
******************************************************************************/
void LCD_Address_Set(u16 x1,u16 y1,u16 x2,u16 y2)
{
    if(USE_HORIZONTAL == 1)
    {
        y1 += 80;
        y2 += 80;
    }
    else if(USE_HORIZONTAL == 3)
    {
        x1 += 80;
        x2 += 80;
    }

    LCD_WR_REG(0x2a);//列地址设置
    LCD_WR_DATA16(x1);
    LCD_WR_DATA16(x2);
    LCD_WR_REG(0x2b);//行地址设置
    LCD_WR_DATA16(y1);
    LCD_WR_DATA16(y2);
    LCD_WR_REG(0x2c);//储存器写
}

/******************************************************************************
      函数说明：LCD初始化函数
      入口数据：无
      返回值：  无
******************************************************************************/
void LCD_Init(void)
{
    P_LCD_RST = 0;
    delay_ms(100);
    P_LCD_RST = 1;
    delay_ms(100);

    LCD_WR_REG(0x11);   //Sleep out 退出睡眠
    delay_ms(120);      //Delay 120ms
    LCD_WR_REG(0x36);   //显存访问控制
         if(USE_HORIZONTAL == 0)    LCD_WR_DATA8(0x00);
    else if(USE_HORIZONTAL == 1)    LCD_WR_DATA8(0xC0);
    else if(USE_HORIZONTAL == 2)    LCD_WR_DATA8(0x70);
    else LCD_WR_DATA8(0xA0);

    LCD_WR_REG(0x3A);    //接口格式
    LCD_WR_DATA8(0x05);

    LCD_WR_REG(0xB2);
    LCD_WR_DATA8(0x1F);
    LCD_WR_DATA8(0x1F);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x33);
    LCD_WR_DATA8(0x33);

    LCD_WR_REG(0xB7);
    LCD_WR_DATA8(0x35);

    LCD_WR_REG(0xBB);
    LCD_WR_DATA8(0x20);   //2b

    LCD_WR_REG(0xC0);
    LCD_WR_DATA8(0x2C);

    LCD_WR_REG(0xC2);
    LCD_WR_DATA8(0x01);

    LCD_WR_REG(0xC3);
    LCD_WR_DATA8(0x01);

    LCD_WR_REG(0xC4);
    LCD_WR_DATA8(0x18);   //VDV, 0x20:0v

    LCD_WR_REG(0xC6);
    LCD_WR_DATA8(0x13);   //0x13:60Hz

    LCD_WR_REG(0xD0);
    LCD_WR_DATA8(0xA4);
    LCD_WR_DATA8(0xA1);

    LCD_WR_REG(0xD6);
    LCD_WR_DATA8(0xA1);   //sleep in后，gate输出为GND

    //---------------ST7789V gamma setting-------------//
    LCD_WR_REG(0xE0);    //Set Gamma
    LCD_WR_DATA8(0xF0);
    LCD_WR_DATA8(0x04);
    LCD_WR_DATA8(0x07);
    LCD_WR_DATA8(0x04);
    LCD_WR_DATA8(0x04);
    LCD_WR_DATA8(0x04);
    LCD_WR_DATA8(0x25);
    LCD_WR_DATA8(0x33);
    LCD_WR_DATA8(0x3C);
    LCD_WR_DATA8(0x36);
    LCD_WR_DATA8(0x14);
    LCD_WR_DATA8(0x12);
    LCD_WR_DATA8(0x29);
    LCD_WR_DATA8(0x30);

    LCD_WR_REG(0xE1);    //Set Gamma
    LCD_WR_DATA8(0xF0);
    LCD_WR_DATA8(0x02);
    LCD_WR_DATA8(0x04);
    LCD_WR_DATA8(0x05);
    LCD_WR_DATA8(0x05);
    LCD_WR_DATA8(0x21);
    LCD_WR_DATA8(0x25);
    LCD_WR_DATA8(0x32);
    LCD_WR_DATA8(0x3B);
    LCD_WR_DATA8(0x38);
    LCD_WR_DATA8(0x12);
    LCD_WR_DATA8(0x14);
    LCD_WR_DATA8(0x27);
    LCD_WR_DATA8(0x31);

    LCD_WR_REG(0xE4);
    LCD_WR_DATA8(0x1D);   //使用240根gate  (N+1)*8
    LCD_WR_DATA8(0x00);   //设定gate起点位置
    LCD_WR_DATA8(0x00);   //当gate没有用完时，bit4(TMG)设为0

    LCD_WR_REG(0x21);

    LCD_WR_REG(0x29);    //开启显示
}

/******************************************************************************
      函数说明：在指定区域填充颜色
      入口数据：xsta,ysta   起始坐标
               xend,yend   终止坐标
               color       要填充的颜色
      返回值：  无
******************************************************************************/
void LCD_Fill(u16 xsta,u16 ysta,u16 xend,u16 yend,u16 color)
{
    u16 i,j;
    LCD_Address_Set(xsta,ysta,xend-1,yend-1);//设置显示范围
    for(i=ysta;i<yend;i++)
    {
        for(j=xsta;j<xend;j++)
        {
            LCD_WR_DATA16(color);
        }
    }
}

/******************************************************************************
      函数说明：在指定位置画点
      入口数据：x,y 画点坐标
               color 点的颜色
      返回值：  无
******************************************************************************/
void LCD_DrawPoint(u16 x,u16 y,u16 color)
{
    LCD_Address_Set(x,y,x,y);//设置光标位置
    LCD_WR_DATA16(color);
}

void TFT_ShowStart()
{
    LCD_Address_Set(0,0,LCD_W-1,LCD_H-1);

    P_LCD_CS = 0;
}

void TFT_ShowEnd()
{
    P_LCD_CS = 1;
}
