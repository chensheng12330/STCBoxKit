//<<AICUBE_USER_HEADER_REMARK_BEGIN>>
////////////////////////////////////////
// 在此添加用户文件头说明信息  
// 文件名称: i2s.c
// 文件描述: 
// 文件版本: V1.0
// 修改记录:
//   1. (2025-08-11) 创建文件
////////////////////////////////////////
//<<AICUBE_USER_HEADER_REMARK_END>>


#include "config.h"


//<<AICUBE_USER_INCLUDE_BEGIN>>
// 在此添加用户头文件包含  
#include "I2S.h"
#include "TLV320AIC23.h"
u16* i2s_buffer;
u16 i2s_buffer_len;
u16 i2s_buffer_index;

volatile u8 pcm_run_flag;
extern volatile u8 isMp3Play;
unsigned int dac;
//<<AICUBE_USER_INCLUDE_END>>


//<<AICUBE_USER_GLOBAL_DEFINE_BEGIN>>
// 在此添加用户全局变量定义、用户宏定义以及函数声明  

 #define SampleRate 16000UL // 定义采样率
 #define MCKOE 1 // I2S主时钟输出控制, 0:禁止I2S主时钟输出, 1:允许I2S主时钟输出
 #define I2S_MCLKDIV (PLL_I2S1 / (8 * 16 * 2 * SampleRate)) // MCLK分频系数, 对于双声道16bit.
 #define I2S_BCLKDIV (PLL_I2S1 / (16 * 2 * SampleRate))	   // BCLK分频系数, 对于双声道16bit.

// //=================== 变量定义 ==============================================
void	SetHeadPhoneVolume(u16 vol)
{
	AIC23_WriteCmd(R_HeadphoneVolume_L, (LinVol_LRS | LinVol_Mute | (vol+47)));	//耳机输出音量
	AIC23_WriteCmd(R_HeadphoneVolume_R, (RinVol_RLS | RinVol_Mute | (vol+47)));

}
//<<AICUBE_USER_GLOBAL_DEFINE_END>>


////////////////////////////////////////
// I2S初始化函数
// 入口参数: 无
// 函数返回: 无
////////////////////////////////////////
void I2S_Init(void)
{
    I2S1_SwitchP6n();                    //选择I2S数据口: BCK(P6.6), MCK(P6.7), DAT(P6.4), LRCK(P6.5)

    I2S1_MasterSendMode();               //设置I2S位主机发送模式
    I2S1_SetMOTOROLAFrame();             //设置I2S帧格式为Motorola格式
    I2S1_ShortFrameSync();               //设置I2S帧同步方式为短帧同步
    I2S1_PhilipsStandard();              //设置I2S标准为飞利浦标准
    I2S1_ClkNormalLow();                 //设置I2S稳态时钟极性为低电平
    I2S1_SetData16Bit();                 //设置I2S数据长度为16Bit
    I2S1_SetChannel16Bit();              //设置I2S通道长度为16Bit
//    I2S1_SetClockDivider(51);            //设置I2S时钟分频
//    I2S1_EnableMCKOutput();              //打开I2S主时钟输出功能
		I2SMCKDIV = I2S_MCLKDIV;				   // I2S时钟分频，I2SMCLK = 主频/2/I2S_CLKDIV/HSCLKDIV/I2SMCKDIV,  或I2SMCLK = PLLCLK/2/I2S_CLKDIV/HSCLKDIV/I2SMCKDIV
		I2SPRH = (MCKOE << 1) + (I2S_BCLKDIV & 1); // 设置I2S_BMCLK分频系数的bit0, 并允许或禁止输出MCLK。
		I2SPRL = I2S_BCLKDIV / 2;				   // 设置I2S_BMCLK分频系数的bit8~bit1

    I2S1_SetIntPriority(0);              //设置中断优先级
    I2S1_EnableTXEInt();                 //使能发送缓冲区空中断

    I2S1_Enable();                       //使能I2S功能
    IP3  |= 0x08;	                    //将I2S中断设置为最高优先级
    IP3H |= 0x08;

    //<<AICUBE_USER_I2S_INITIAL_BEGIN>>
    // 在此添加用户初始化代码  
    i2s_buffer_index = 0;
    i2s_buffer_len = 0;
    i2s_buffer = NULL;
    pcm_run_flag = 0;

    //<<AICUBE_USER_I2S_INITIAL_END>>
}

////////////////////////////////////////
// I2S中断服务程序
// 入口参数: 无
// 函数返回: 无
////////////////////////////////////////
void I2S_ISR(void) interrupt I2S_VECTOR
{
    //<<AICUBE_USER_I2S_ISR_CODE1_BEGIN>>
//     // 在此添加中断函数用户代码  
		static u8 flag;
    if (I2S1_CheckTXEFlag())             //判断I2S发送缓冲区空中断
    {
		if(!pcm_run_flag){
			I2S1_WriteData_16B(0);
		}else{
			if(isMp3Play){
				 flag = !flag;
					if(flag)
					{
							dac = i2s_buffer[i2s_buffer_index];
							I2SDRH = (u8)(dac/256), I2SDRL = (u8)(dac%256);
					}
					else
					{
							I2SDRH = (u8)(dac/256), I2SDRL = (u8)(dac%256);
							if (++i2s_buffer_index >= i2s_buffer_len)
							{
											i2s_buffer_index = 0;
											pcm_run_flag = 0;
							}
					}
			}else{
				//s16le
					(I2SDRH = LOBYTE(i2s_buffer[i2s_buffer_index]), I2SDRL = HIBYTE(i2s_buffer[i2s_buffer_index]));
				//I2S_WriteData_16B(i2s_buffer[i2s_buffer_index]);
				i2s_buffer_index++;
				if (i2s_buffer_index >= i2s_buffer_len)
				{
					i2s_buffer_index = 0;
					pcm_run_flag = 0;
				}
			
			}
			
		}
        
    }

    //<<AICUBE_USER_I2S_ISR_CODE1_END>>
}


//<<AICUBE_USER_FUNCTION_IMPLEMENT_BEGIN>>
// 在此添加用户函数实现代码  
void send_pcm_data(u16* buffer,u16 len){
    i2s_buffer_index = 0;
    i2s_buffer = buffer;
    i2s_buffer_len = len;
    pcm_run_flag = 1;
		//pcm_run_flag = 0;

};


//<<AICUBE_USER_FUNCTION_IMPLEMENT_END>>


