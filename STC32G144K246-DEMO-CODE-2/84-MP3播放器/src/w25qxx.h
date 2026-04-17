/*---------------------------------------------------------
w25qxx.h
----------------------------------------------------------*/
#ifndef __W25Q32_H_
#define __W25Q32_H_


#include "config.h"
#include "SPI.h"


/******************* FLASH相关定义 ************************/
#define SFC_WREN        0x06        //串行Flash命令集
#define SFC_WRDI        0x04
#define SFC_RDSR        0x05
#define SFC_WRSR        0x01
#define SFC_READ        0x03
#define SFC_FASTREAD    0x0B
#define SFC_RDID        0xAB
#define SFC_RDJID        0x9F

#define SFC_PAGEPROG    0x02
#define SFC_RDCR        0xA1
#define SFC_WRCR        0xF1
#define SFC_SECTORER1   0xD7        //PM25LV040 扇区擦除指令
#define SFC_SECTORER2   0x20        //W25Xxx 扇区擦除指令
#define SFC_BLOCKER     0xD8
#define SFC_CHIPER      0xC7

sbit SPI_CE  = P4^0;     
sbit SPI_SO  = P4^2;     
sbit SPI_SI  = P4^1;     
sbit SPI_SCK = P4^3;  

/*---------------------------------------------------------
可调用功能函数
----------------------------------------------------------*/

u32     W25QXX_INIT(void);      //初始化W25QXX, 返回值为 MemorySize, 如果未能识别型号, 则返回 0

u32     W25QXX_Get_MemorySize(void);    //返回 MemorySize

void    W25QXX_Read(u32 addr, u8 *buf, u32 Size);       //读数据,不限长度

void    W25QXX_Write(u32 addr, u8 *buf, u32 Size);      //写数据,不限长度

void    W25QXX_WriteCache(void);    //为了减小内存使用量和提升小批量数据写入效率, 写入使了一级缓存延迟写入, 当所有对W25QXX的操作都完成后, 应调用一次本函数, 使缓存立即写入


void FlashCheckID(void);
void FlashWriteEnable(void);
void FlashSectorErase(u32 addr);
void SPI_DMA_Write_Nbytes(u32 addr, u16 size);
void SPI_DMA_Write_Sector(u32 addr,u8 *buf);
void SPI_DMA_Read2Buffer(u32 addr, u8 *buf, u16 size);
void SPI_DMA_Read_Nbytes(u32 addr, u16 size);

u8 CheckFlashBusy(void);
u32 getFlashSize(u8 isPrint);

#endif



