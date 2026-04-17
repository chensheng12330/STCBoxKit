;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;*************  功能说明    **************

;本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

;使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

;edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

;比较器的正极可以是 P3.7、P5.0、OP1O、ADCIN、DAC1O、DAC2O 端口，

;而负极可以是 P3.6、P5.1、OP2O、DAC1O、DAC2O 端口或者是内部 BandGap 经过 OP 后的 REFV 电压（1.19V内部固定比较电压）。

;通过中断或者查询方式读取比较器比较结果，CMP+的电平低于CMP-的电平P47口输出低电平(LED1亮)，反之输出高电平(LED1灭)。

;下载时, 选择时钟 48MHz (用户可自行修改频率)。

;******************************************

$include (../../comm/STC32G144K246.INC)

;/************************** 用户定义宏 ****************************/

Fosc_KHz        EQU     48000   ;48000KHz

STACK_POIRTER   EQU     0D0H    ;堆栈开始地址

;*******************************************************************
;通过宏定义实现扩展寄存器读写功能
SET_XFR MACRO XFR_NAME, XFR_VALUE       ;扩展寄存器写入
    MOV     WR0, #WORD2 XFR_NAME
    MOV     WR2, #WORD0 XFR_NAME
    MOV     A, &XFR_VALUE
    MOV     @DR0, R11
ENDM

ANL_XFR MACRO XFR_NAME, XFR_VALUE       ;扩展寄存器"与"运算
    MOV     WR0, #WORD2 XFR_NAME
    MOV     WR2, #WORD0 XFR_NAME
    MOV     R11, @DR0
    ANL     A, &XFR_VALUE
    MOV     @DR0, R11
ENDM

ORL_XFR MACRO XFR_NAME, XFR_VALUE       ;扩展寄存器"或"运算
    MOV     WR0, #WORD2 XFR_NAME
    MOV     WR2, #WORD0 XFR_NAME
    MOV     R11, @DR0
    ORL     A, &XFR_VALUE
    MOV     @DR0, R11
ENDM

GET_XFR MACRO XFR_NAME                  ;扩展寄存器读取
    MOV     WR0, #WORD2 XFR_NAME
    MOV     WR2, #WORD0 XFR_NAME
    MOV     R11, @DR0
ENDM

;*******************************************************************


;*************************** 本地变量声明 **************************/


;*******************************************************************
;*******************************************************************
    ORG     0000H               ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    F_Main

    ORG     00ABH               ;21  CMP interrupt
    LJMP    F_CMP_Interrupt

;*******************************************************************
;*******************************************************************


;******************** 主程序 **************************/
    ORG     0400H           ;编译器自动定义到 0FF0400H 地址
F_Main:
    MOV     CKCON,#00H      ;提高访问XRAM速度
    ORL     P_SW2,#080H     ;使能访问XFR
    
    MOV     P0M1, #00H      ;设置为推挽输出
    MOV     P0M0, #0FFH
    MOV     P4M1, #00H      ;设置为推挽输出
    MOV     P4M0, #0C0H
    SET_XFR PAM1, #00H      ;设置为推挽输出
    SET_XFR PAM0, #0FFH

    MOV     SP, #STACK_POIRTER
    MOV     PSW, #0
    USING   0       ;选择第0组R0~R7

;================= 用户初始化程序 ====================================

;   ANL_XFR CMP1_6P6N_CR1,#NOT 020H ;禁止比较器上升沿中断
    ORL_XFR CMP1_6P6N_CR1,#020H     ;使能比较器上升沿中断
;   ANL_XFR CMP1_6P6N_CR1,#NOT 010H ;禁止比较器下降沿中断
    ORL_XFR CMP1_6P6N_CR1,#010H     ;使能比较器下降沿中断

    ANL_XFR CMP1_6P6N_CR1,#NOT 0CH  ;比较器中断最低优先级
;   ORL_XFR CMP1_6P6N_CR1,#04H      ;比较器中断较低优先级
;   ORL_XFR CMP1_6P6N_CR1,#08H      ;比较器中断较高优先级
;   ORL_XFR CMP1_6P6N_CR1,#0CH      ;比较器中断最高优先级

;   ANL_XFR CMP1_6P6N_CR1,#NOT 02H  ;禁止比较结果输出
    ORL_XFR CMP1_6P6N_CR1,#02H      ;使能比较结果输出

    ANL_XFR CMP1_6P6N_CR2,#NOT 080H ;比较器结果正向输出
;   ORL_XFR CMP1_6P6N_CR2,#080H     ;比较器结果反向输出

;   ANL_XFR CMP1_6P6N_CR2,#NOT 040H ;关闭0.1us模拟滤波功能
    ORL_XFR CMP1_6P6N_CR2,#040H     ;使能0.1us模拟滤波功能

    ANL_XFR CMP1_6P6N_CR2,#NOT 03FH ;关闭数字滤波
    ORL_XFR CMP1_6P6N_CR2,#010H     ;使能(n+2)个系统时钟数字滤波

    ANL_XFR CMP1_6P6N_CR3,#NOT 0C0H
    ORL_XFR CMP1_6P6N_CR3,#040H     ;比较器DC迟滞输入选择，0:0mV; 0x40:10mV; 0x80:20mV; 0xc0:30mV

    ANL_XFR CMP1_6P6N_CR3,#NOT 03FH ;CMP1+: P3.7, CMP1-: P3.6
    ORL_XFR CMP1_6P6N_CR3,#01H      ;CMP1+: P5.0
;   ORL_XFR CMP1_6P6N_CR3,#02H      ;CMP1+: OP1O
;   ORL_XFR CMP1_6P6N_CR3,#03H      ;CMP1+: ADCIN
;   ORL_XFR CMP1_6P6N_CR3,#04H      ;CMP1+: DAC1O
;   ORL_XFR CMP1_6P6N_CR3,#05H      ;CMP1+: DAC2O

;   ORL_XFR CMP1_6P6N_CR3,#08H      ;CMP1-: P5.1
;   ORL_XFR CMP1_6P6N_CR3,#010H     ;CMP1-: OP2O
    ORL_XFR CMP1_6P6N_CR3,#018H     ;CMP1-: BGV(1.19V)
;   ORL_XFR CMP1_6P6N_CR3,#020H     ;CMP1-: DAC1O
;   ORL_XFR CMP1_6P6N_CR3,#028H     ;CMP1-: DAC2O

    ANL_XFR CMP1_6P6N_CR4,#NOT 03H  ;CMP1O: P3.4
;   ORL_XFR CMP1_6P6N_CR4,#01H      ;CMP1O: P4.1

;   ANL_XFR CMP1_6P6N_CR1,#NOT 080H ;关闭比较器1模块
    ORL_XFR CMP1_6P6N_CR1,#080H     ;使能比较器1模块
    SETB    EA                      ;打开总中断
    
;=================== 主循环 ==================================
L_MainLoop:

;    GET_XFR CMP1_6P6N_CR1          ;查询方式读取比较器比较结果
;	RRC     A
;	MOV     P4.6,C

    LJMP    L_MainLoop

;========================================================================
; 函数: F_CMP_Interrupt
; 描述: 比较器中断函数.
; 参数: non.
; 返回: non.
; 版本: V1.0, 2021-3-3
;========================================================================
F_CMP_Interrupt:
    PUSH    PSW
    PUSH    ACC
    PUSH    AR2

    ANL_XFR CMP1_6P6N_CR1, #NOT 040H    ;清中断标志
    GET_XFR CMP1_6P6N_CR1               ;中断方式读取比较器比较结果
	RRC     A
	MOV     P4.7,C

L_QuitCMP_Init:
    POP     AR2
    POP     ACC
    POP     PSW
    RETI

;========================================================================

    END

