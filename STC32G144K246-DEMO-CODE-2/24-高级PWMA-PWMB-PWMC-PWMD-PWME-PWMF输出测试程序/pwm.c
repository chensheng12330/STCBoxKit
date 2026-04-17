/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/* --- BBS: www.STCAIMCU.com  -----------------------------------------*/
/*---------------------------------------------------------------------*/

#include "pwm.h"

//==========================================================================
void PWMA_Init(void)
{
    PWMA_CCER1 = 0x00;  //写 CCMRx 前必须先清零 CCxE 关闭通道
    PWMA_CCER2 = 0x00;
    PWMA_CCMR1 = 0x60;  //通道模式配置
    PWMA_CCMR2 = 0x60;
    PWMA_CCMR3 = 0x60;
    PWMA_CCMR4 = 0x60;
    PWMA_CCER1 = 0x55;  //配置通道输出使能和极性
    PWMA_CCER2 = 0x55;

    PWMA_ARRH = 0x00;   //设置周期时间
    PWMA_ARRL = 0xff;

    PWMA_CCR1H = 0x00;  //设置占空比时间
    PWMA_CCR1L = 0x7f;
    PWMA_CCR2H = 0x00;  //设置占空比时间
    PWMA_CCR2L = 0x7f;
    PWMA_CCR3H = 0x00;  //设置占空比时间
    PWMA_CCR3L = 0x7f;
    PWMA_CCR4H = 0x00;  //设置占空比时间
    PWMA_CCR4L = 0x7f;
    
    PWMA_DTR = 0x40;    //设置死区时间
    PWMA_PSCRH = 0;     //设置预分频器
    PWMA_PSCRL = 1;     //设置预分频器

    PWMA_ENO = 0x00;
    PWMA_ENO |= ENO1P;  //使能输出
    PWMA_ENO |= ENO1N;  //使能输出
    PWMA_ENO |= ENO2P;  //使能输出
    PWMA_ENO |= ENO2N;  //使能输出
    PWMA_ENO |= ENO3P;  //使能输出
    PWMA_ENO |= ENO3N;  //使能输出
    PWMA_ENO |= ENO4P;  //使能输出
    PWMA_ENO |= ENO4N;  //使能输出

    PWMA_PS = 0x00;     //高级 PWM 通道输出脚选择位
    PWMA_PS |= PWMA1_3; //选择 PWMA1 通道   P6
    PWMA_PS |= PWMA2_3; //选择 PWMA2 通道
    PWMA_PS |= PWMA3_3; //选择 PWMA3 通道
    PWMA_PS |= PWMA4_3; //选择 PWMA4 通道

    PWMA_BKR = 0x80;    //使能主输出
    PWMA_CR1 |= 0x01;   //开始计时
}

void PWMB_Init(void)
{
    PWMB_CCER1 = 0x00;  //写 CCMRx 前必须先清零 CCxE 关闭通道
    PWMB_CCER2 = 0x00;
    PWMB_CCMR1 = 0x60;  //通道模式配置
    PWMB_CCMR2 = 0x60;
    PWMB_CCMR3 = 0x60;
    PWMB_CCMR4 = 0x60;
    PWMB_CCER1 = 0x33;  //配置通道输出使能和极性
    PWMB_CCER2 = 0x33;

    PWMB_ARRH = 0x00;   //设置周期时间
    PWMB_ARRL = 0xff;

    PWMB_CCR5H = 0x00;  //设置占空比时间
    PWMB_CCR5L = 0x7f;
    PWMB_CCR6H = 0x00;  //设置占空比时间
    PWMB_CCR6L = 0x7f;
    PWMB_CCR7H = 0x00;  //设置占空比时间
    PWMB_CCR7L = 0x7f;
    PWMB_CCR8H = 0x00;  //设置占空比时间
    PWMB_CCR8L = 0x7f;
    
    PWMB_PSCRH = 0;     //设置预分频器
    PWMB_PSCRL = 1;     //设置预分频器

    PWMB_ENO = 0x00;
    PWMB_ENO |= ENO5P;  //使能输出
    PWMB_ENO |= ENO6P;  //使能输出
    PWMB_ENO |= ENO7P;  //使能输出
    PWMB_ENO |= ENO8P;  //使能输出

    PWMB_PS = 0x00;     //高级 PWM 通道输出脚选择位
    PWMB_PS |= PWMB5_3; //选择 PWMB5 通道   P00~P03
    PWMB_PS |= PWMB6_3; //选择 PWMB6 通道
    PWMB_PS |= PWMB7_3; //选择 PWMB7 通道
    PWMB_PS |= PWMB8_3; //选择 PWMB8 通道

    PWMB_BKR = 0x80;    //使能主输出
    PWMB_CR1 |= 0x01;   //开始计时
}

void PWMC_Init(void)
{
    PWMC_CCER1 = 0x00;  //写 CCMRx 前必须先清零 CCxE 关闭通道
    PWMC_CCER2 = 0x00;
    PWMC_CCMR1 = 0x60;  //通道模式配置
    PWMC_CCMR2 = 0x60;
    PWMC_CCMR3 = 0x60;
    PWMC_CCMR4 = 0x60;
    PWMC_CCER1 = 0x55;  //配置通道输出使能和极性
    PWMC_CCER2 = 0x55;

    PWMC_ARRH = 0x00;   //设置周期时间
    PWMC_ARRL = 0xff;

    PWMC_CCR1H = 0x00;  //设置占空比时间
    PWMC_CCR1L = 0x7f;
    PWMC_CCR2H = 0x00;  //设置占空比时间
    PWMC_CCR2L = 0x7f;
    PWMC_CCR3H = 0x00;  //设置占空比时间
    PWMC_CCR3L = 0x7f;
    PWMC_CCR4H = 0x00;  //设置占空比时间
    PWMC_CCR4L = 0x7f;
    
    PWMC_DTR = 0x40;    //设置死区时间
    PWMC_PSCRH = 0;     //设置预分频器
    PWMC_PSCRL = 1;     //设置预分频器

    PWMC_ENO = 0x00;
    PWMC_ENO |= ENO1P;  //使能输出
    PWMC_ENO |= ENO1N;  //使能输出
    PWMC_ENO |= ENO2P;  //使能输出
    PWMC_ENO |= ENO2N;  //使能输出
    PWMC_ENO |= ENO3P;  //使能输出
    PWMC_ENO |= ENO3N;  //使能输出
    PWMC_ENO |= ENO4P;  //使能输出
    PWMC_ENO |= ENO4N;  //使能输出

    PWMC_PS = 0x00;     //高级 PWM 通道输出脚选择位
    PWMC_PS |= PWMC1_2; //选择 PWMC1 通道   P8
    PWMC_PS |= PWMC2_2; //选择 PWMC2 通道
    PWMC_PS |= PWMC3_2; //选择 PWMC3 通道
    PWMC_PS |= PWMC4_2; //选择 PWMC4 通道

    PWMC_BKR = 0x80;    //使能主输出
    PWMC_CR1 |= 0x01;   //开始计时
}

void PWMD_Init(void)
{
    PWMD_CCER1 = 0x00;  //写 CCMRx 前必须先清零 CCxE 关闭通道
    PWMD_CCER2 = 0x00;
    PWMD_CCMR1 = 0x60;  //通道模式配置
    PWMD_CCMR2 = 0x60;
    PWMD_CCMR3 = 0x60;
    PWMD_CCMR4 = 0x60;
    PWMD_CCER1 = 0x33;  //配置通道输出使能和极性
    PWMD_CCER2 = 0x33;

    PWMD_ARRH = 0x00;   //设置周期时间
    PWMD_ARRL = 0xff;

    PWMD_CCR5H = 0x00;  //设置占空比时间
    PWMD_CCR5L = 0x7f;
    PWMD_CCR6H = 0x00;  //设置占空比时间
    PWMD_CCR6L = 0x7f;
    PWMD_CCR7H = 0x00;  //设置占空比时间
    PWMD_CCR7L = 0x7f;
    PWMD_CCR8H = 0x00;  //设置占空比时间
    PWMD_CCR8L = 0x7f;
    
    PWMD_PSCRH = 0;     //设置预分频器
    PWMD_PSCRL = 1;     //设置预分频器

    PWMD_ENO = 0x00;
    PWMD_ENO |= ENO5P;  //使能输出
    PWMD_ENO |= ENO6P;  //使能输出
    PWMD_ENO |= ENO7P;  //使能输出
    PWMD_ENO |= ENO8P;  //使能输出

    PWMD_PS = 0x00;     //高级 PWM 通道输出脚选择位
    PWMD_PS |= PWMD5_4; //选择 PWMD5 通道   PB4~PB7
    PWMD_PS |= PWMD6_4; //选择 PWMD6 通道
    PWMD_PS |= PWMD7_4; //选择 PWMD7 通道
    PWMD_PS |= PWMD8_4; //选择 PWMD8 通道

    PWMD_BKR = 0x80;    //使能主输出
    PWMD_CR1 |= 0x01;   //开始计时
}

void PWME_Init(void)
{
    PWME_CCER1 = 0x00;  //写 CCMRx 前必须先清零 CCxE 关闭通道
    PWME_CCER2 = 0x00;
    PWME_CCMR1 = 0x60;  //通道模式配置
    PWME_CCMR2 = 0x60;
    PWME_CCMR3 = 0x60;
    PWME_CCMR4 = 0x60;
    PWME_CCER1 = 0x55;  //配置通道输出使能和极性
    PWME_CCER2 = 0x55;

    PWME_ARRH = 0x00;   //设置周期时间
    PWME_ARRL = 0xff;

    PWME_CCR1H = 0x00;  //设置占空比时间
    PWME_CCR1L = 0x7f;
    PWME_CCR2H = 0x00;  //设置占空比时间
    PWME_CCR2L = 0x7f;
    PWME_CCR3H = 0x00;  //设置占空比时间
    PWME_CCR3L = 0x7f;
    PWME_CCR4H = 0x00;  //设置占空比时间
    PWME_CCR4L = 0x7f;
    
    PWME_DTR = 0x40;    //设置死区时间
    PWME_PSCRH = 0;     //设置预分频器
    PWME_PSCRL = 1;     //设置预分频器

    PWME_ENO = 0x00;
    PWME_ENO |= ENO1P;  //使能输出
    PWME_ENO |= ENO1N;  //使能输出
    PWME_ENO |= ENO2P;  //使能输出
    PWME_ENO |= ENO2N;  //使能输出
    PWME_ENO |= ENO3P;  //使能输出
    PWME_ENO |= ENO3N;  //使能输出
    PWME_ENO |= ENO4P;  //使能输出
    PWME_ENO |= ENO4N;  //使能输出

    PWME_PS = 0x00;     //高级 PWM 通道输出脚选择位
    PWME_PS |= PWME1_3; //选择 PWME1 通道   PA
    PWME_PS |= PWME2_3; //选择 PWME2 通道
    PWME_PS |= PWME3_3; //选择 PWME3 通道
    PWME_PS |= PWME4_3; //选择 PWME4 通道

    PWME_BKR = 0x80;    //使能主输出
    PWME_CR1 |= 0x01;   //开始计时
}

void PWMF_Init(void)
{
    PWMF_CCER1 = 0x00;  //写 CCMRx 前必须先清零 CCxE 关闭通道
    PWMF_CCER2 = 0x00;
    PWMF_CCMR1 = 0x60;  //通道模式配置
    PWMF_CCMR2 = 0x60;
    PWMF_CCMR3 = 0x60;
    PWMF_CCMR4 = 0x60;
    PWMF_CCER1 = 0x33;  //配置通道输出使能和极性
    PWMF_CCER2 = 0x33;

    PWMF_ARRH = 0x00;   //设置周期时间
    PWMF_ARRL = 0xff;

    PWMF_CCR5H = 0x00;  //设置占空比时间
    PWMF_CCR5L = 0x7f;
    PWMF_CCR6H = 0x00;  //设置占空比时间
    PWMF_CCR6L = 0x7f;
    PWMF_CCR7H = 0x00;  //设置占空比时间
    PWMF_CCR7L = 0x7f;
    PWMF_CCR8H = 0x00;  //设置占空比时间
    PWMF_CCR8L = 0x7f;
    
    PWMF_PSCRH = 0;     //设置预分频器
    PWMF_PSCRL = 1;     //设置预分频器

    PWMF_ENO = 0x00;
    PWMF_ENO |= ENO5P;  //使能输出
    PWMF_ENO |= ENO6P;  //使能输出
    PWMF_ENO |= ENO7P;  //使能输出
    PWMF_ENO |= ENO8P;  //使能输出

    PWMF_PS = 0x00;     //高级 PWM 通道输出脚选择位
    PWMF_PS |= PWMF5_3; //选择 PWMF5 通道   P90~P93
    PWMF_PS |= PWMF6_3; //选择 PWMF6 通道
    PWMF_PS |= PWMF7_3; //选择 PWMF7 通道
    PWMF_PS |= PWMF8_3; //选择 PWMF8 通道

    PWMF_BKR = 0x80;    //使能主输出
    PWMF_CR1 |= 0x01;   //开始计时
}
