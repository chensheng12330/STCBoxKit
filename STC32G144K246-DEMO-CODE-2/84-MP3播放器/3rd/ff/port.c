//<<AICUBE_USER_HEADER_REMARK_BEGIN>>
////////////////////////////////////////
// 在此添加用户文件头说明信息
// 文件名称: port.c
// 文件描述: 
// 文件版本: V1.0
// 修改记录:
//   1. (2025-04-30) 创建文件
////////////////////////////////////////
//<<AICUBE_USER_HEADER_REMARK_END>>


#include "config.h"


//<<AICUBE_USER_INCLUDE_BEGIN>>
// 在此添加用户头文件包含
#include "user.h"
//<<AICUBE_USER_INCLUDE_END>>


//<<AICUBE_USER_GLOBAL_DEFINE_BEGIN>>
// 在此添加用户全局变量定义、用户宏定义以及函数声明
//<<AICUBE_USER_GLOBAL_DEFINE_END>>



////////////////////////////////////////
// 端口3中断服务程序
// 入口参数: 无
// 函数返回: 无
////////////////////////////////////////
void PORT3_ISR(void) interrupt P3INT_VECTOR
{
    //<<AICUBE_USER_PORT3_ISR_CODE1_BEGIN>>
    // 在此添加中断函数用户代码
    uint8_t intf;

    intf = CheckP3nFlag(BIT_ALL);       //读取中断请求标志
    if(intf & 0x20){
        p35Flag = 1;
    }
    ClearP3nFlag(BIT_ALL);              //清除中断请求标志
    //<<AICUBE_USER_PORT3_ISR_CODE1_END>>
}

////////////////////////////////////////
// 端口4中断服务程序
// 入口参数: 无
// 函数返回: 无
////////////////////////////////////////
void PORT4_ISR(void) interrupt P4INT_VECTOR
{
    //<<AICUBE_USER_PORT4_ISR_CODE1_BEGIN>>
    // 在此添加中断函数用户代码
    uint8_t intf;

    intf = CheckP4nFlag(BIT_ALL);       //读取中断请求标志
    if(intf & 0x80){
        P47Flag = 1;
    }

    ClearP4nFlag(BIT_ALL);              //清除中断请求标志
    //<<AICUBE_USER_PORT4_ISR_CODE1_END>>
}

////////////////////////////////////////
// P3口初始化函数
// 入口参数: 无
// 函数返回: 无
////////////////////////////////////////
void PORT3_Init(void)
{
    SetP3nQuasiMode(0xdc);              //设置P3.7,P3.6,P3.4,P3.3,P3.2为准双向口模式
    SetP3nHighZInputMode(0x23);         //设置P3.5,P3.1,P3.0为高阻输入模式

    EnableP3nPullUp(0x20);              //使能P3.5内部上拉电阻
    DisableP3nPullUp(0xdf);             //关闭P3.7,P3.6,P3.4,P3.3,P3.2,P3.1,P3.0内部上拉电阻
    DisableP3nPullDown(BIT_ALL);        //关闭P3内部下拉电阻
    DisableP3nSchmitt(BIT_ALL);         //使能P3施密特触发
    SetP3nSlewRateNormal(BIT_ALL);      //设置P3一般翻转速度
    SetP3nDrivingNormal(BIT_ALL);       //设置P3一般驱动能力
    SetP3nDigitalInput(BIT_ALL);        //使能P3数字信号输入功能

    SetP3nFallingInt(0x20);             //设置P3.5为下降沿中断

    EnableP3nInt(0x20);                 //使能P3.5口中断

    SetP3IntPriority(0);                //设置中断为最低优先级

    //<<AICUBE_USER_PORT3_INITIAL_BEGIN>>
    // 在此添加用户初始化代码
    //<<AICUBE_USER_PORT3_INITIAL_END>>
}

////////////////////////////////////////
// P4口初始化函数
// 入口参数: 无
// 函数返回: 无
////////////////////////////////////////
void PORT4_Init(void)
{
    SetP4nQuasiMode(0x7f);              //设置P4.6,P4.5,P4.4,P4.3,P4.2,P4.1,P4.0为准双向口模式
    SetP4nHighZInputMode(0x80);         //设置P4.7为高阻输入模式

    EnableP4nPullUp(0x80);              //使能P4.7内部上拉电阻
    DisableP4nPullUp(0x7f);             //关闭P4.6,P4.5,P4.4,P4.3,P4.2,P4.1,P4.0内部上拉电阻
    DisableP4nPullDown(BIT_ALL);        //关闭P4内部下拉电阻
    DisableP4nSchmitt(BIT_ALL);         //使能P4施密特触发
    SetP4nSlewRateNormal(BIT_ALL);      //设置P4一般翻转速度
    SetP4nDrivingNormal(BIT_ALL);       //设置P4一般驱动能力
    SetP4nDigitalInput(BIT_ALL);        //使能P4数字信号输入功能

    SetP4nFallingInt(0x80);             //设置P4.7为下降沿中断

    EnableP4nInt(0x80);                 //使能P4.7口中断

    SetP4IntPriority(0);                //设置中断为最低优先级

    //<<AICUBE_USER_PORT4_INITIAL_BEGIN>>
    // 在此添加用户初始化代码
    //<<AICUBE_USER_PORT4_INITIAL_END>>
}


//<<AICUBE_USER_FUNCTION_IMPLEMENT_BEGIN>>
// 在此添加用户函数实现代码
//<<AICUBE_USER_FUNCTION_IMPLEMENT_END>>


