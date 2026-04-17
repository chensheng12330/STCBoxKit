#ifndef __LCD_H
#define __LCD_H
#include "config.h"

void LCD_SPI_WriteData(u8 Data);
void Lcd_WriteIndex(u8 Data);
void Lcd_WriteData(u8 Data);
void LCD_WriteData_16Bit(unsigned int Data);
void Reset();
void lcd_initial();
void Lcd_SetRegion(unsigned int x_start,unsigned int y_start,unsigned int x_end,unsigned int y_end);
void dsp_single_colour(int color);
void showimagePart(const unsigned char *p);
void showimageFull(const unsigned char *p);

void showimagePartDMA(const unsigned char xdata *p);
void showimageFullDMA(const unsigned char xdata *p);

//--------- 定义常用颜色 -------------------
#define RED  	0xf800
#define GREEN	0x07e0
#define BLUE 	0x001f
#define WHITE	0xffff
#define BLACK	0x0000
#define YELLOW  0xFFE0
#define GRAY0   0xEF7D   
#define GRAY1   0x8410      	
#define GRAY2   0x4208   

//0.96 160*80 ST7735S
#define TFT_COLUMN_NUMBER 160
#define TFT_LINE_NUMBER 80
#define DMA_AMT_LEN (25600UL) // *1
#define DIS_DIR 1
#define TFT_COLUMN_OFFSET 26
#define TFT_LINE_OFFSET 1
#define PIC_START_INDEX 0
#define TFT_INIT_FUN() lcd_initial_160_80();


#define IMG_SIZE (2UL * TFT_COLUMN_NUMBER * TFT_LINE_NUMBER)

#define DMA_CNT (IMG_SIZE / DMA_AMT_LEN)
#ifndef TFT_COLUMN_OFFSET
#define TFT_COLUMN_OFFSET 0
#endif
#ifndef TFT_LINE_OFFSET
#define TFT_LINE_OFFSET 0
#endif
#ifndef PIC_START_INDEX
#define PIC_START_INDEX 0
#endif

#define LCD_RES_Clr() lcd_reset_pin = 0;
#define LCD_RES_Set() lcd_reset_pin = 1;
#define LCD_WR_REG(x) Lcd_WriteIndex(x)
#define LCD_WR_DATA8(x) Lcd_WriteData(x)
#define LCD_WR_DATA16(x) LCD_WriteData_16Bit(x)
#define SPI_SCK_1 lcd_scl_pin = 1;
#define SPI_SCK_0 lcd_scl_pin = 0;
#define SPI_RST_0 lcd_reset_pin = 0;
#define SPI_RST_1 lcd_reset_pin = 1;
#define SPI_CS_0 lcd_cs_pin = 0;
#define SPI_CS_1 lcd_cs_pin = 1;
#define SPI_SCL_1 lcd_scl_pin = 1;
#define SPI_SCL_0 lcd_scl_pin = 0;
#define SPI_RES_0 lcd_reset_pin = 0;
#define SPI_RES_1 lcd_reset_pin = 1;

#define TFT_CS_0 lcd_cs_pin = 0;
#define TFT_CS_1 lcd_cs_pin = 1;
#define TFT_RST_0 lcd_reset_pin = 0;
#define TFT_RST_1 lcd_reset_pin = 1;
#define TFT_SEND_CMD(x) Lcd_WriteIndex(x)
#define TFT_SEND_DATA(x) Lcd_WriteData(x)
#define Delay_ms(x) delay_ms(x)
extern void TFT_SET_ADD(unsigned  int X,unsigned int Y,unsigned  int X_END,unsigned int Y_END);

extern void TFT_Clear(unsigned int back_c);
#endif