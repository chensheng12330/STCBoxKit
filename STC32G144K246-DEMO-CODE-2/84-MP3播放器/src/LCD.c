
#include "config.h"
#include "LCD.h"
// #include "BMP.h"

// 向液晶屏写一个8位指令
void Lcd_WriteIndex(u8 Data)
{

    lcd_cs_pin = 0;
    lcd_rs_pin = 0;
    LCD_SPI_WriteData(Data);
    lcd_rs_pin = 1;
    lcd_cs_pin = 1;
}
// 向液晶屏写一个8位数据
void Lcd_WriteData(u8 Data)
{
    unsigned char i = 0;
    lcd_cs_pin = 0;
    LCD_SPI_WriteData(Data);
    lcd_cs_pin = 1;
}
// 向液晶屏写一个16位数据
void LCD_WriteData_16Bit(unsigned int Data)
{
    unsigned char i = 0;
    LCD_SPI_WriteData((u8)(Data >> 8)); // 写入高8位数据
    LCD_SPI_WriteData((u8)Data);        // 写入低8位数据
}

void lcd_reset()
{
    lcd_reset_pin = 1;
    delay_ms(100);
    lcd_reset_pin = 0;
    delay_ms(100);
    lcd_reset_pin = 1;
    delay_ms(120);
}

void TFT_SET_ADD(unsigned int x_start, unsigned int y_start, unsigned int x_end, unsigned int y_end)
{

    if (DIS_DIR == 0 || DIS_DIR == 2)
    {
        Lcd_WriteIndex(0x2a);
        Lcd_WriteData((u8)(x_start>>8));
        Lcd_WriteData((u8)(x_start + TFT_COLUMN_OFFSET));
        Lcd_WriteData((u8)(x_end>>8));
        Lcd_WriteData((u8)(x_end + TFT_COLUMN_OFFSET));

        Lcd_WriteIndex(0x2b);
        Lcd_WriteData((u8)(y_start>>8));
        Lcd_WriteData((u8)(y_start + TFT_LINE_OFFSET));
        Lcd_WriteData((u8)(y_end>>8));
        Lcd_WriteData((u8)(y_end + TFT_LINE_OFFSET));
        Lcd_WriteIndex(0x2c);
    }
    else
    {
        Lcd_WriteIndex(0x2a);
        Lcd_WriteData((u8)(x_start>>8));
        Lcd_WriteData((u8)(x_start + TFT_LINE_OFFSET));
        Lcd_WriteData((u8)(x_end>>8));
        Lcd_WriteData((u8)(x_end + TFT_LINE_OFFSET));

        Lcd_WriteIndex(0x2b);
        Lcd_WriteData((u8)(y_start>>8));
        Lcd_WriteData((u8)(y_start + TFT_COLUMN_OFFSET));
        Lcd_WriteData((u8)(y_end>>8));
        Lcd_WriteData((u8)(y_end + TFT_COLUMN_OFFSET));
        Lcd_WriteIndex(0x2c);
    }
}
void TFT_Clear(unsigned int back_c) // 清除液晶数据，刷黑
{
    unsigned int ROW = 0, column = 0;
    TFT_SET_ADD(0x0000, 0x0000, TFT_COLUMN_NUMBER - 1, TFT_LINE_NUMBER - 1);
    for (ROW = 0; ROW < TFT_LINE_NUMBER; ROW++) // ROW loop
    {
        for (column = 0; column < TFT_COLUMN_NUMBER; column++) // column loop
        {
            TFT_SEND_DATA((u8)(back_c >> 8));
            TFT_SEND_DATA((u8)(back_c));
        }
    }
}

//////////////////////////////////////////////////////////////////////////////////////////////
// 液晶屏初始化 for S6D02A1
void lcd_initial_160_80()
{

    lcd_reset(); // Reset before LCD Init.

    Lcd_WriteIndex(0x01); // Sleep exit
    delay_ms(150);
    // LCD Init For 1.44Inch LCD Panel with ST7735R.
    Lcd_WriteIndex(0x11); // Sleep exit
    delay_ms(120);

    Lcd_WriteIndex(0x21); // normal : 0x20;  inverse color: 0x21;

    Lcd_WriteIndex(0xB1);
    Lcd_WriteData(0x05);
    Lcd_WriteData(0x3A);
    Lcd_WriteData(0x3A);

    Lcd_WriteIndex(0xB2);
    Lcd_WriteData(0x05);
    Lcd_WriteData(0x3A);
    Lcd_WriteData(0x3A);

    Lcd_WriteIndex(0xB3);
    Lcd_WriteData(0x05);
    Lcd_WriteData(0x3A);
    Lcd_WriteData(0x3A);
    Lcd_WriteData(0x05);
    Lcd_WriteData(0x3A);
    Lcd_WriteData(0x3A);

    Lcd_WriteIndex(0xB4);
    Lcd_WriteData(0x03);

    Lcd_WriteIndex(0xC0);
    Lcd_WriteData(0x62);
    Lcd_WriteData(0x02);
    Lcd_WriteData(0x04);

    Lcd_WriteIndex(0xC1);
    Lcd_WriteData(0xC0);

    Lcd_WriteIndex(0xC2);
    Lcd_WriteData(0x0D);
    Lcd_WriteData(0x00);

    Lcd_WriteIndex(0xC3);
    Lcd_WriteData(0x8D);
    Lcd_WriteData(0x6A);

    Lcd_WriteIndex(0xC4);
    Lcd_WriteData(0x8D);
    Lcd_WriteData(0xEE);

    Lcd_WriteIndex(0xC5); /*VCOM*/
    Lcd_WriteData(0x0E);

    Lcd_WriteIndex(0xE0);
    Lcd_WriteData(0x10);
    Lcd_WriteData(0x0E);
    Lcd_WriteData(0x02);
    Lcd_WriteData(0x03);
    Lcd_WriteData(0x0E);
    Lcd_WriteData(0x07);
    Lcd_WriteData(0x02);
    Lcd_WriteData(0x07);
    Lcd_WriteData(0x0A);
    Lcd_WriteData(0x12);
    Lcd_WriteData(0x27);
    Lcd_WriteData(0x37);
    Lcd_WriteData(0x00);
    Lcd_WriteData(0x0D);
    Lcd_WriteData(0x0E);
    Lcd_WriteData(0x10);

    Lcd_WriteIndex(0xE1);
    Lcd_WriteData(0x10);
    Lcd_WriteData(0x0E);
    Lcd_WriteData(0x03);
    Lcd_WriteData(0x03);
    Lcd_WriteData(0x0F);
    Lcd_WriteData(0x06);
    Lcd_WriteData(0x02);
    Lcd_WriteData(0x08);
    Lcd_WriteData(0x0A);
    Lcd_WriteData(0x13);
    Lcd_WriteData(0x26);
    Lcd_WriteData(0x36);
    Lcd_WriteData(0x00);
    Lcd_WriteData(0x0D);
    Lcd_WriteData(0x0E);
    Lcd_WriteData(0x10);

    Lcd_WriteIndex(0x3A);
    Lcd_WriteData(0x05);

    Lcd_WriteIndex(0x36);
    // Lcd_WriteData(0xC8); //竖屏
    // Lcd_WriteData(0x78);  // 90度旋转
    // Lcd_WriteData(0x88);  // 上下颠倒的竖屏

    // Lcd_WriteData(0xA8);//横屏

#if (DIS_DIR == 0) // 正常竖显
    TFT_SEND_DATA(0xC8);
#elif (DIS_DIR == 1) // 旋转90度显示
    TFT_SEND_DATA(0x78);
#elif (DIS_DIR == 2) // 旋转180度显示
    TFT_SEND_DATA(0x88);
#elif (DIS_DIR == 3) // 旋转270度显示
    TFT_SEND_DATA(0xA8);
#endif

    Lcd_WriteIndex(0x29);
}

void dsp_single_colour(int color)
{
    u8 i, j;
    TFT_SET_ADD(0, 0, 80 - 1, 160 - 1);
    for (i = 0; i < 160; i++)
        for (j = 0; j < 80; j++)
            LCD_WriteData_16Bit(color);
}

// 取模方式 水平扫描 从左到右 低位在前
void showimagePart(const unsigned char *p) // 局部刷新
{
    int i, j, k;
    unsigned char picH, picL;
    // dsp_single_colour(WHITE); //清屏

    for (k = 0; k < 1; k++)
    {
        for (j = 0; j < 1; j++)
        {
            TFT_SET_ADD(56 * j + 10, 41 * k + 40, 56 * j + 10 + 55, 41 * k + 40 + 40); // 坐标设置
            for (i = 0; i < 56 * 41; i++)
            {
                picH = *(p + i * 2); // 数据高位在前
                picL = *(p + i * 2 + 1);
                LCD_WriteData_16Bit(picH << 8 | picL);
            }
        }
    }
}

extern bit qspiDmaFlag;
// 取模方式 水平扫描 从左到右 高位在前
void showimagePartDMA(const unsigned char xdata *p) // 局部刷新
{

    TFT_SET_ADD(10, 40, 10 + 55, 40 + 40); // 坐标设置

    lcd_cs_pin = 0;
    qspiDmaFlag = 0;
    DMA_SPI_SetAmount(56 * 41 * 2 - 1);
    DMA_SPI_SetTxAddress(p);
    HSSPI_EnableFIFO();
    DMA_SPI_MasterTrigger();
    while (qspiDmaFlag == 0)
        ;
}
void showimageFullDMA(const unsigned char xdata *p)
{

    // TFT_SET_ADD(0,0,79,159); //坐标设置
    TFT_SET_ADD(0, 0, 79, 159); // 坐标设置
    lcd_cs_pin = 0;
    qspiDmaFlag = 0;
    DMA_SPI_SetAmount(80 * 160 * 2 - 1);
    DMA_SPI_SetTxAddress(p);
    HSSPI_EnableFIFO();
    DMA_SPI_MasterTrigger();
    while (qspiDmaFlag == 0)
        ;
}
void showimageFull(const unsigned char *p) // 显示80*160
{
    unsigned int ROW = 0, column = 0;
		unsigned char *pix = p;
    TFT_SET_ADD(0x0000, 0x0000, TFT_COLUMN_NUMBER - 1, TFT_LINE_NUMBER - 1);
    for (ROW = 0; ROW < TFT_LINE_NUMBER; ROW++) // ROW loop
    {
        for (column = 0; column < TFT_COLUMN_NUMBER; column++) // column loop
        {
            TFT_SEND_DATA((u8)(*p++));
            TFT_SEND_DATA((u8)(*p++));
        }
    }
		printf("showimageFull end\n");
}

void lcd_initial()
{
    //lcd_initial_160_80();
    // lcd_initial_160_160_071();
    // lcd_initial_240_135_114();
    // lcd_initial_240_240();
    // lcd_initial_240_240_128();
    // lcd_initial_280_240();
    // lcd_initial_284_76_0225();
    // lcd_initial_320_170();
    // lcd_initial_320_172();
    // lcd_initial_320_240();
    // lcd_initial_320_240_020();
    // lcd_initial_480_320_035();

    TFT_INIT_FUN();
}