#include "minimp3.h"
#include <stdio.h>
#include "ai8051u_def.h"
#include <INTRINS.H>

extern const unsigned char song[28684];

#define PWM_PERIOD 1250 // PWM周期

void PWMA_config(void);
void PWMAT_DMA_TRIG(uint16_t xdata *TxBuf, uint16_t num);

int16_t xdata pcm[MINIMP3_MAX_SAMPLES_PER_FRAME];
uint16_t xdata upcm0[1152], upcm1[1152];
uint16_t upcm0Count;
uint16_t upcm1Count;
bit upcmFlag;
bit finishFlag;
uint16_t count;
int nbuf;
bit DMA_PMWA_done = 1;

void Delay10ms(void)
{
	unsigned long edata i;

	_nop_();
	_nop_();
	i = 110590UL;
	while (i)
		i--;
}

void conv_pcm(int16_t *pcm, uint16_t *upcm, uint16_t num)
{
	uint16_t i, tmp;
	for (i = 0; i < num; i++)
	{
		tmp = ((uint16_t)(*pcm++ + 32768) * 1250UL) >> 16;
		*upcm++ = tmp;
		*(upcm++) = 1250 - tmp;
	}
}
void main(void)
{
	static mp3dec_t xdata mp3d;
	mp3dec_frame_info_t info;

	WTST = 0;
	CKCON = 0;
	EAXFR = 1; // XFR enable, 允许访问扩展寄存器

	CLKSEL |= 0x80; // PLL 12倍频，10MHz * 12 = 120MHz

	USBCLK &= ~0x60;
	USBCLK |= 0x40; // PLL时钟源4分频，40MHz / 4 = 10MHz

	USBCLK |= 0x80; // 启动PLL

	Delay10ms();

	CLKDIV = 0x03; // 主时钟3分频，120MHz / 3 = 40MHz

	CLKSEL &= 0xf0;
	CLKSEL |= 0x04; // 主时钟选择PLL输出

	HSCLKDIV = 1;
	TFPU_CLKDIV = 1;
	PWMA_CLKDIV = 1;
	DMAIR = 0x3f;

	P0M1 = 0x00;
	P0M0 = 0xff;
	P1M1 = 0x00;
	P1M0 = 0x00;
	P2M1 = 0x00;
	P2M0 = 0xff;
	P3M1 = 0x00;
	P3M0 = 0x02; //
	P4M1 = 0x00;
	P4M0 = 0x0c; //
	P5M1 = 0x00;
	P5M0 = 0x0f;
	P0DR = 0x00; // 驱动电流，0增强，1一般

	PWMA_config(); // 初始化PWM，120MHz时钟，输出频率96KHz

	EA = 1;
	upcmFlag = 1;
	finishFlag = 1;
	while (1)
	{
		nbuf = 0;
		mp3dec_init(&mp3d);

		do
		{
			while (!upcmFlag)
				;
			upcm0Count = mp3dec_decode_frame(&mp3d, song + nbuf, sizeof(song) - nbuf, pcm, &info);
			nbuf += info.frame_bytes;
			conv_pcm(pcm, upcm0, upcm0Count);

			if (finishFlag)
			{
				PWMAT_DMA_TRIG(upcm0, upcm0Count * 4);
				finishFlag = 0;
				upcmFlag = 0;
			}

			if (nbuf >= (sizeof(song) - 273))
				nbuf = 0;
			while (upcmFlag)
				;
			upcm1Count = mp3dec_decode_frame(&mp3d, song + nbuf, sizeof(song) - nbuf, pcm, &info);
			nbuf += info.frame_bytes;
			conv_pcm(pcm, upcm1, upcm1Count);

			if (nbuf >= (sizeof(song) - 273))
				nbuf = 0;
		} while (info.frame_bytes);

		finishFlag = 1;
	}
}

void WritePWMA(u8 addr, u8 dat)
{
	while (HSPWMA_ADR & 0x80)
		;					  // 等待前一个异步读写完成
	HSPWMA_DAT = dat;		  // 准备需要写入的数据
	HSPWMA_ADR = addr & 0x7f; // 设置间接访问地址,只需要设置原XFR地址的低7位
							  // HSPWMA_ADDR寄存器的最高位写0,表示写数据
}

void PWMA_config(void)
{
	PWMA_PS = 0x55;	   // 选择IO
	HSPWMA_CFG = 0x03; // 使能异步控制模式

	WritePWMA((u8)&PWMA_ENO, 0x00);	  // IO输出禁止
	WritePWMA((u8)&PWMA_IER, 0x00);	  // 禁止中断
	WritePWMA((u8)&PWMA_SR1, 0x00);	  // 清除状态
	WritePWMA((u8)&PWMA_SR2, 0x00);	  // 清除状态
	WritePWMA((u8)&PWMA_CCER1, 0x00); // 捕获/比较使能寄存器1, CCERx.0(CCxE)=0: CCMRx{1:0](CCxS)可写，CCERx.0(CCxE)=1: CCMRx.2(CCxFE) CCMRx.3(CCxPE)可写.
	WritePWMA((u8)&PWMA_CCER2, 0x00); // 捕获/比较使能寄存器2, CCERx.0(CCxE)=0: CCMRx{1:0](CCxS)可写，CCERx.0(CCxE)=1: CCMRx.2(CCxFE) CCMRx.3(CCxPE)可写.

	// 通过异步方式设置PWMA的相关寄存器
	WritePWMA((u8)&PWMA_PSCRH, 0x00); // 预分频寄存器, 分频 Fck_cnt = Fck_psc/(PSCR[15:0}+1), 边沿对齐PWM频率 = SYSclk/((PSCR+1)*(AAR+1)), 中央对齐PWM频率 = SYSclk/((PSCR+1)*(AAR+1)*2).
	WritePWMA((u8)&PWMA_PSCRL, 0x00);
	WritePWMA((u8)&PWMA_DTR, 0);							 // 死区时间配置, n=0~127: DTR= n T,   0x80 ~(0x80+n), n=0~63: DTR=(64+n)*2T,
															 //				0xc0 ~(0xc0+n), n=0~31: DTR=(32+n)*8T,   0xE0 ~(0xE0+n), n=0~31: DTR=(32+n)*16T,
	WritePWMA((u8)&PWMA_ARRH, (u8)((PWM_PERIOD - 1) / 256)); // 自动重装载寄存器,  控制PWM周期
	WritePWMA((u8)&PWMA_ARRL, (u8)((PWM_PERIOD - 1) % 256));
	WritePWMA((u8)&PWMA_CCMR1, 0x68);						  // 通道模式配置, PWM模式1, 预装载允许
	WritePWMA((u8)&PWMA_CCR1H, (u8)((PWM_PERIOD / 2) / 256)); // 比较值, 控制占空比(高电平时钟数)
	WritePWMA((u8)&PWMA_CCR1L, (u8)((PWM_PERIOD / 2) % 256));
	WritePWMA((u8)&PWMA_CCER1, 0xdd);						  // 捕获/比较使能寄存器1
	WritePWMA((u8)&PWMA_CCMR1, 0x68);						  // 通道模式配置, PWM模式1, 预装载允许
	WritePWMA((u8)&PWMA_CCMR2, 0x68);						  // 通道模式配置, PWM模式1, 预装载允许
	WritePWMA((u8)&PWMA_CCR2H, (u8)((PWM_PERIOD / 2) / 256)); // 比较值, 控制占空比(高电平时钟数)
	WritePWMA((u8)&PWMA_CCR2L, (u8)((PWM_PERIOD / 2) % 256));
	WritePWMA((u8)&PWMA_CCMR2, 0x68); // 通道模式配置, PWM模式1, 预装载允许
	WritePWMA((u8)&PWMA_RCR, 0x05);
	WritePWMA((u8)&PWMA_BKR, 0x80); // 主输出使能 相当于总开关
	WritePWMA((u8)&PWMA_CR1, 0x81); // 使能计数器, 允许自动重装载寄存器缓冲, 边沿对齐模式, 向上计数,  bit7=1:写自动重装载寄存器缓冲(本周期不会被打扰), =0:直接写自动重装载寄存器本(周期可能会乱掉)
	WritePWMA((u8)&PWMA_EGR, 0x01); // 产生一次更新事件, 清除计数器和预分频计数器, 装载预分频寄存器的值
	WritePWMA((u8)&PWMA_ENO, 0xff); // 允许IO输出
}

#define DMA_ENPWMAT (1 << 7) // PWMAT_DMA功能使能控制位, bit7, 0:禁止PWMAT DMA功能，  1：允许PWMAT DMA功能。
#define PWMAT_TRIG (1 << 6)	 // PWMAT_DMA触发控制位，    bit6, 0:写0无效，            1：写1开始PWMAT DMA操作。
#define DMA_PWMATIE (1 << 7) // PWMAT_DMA中断使能控制位，bit7, 0:禁止PWMAT DMA中断，     1：允许中断。
#define DMA_PWMATIP (0 << 2) // PWMAT_DMA中断优先级控制位，bit3~bit2, (最低)0~3(最高).
#define DMA_PWMATPTY 2		 // PWMAT_DMA数据总线访问优先级控制位，bit1~bit0, (最低)0~3(最高).

void PWMAT_DMA_TRIG(uint16_t xdata *TxBuf, uint16_t num)
{
	u16 i;

	HSPWMA_CFG |= 0x10;				  // bit4=1, +0x40:使能异步模式下的PWM中断, +0x00:禁止中断.  +0x00:间接寻址的范围为FE80H~FEFFH, +0x10:间接寻址的范围为F900H~F97FH.  +0x02:使能异步控制模式, +0x00:禁止异步控制模式.   +0x01:固定.
	WritePWMA((u8)&PWMA_DBA, 0x0D);	  // DMA传输目标起始地址(offset代码), 0x0d对应的就是PWM1_CCR1H, 请参考“基地址DBA与实际占空比寄存器对应关系表.jpg”
	WritePWMA((u8)&PWMA_DBL, 0x01);	  // DMA传输通道数为2通道(n+1)		DBL=DMA burst length = N+1
	WritePWMA((u8)&PWMA_DER, 0x01);	  // DMA传输数据触发条件为更新请求，即每个PWM周期开始后就触发DMA发送一次
	WritePWMA((u8)&PWMA_DMACR, 0x15); // Bit4(DSKIP)=1:跳过保留字节, Bit3(DDIR)=0:传输方向XRAM到PWMA，BIt2(DMAEN)=1:允许PWMA_DMA， dsize{1:0]=1:每个通道发送字节数为2字节。
	HSPWMA_CFG &= 0xef;				  // bit4=0,  +0x40:使能异步模式下的PWM中断, +0x00:禁止中断.  +0x00:间接寻址的范围为FE80H~FEFFH, +0x10:间接寻址的范围为F900H~F97FH.  +0x02:使能异步控制模式, +0x00:禁止异步控制模式.   +0x01:固定.

	i = (u16)TxBuf;							// 取首地址
	DMA_PWMAT_TXAH = (u8)(i >> 8);			// 发送地址寄存器高字节
	DMA_PWMAT_TXAL = (u8)i;					// 发送地址寄存器低字节
	DMA_PWMAT_AMTH = (u8)((num - 1) / 256); // 设置传输总字节数 = n+1
	DMA_PWMAT_AMT = (u8)((num - 1) % 256);	// 设置传输总字节数 = n+1
	DMA_PWMAT_STA = 0x00;
	DMA_PWMAT_CFG = DMA_PWMATIE | DMA_PWMATIP | DMA_PWMATPTY;

	DMA_PWMAT_CR = DMA_ENPWMAT | PWMAT_TRIG;
}

void PWMAT_DMA_ISR(void) interrupt DMA_PWMAT_VECTOR
{
	DMA_PWMAT_STA = 0; // 清除中断标志
	DMA_PMWA_done = 1;
	if (!finishFlag)
	{
		if (upcmFlag)
		{
			PWMAT_DMA_TRIG(upcm0, upcm0Count * 4);
		}
		else
		{
			PWMAT_DMA_TRIG(upcm1, upcm1Count * 4);
		}
		upcmFlag = !upcmFlag;
	}
}
