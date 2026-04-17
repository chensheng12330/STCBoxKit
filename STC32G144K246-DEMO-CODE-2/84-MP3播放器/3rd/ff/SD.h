#ifndef _MYSD_H
#define _MYSD_H

#include "config.h"

u8 SD_Init(void);
// 写入单个扇区
u8 SD_WriteSingleBlock(u32 blockAddr, u8 *buffer);
// 读取单个扇区
u8 SD_ReadSingleBlock(u32 blockAddr, u8 *buffer);
// 读取卡容量
u32 SD_ReadCapacity();
u8 SD_IsSDSC(void);
#endif