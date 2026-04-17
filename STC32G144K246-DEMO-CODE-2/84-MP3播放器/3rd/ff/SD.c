#include "SD.h"
#include "config.h"
#include "spi.h"

// 命令响应超时时间
#define SD_CMD_TIMEOUT 60000
u8 sendCmd41(void);
u8 sdRspBuffer[32];
u8 isSDSCCard = 0;
u32 sdCardByteSize = 0;
// 发送SD卡命令
u8 SD_SendCommand(u8 cmd, u32 arg)
{
	u8 i, response;
	

	// 发送命令头
	SPI_WriteByte(0x40 | cmd);
	// 发送命令参数
	SPI_WriteByte((u8)(arg >> 24));
	SPI_WriteByte((u8)(arg >> 16));
	SPI_WriteByte((u8)(arg >> 8));
	SPI_WriteByte((u8)arg);
	// 发送CRC（这里简单用0xFF）
	if (cmd == 0)
	{
		SPI_WriteByte(0x95); // CMD0的CRC
	}
	else if (cmd == 8)
	{
		SPI_WriteByte(0x87); // CMD8的CRC
	}
	else
	{
		SPI_WriteByte(0xFF);
	}
	for (i = 0; i < sizeof(sdRspBuffer); i++)
	{
		sdRspBuffer[i] = SPI_ReadByte();
	}
	i = 0;
	// 等待响应

	do
	{
		response = sdRspBuffer[i];
		i++;
	} while ((response & 0x80) == 0x80 && i < sizeof(sdRspBuffer));

	if (cmd == 8 || cmd == 9 )//|| cmd == 41
	{
//		printf("SD_SendCommand:%u\n",cmd);
//		for (i = 0; i < 32; i++)
//		{
//			printf("%02X ",sdRspBuffer[i]);
//		}
//		printf("\n");
	}
	return response;
}

// 初始化SD卡
u8 _SD_Init(void)
{
	u8 i, response;
	u32 retry;
	u8 printDebugInfo;
	printDebugInfo = 0;
	
	// 发送至少74个时钟周期的空闲信号
	if(printDebugInfo) printf("开始发送至少74个时钟周期的空闲信号...\n");
	SPI_CS_1;
	P26 = 1;
	for (i = 0; i < 10; i++)
	{
		SPI_WriteByte(0xFF);
	}
	SPI_CS_0;
	P26 = 0;
	if(printDebugInfo) printf("空闲信号发送完成。\n");

	// 发送CMD0，进入空闲状态
	if(printDebugInfo) printf("发送CMD0，尝试让SD卡进入空闲状态...\n");
	retry = 0;
	do
	{
		response = SD_SendCommand(0, 0);
		retry++;
		if (retry > SD_CMD_TIMEOUT)
		{
			if(printDebugInfo) printf("发送CMD0超时，初始化失败。\n");
			return 0xFF; // 超时
		}
	} while (response != 0x01);
	if(printDebugInfo) printf("SD卡已成功进入空闲状态，CMD0响应：0x%02X\n", response);

	// 发送CMD8，检查是否支持2.0协议
	if(printDebugInfo) printf("发送CMD8，检查SD卡是否支持2.0协议...\n");
	response = SD_SendCommand(8, 0x1AA);
	if (response == 0x01)
	{
		if(printDebugInfo) printf("SD卡支持2.0协议，CMD8响应：0x%02X\n", response);
		//  读取4字节的响应
		if(printDebugInfo) printf("读取CMD8的4字节响应...\n");
		for (i = 0; i < 4; i++)
		{
			SPI_ReadByte();
		}
		if(printDebugInfo) printf("CMD8的4字节响应读取完成。\n");

		// 发送ACMD41，激活卡并检查是否为SDHC/SDXC
		sendCmd41();

		// 发送CMD58，读取OCR寄存器
		if(printDebugInfo) printf("发送CMD58，读取OCR寄存器...\n");
		response = SD_SendCommand(58, 0);
		if (response == 0x00)
		{
			// 读取4字节的OCR寄存器并据此判断卡类型（CCS位）
			u8 ocr[4];
			if(printDebugInfo) printf("成功发送CMD58，开始读取OCR寄存器的4字节...\n");
			// //  读取4字节的OCR寄存器
			// for (i = 0; i < 4; i++)
			// {
			// 	SPI_ReadByte();
			// }
			for (i = 0; i < 4; i++)
			{
				ocr[i] = SPI_ReadByte();
			}
			// OCR[31:24]=ocr[0]，CCS在bit30 -> ocr[0] bit6
			if (ocr[0] & 0x40)
			{
				isSDSCCard = 0; // SDHC/SDXC（块地址）
			}
			else
			{
				isSDSCCard = 1; // SDSC（字节地址）
			}
			if(printDebugInfo) printf("OCR寄存器的4字节读取完成。\n");
		}
		else
		{
			if(printDebugInfo) printf("发送CMD58失败，响应：0x%02X\n", response);
		}
	}
	else
	{
		isSDSCCard = 1;
		if(printDebugInfo) printf("SD卡不支持2.0协议，可能是旧版SDSC卡，CMD8响应：0x%02X\n", response);
		//  旧版SD卡（SDSC）
		if(printDebugInfo) printf("对于旧版SDSC卡，发送ACMD41（先发送CMD55）激活卡...\n");
		retry = 0;
		do
		{
			SD_SendCommand(55, 0);
			response = SD_SendCommand(41, 0);
			retry++;
			if (retry > SD_CMD_TIMEOUT)
			{
				if(printDebugInfo) printf("发送ACMD41超时，初始化失败。\n");
				return 0xFF; // 超时
			}
		} while (response != 0x00);
		if(printDebugInfo) printf("旧版SDSC卡已激活，ACMD41响应：0x%02X\n", response);
	}
	sdCardByteSize = SD_ReadCapacity();
	if(!sdCardByteSize){
		return 0xFF;
	}
	// 关键修复：SDSC 卡设置块长度为 512 字节
    if (isSDSCCard)
    {
        response = SD_SendCommand(16, 512); // CMD16: SET_BLOCKLEN = 512
        if (response != 0x00)
        {
			printf("卡设置块长度为512字节失败，响应：0x%02X\n", response);
            return 0xFF; // 未能设置块长，后续按512扇区的读写会失败
        }else{
			sdCardByteSize = SD_ReadCapacity();
			if(!sdCardByteSize){
				return 0xFF;
			}
		}
    }
	printf("SD卡初始化成功。\n");
	return 0; // 初始化成功
}
u8 sendCmd41(void)
{
	u8 response;
	u32 retry;
	u8 printDebugInfo;
	if(isSDSCCard){
		return 0;
	}
	printDebugInfo = 0;
	// 发送ACMD41，激活卡并检查是否为SDHC/SDXC
	if(printDebugInfo) printf("发送ACMD41（先发送CMD55），激活卡并检查是否为SDHC/SDXC...\n");
	retry = 0;
	do
	{
		SD_SendCommand(55, 0);
		response = SD_SendCommand(41, 0x40000000);
		retry++;
		if (retry > SD_CMD_TIMEOUT)
		{
			if(printDebugInfo) printf("发送ACMD41超时，初始化失败。\n");
			return 0xFF; // 超时
		}
	} while (response != 0x00);
	if(printDebugInfo) printf("SD卡已激活，ACMD41响应：0x%02X\n", response);

	return 0; // 初始化成功
}
// 写入单个扇区
u8 SD_WriteSingleBlock(u32 blockAddr, u8 *buffer)
{
	u8 response;
	u32 i;
	u32 arg = isSDSCCard ? (blockAddr * 512u) : blockAddr;

	//sendCmd41();
	// 发送CMD24，写入单个块
	response = SD_SendCommand(24, arg);
	if (response != 0x00)
	{
		return response;
	}

	// 发送数据起始令牌
	SPI_WriteByte(0xFE);

	// 写入512字节的数据
	for (i = 0; i < 512; i++)
	{
		SPI_WriteByte(buffer[i]);
	}

	// 发送2字节的CRC（简单用0xFF）
	SPI_WriteByte(0xFF);
	SPI_WriteByte(0xFF);

	// 读取数据响应
	response = SPI_ReadByte();
	if ((response & 0x1F) != 0x05)
	{
		return response;
	}
	i = 10000;
	// 等待写入完成
	do
	{
		response = SPI_ReadByte();
	} while (response == 0x00 && i--);

	return 0; // 写入成功
}

// 读取单个扇区
u8 SD_ReadSingleBlock(u32 blockAddr, u8 *buffer)
{
	u8 response;
	u32 i;
	u32 retry = 0;
	u32 arg = isSDSCCard ? (blockAddr * 512u) : blockAddr;
	
	// 发送CMD17，读取单个块
	response = SD_SendCommand(17, arg);
	if (response != 0x00)
	{
		return response;
	}

	// 等待数据起始令牌
	do
	{
		response = SPI_ReadByte();
		retry++;
		if (retry > SD_CMD_TIMEOUT)
		{
			return 0xFF; // 超时
		}
	} while (response != 0xFE);

	// 读取512字节的数据
	for (i = 0; i < 512; i++)
	{
		buffer[i] = SPI_ReadByte();
	}

	// 读取2字节的CRC（忽略）
	SPI_ReadByte();
	SPI_ReadByte();
	i = 10000;
	do
	{
		response = SPI_ReadByte();
	} while (response == 0x00 && i--);
	return 0; // 读取成功
}

// 读取SD卡容量
u32 SD_ReadCapacity()
{
	u8 response, i;
	u8* csd;
	u32 capacity;
	u32 c_size;
	u32 c_size_mult;
	u32 read_bl_len;

	// 发送CMD9，读取CSD寄存器
	response = SD_SendCommand(9, 0);
	if (response != 0x00)
	{
		return 0;
	}
	for (i = 0; i < sizeof(sdRspBuffer); i++)
	{
		if(sdRspBuffer[i] == 0xFE){
			i+=1;
			break;
		}
	}
	if((i+16) > sizeof(sdRspBuffer)){
		return 0;
	}
	csd = &sdRspBuffer[i];

	// CSD结构版本判断：bit[127:126]，即 csd[0] >> 6
	if ((csd[0] >> 6) == 0x01)
	{
		// CSD v2.0（SDHC/SDXC）
		isSDSCCard = 0;
		// c_size: 22位，位于 csd[7]低6位、csd[8]全部、csd[9]全部
		c_size = ((u32)(csd[7] & 0x3F) << 16) | ((u32)csd[8] << 8) | csd[9];
		if(c_size>8191){
			printf("c_size:%lu,按4GB卡处理.\n",c_size);
			c_size = 8190;
		}
		capacity = (c_size + 1u) * 512u * 1024u; // bytes
		//printf("SDHC/SDXC卡容量：%lu 字节,c_size:%lu\n", capacity,c_size);
	}
	else
	{
		// CSD v1.x（SDSC）
		isSDSCCard = 1;
		c_size_mult = ((u32)(csd[9] & 0x03) << 1) | ((u32)(csd[10] & 0x80) >> 7);
		read_bl_len = csd[5] & 0x0F;
		c_size = ((u32)(csd[6] & 0x03) << 10) | ((u32)csd[7] << 2) | ((u32)(csd[8] & 0xC0) >> 6);
		capacity = (c_size + 1u) * (1u << (c_size_mult + 2)) * (1u << read_bl_len); // bytes
		printf("SDSC卡容量：%lu 字节,c_size:%lu,read_bl_len:%lu,c_size_mult:%lu\n", capacity,c_size,read_bl_len,c_size_mult);
	}
	
	return capacity;
}

u8 SD_IsSDSC(void)
{
	return isSDSCCard;
}

u8 SD_Init(void){
	u8 ret;
	u8 tempSPIDIV;
	SPI_Init();
	SPI1_SwitchP2n();
    CLR_REG_BIT(HSSPI_CFG2, HSSPICFG2_IOSW_MSK);
	tempSPIDIV = SPI_CLKDIV;
	SPI_CLKDIV = 150;
	ret = _SD_Init();
	SPI_CLKDIV = tempSPIDIV;
	return ret;
}