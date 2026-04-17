//<<AICUBE_USER_HEADER_REMARK_BEGIN>>
////////////////////////////////////////
// 在此添加用户文件头说明信息
// 文件名称: spi.h
////////////////////////////////////////
//<<AICUBE_USER_HEADER_REMARK_END>>


#ifndef __SPI_H__
#define __SPI_H__


//<<AICUBE_USER_DEFINE_BEGIN>>
// 在此添加用户宏定义

#define	Pin2		0x04	//IO引脚 Px.2
#define	SPI_CS_1	P9SETB = Pin2
#define	SPI_CS_0	P9CLRB = Pin2

//<<AICUBE_USER_DEFINE_END>>


void SPI_Init(void);

//<<AICUBE_USER_EXTERNAL_DECLARE_BEGIN>>
// 在此添加用户外部函数和外部变量声明
void SPI_WriteByte(u8 dat);
u8 SPI_ReadByte(void);
//<<AICUBE_USER_EXTERNAL_DECLARE_END>>


#endif
