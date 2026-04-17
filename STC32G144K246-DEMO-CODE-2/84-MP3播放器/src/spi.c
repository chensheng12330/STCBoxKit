//<<AICUBE_USER_HEADER_REMARK_BEGIN>>
////////////////////////////////////////
// 在此添加用户文件头说明信息
// 文件名称: spi.c
// 文件描述: 
// 文件版本: V1.0
// 修改记录:
//   1. (2025-05-07) 创建文件
////////////////////////////////////////
//<<AICUBE_USER_HEADER_REMARK_END>>


#include "config.h"


//<<AICUBE_USER_INCLUDE_BEGIN>>
// 在此添加用户头文件包含
//<<AICUBE_USER_INCLUDE_END>>


//<<AICUBE_USER_GLOBAL_DEFINE_BEGIN>>
// 在此添加用户全局变量定义、用户宏定义以及函数声明
bit B_SPI_Busy; //发送忙标志
bit	SpiTxFlag;
//<<AICUBE_USER_GLOBAL_DEFINE_END>>



////////////////////////////////////////
// SPI中断服务程序
// 入口参数: 无
// 函数返回: 无
////////////////////////////////////////
void SPI_ISR(void) interrupt SPI_VECTOR
{
    //<<AICUBE_USER_SPI_ISR_CODE1_BEGIN>>
    // 在此添加中断函数用户代码
    if (SPI1_CheckFlag())                //判断SPI中断
    {
        B_SPI_Busy = 0;
        SPI1_ClearFlag();                //清除SPI中断标志
    }
    //<<AICUBE_USER_SPI_ISR_CODE1_END>>
}

////////////////////////////////////////
// SPI DMA中断服务程序
// 入口参数: 无
// 函数返回: 无
////////////////////////////////////////
void DMA_SPI_ISR(void) interrupt DMA_SPI_VECTOR
{
    //<<AICUBE_USER_SPI_ISR_CODE2_BEGIN>>
    // 在此添加中断函数用户代码
    if (DMA_SPI1_CheckFlag())            //判断SPI DMA中断
    {
        SpiTxFlag = 0;
        DMA_SPI1_ClearFlag();            //清除SPI DMA中断标志
    }
    //<<AICUBE_USER_SPI_ISR_CODE2_END>>
}

////////////////////////////////////////
// SPI初始化函数
// 入口参数: 无
// 函数返回: 无
////////////////////////////////////////
void SPI_Init(void)
{
    SPI1_SwitchP2n();                    //选择SPI数据口: SS(P2.2), MOSI(P2.3), MISO(P2.4), SCLK(P2.5)

    SPI1_MasterMode();                   //设置SPI为主机模式
    SPI1_IgnoreSS();                     //忽略SS脚
    SPI1_DataMSB();                      //设置SPI数据顺序为MSB (高位在前)
    SPI1_SetMode3();                     //设置SPI工作模式3 (CPOL=1, CPHA=1)
    SPI1_SetClockDivider4();             //设置SPI时钟分频

    HSSPI1_Enable();                     //使能SPI高速模式
    HSSPI1_SetClockDivider(0);           //设置高速SPI时钟分频
    HSSPI1_SetSSSetupTime(3);            //设置SS建立时间
    HSSPI1_SetSSHoldTime(3);             //设置SS保持时间
    HSSPI1_SetSSDeactTime(3);            //设置SS空闲时间

    //SPI_SetIntPriority(0);              //设置中断为最低优先级
    SPI1_EnableInt();                    //使能SPI中断

    SPI1_Enable();                       //使能SPI功能

    DMA_SPI1_ManualSS();                 //关闭SPI DMA自动控制SS功能
    DMA_SPI1_SetAmount(15);              //设置SPI DMA发送/接收字节数
    DMA_SPI1_SetInterval(0);             //设置SPI DMA发送/接收字节间隔时间（系统时钟）
    DMA_SPI1_ClearFIFO();                //清空SPI DMA FIFO缓冲区
    DMA_SPI1_ClearFlag();                //清除SPI DMA中断标志
    DMA_SPI1_EnableTx();                 //使能发送数据
    DMA_SPI1_EnableRx();                 //使能接收数据
    DMA_SPI1_SetBusPriority(0);          //设置总线访问为最低优先级
    DMA_SPI1_SetIntPriority(0);          //设置中断为最低优先级
    //DMA_SPI_EnableInt();                //使能SPI DMA中断
    DMA_SPI1_DisableInt();                
    DMA_SPI1_Enable();                   //使能SPI DMA功能

//  DMA_SPI_MasterTrigger();            //触发SPI主机DMA

    //<<AICUBE_USER_SPI_INITIAL_BEGIN>>
    // 在此添加用户初始化代码
    //HSSPI1_DisableFIFO();
    //<<AICUBE_USER_SPI_INITIAL_END>>
}


//<<AICUBE_USER_FUNCTION_IMPLEMENT_BEGIN>>
// 在此添加用户函数实现代码


//========================================================================
// 函数: void SPI_WriteByte(u8 dat)
// 描述: SPI发送一个字节数据.
// 参数: dat: 要发送的数据.
// 返回: none.
// 版本: V1.0, 2020-09-14
//========================================================================
void SPI_WriteByte(u8 dat)  //SPI发送一个字节数据
{
    if(ESPI)
    {
        B_SPI_Busy = 1;
        SPDAT = dat;
        while(B_SPI_Busy);  //中断模式
    }
    else
    {
        SPDAT = dat;
        while((SPIF)==0);//查询模式
        SPI1_ClearFlag();    //清除SPIF和WCOL标志
    }
}

//========================================================================
// 函数: void SPI_ReadByte(u8 dat)
// 描述: SPI查询模式读取一个字节数据.
// 参数: none.
// 返回: 读取的数据.
// 版本: V1.0, 2020-09-14
//========================================================================
u8 SPI_ReadByte(void)
{
    SPDAT = 0xff;
    if(ESPI)
    {
        B_SPI_Busy = 1;
        while(B_SPI_Busy);  //中断模式
    }
    else
    {
    while((SPIF)==0);//查询模式
        SPI1_ClearFlag();    //清除SPIF和WCOL标志
    }
    return (SPDAT);
}

/*---------------------------------------------------------
SPI_shift
----------------------------------------------------------*/
u8 SPI_shift(u8 dat)
{
	SPDAT = 0xff;
	SPDAT = dat;
    if(ESPI)
    {
				
        B_SPI_Busy = 1;
        while(B_SPI_Busy);  //中断模式
    }
    else
    {
    while((SPIF)==0);//查询模式
        SPI1_ClearFlag();    //清除SPIF和WCOL标志
    }
    return (SPDAT);
		
}

//<<AICUBE_USER_FUNCTION_IMPLEMENT_END>>


