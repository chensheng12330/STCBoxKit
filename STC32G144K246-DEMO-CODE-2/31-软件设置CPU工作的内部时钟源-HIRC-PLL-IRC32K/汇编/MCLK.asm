;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;/************* 功能说明    **************

;本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

;使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

;edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

;程序使用P0口做跑马灯，演示系统时钟源切换效果。

;跑马灯每跑一轮切换一次时钟源，分别是默认IRC主频，主频12分频，PLL 60MHz，内部32K IRC。

;下载时, 选择时钟 48MHz (用户可自行修改频率).

;******************************************/

$include (../../comm/STC32G144K246.INC)

;/************************** 用户定义宏 ****************************/

Fosc_KHz        EQU     48000   ;48000KHz

STACK_POIRTER   EQU     0D0H    ;堆栈开始地址

;*******************************************************************
;通过宏定义实现扩展寄存器读写功能
SET_XFR MACRO XFR_NAME, XFR_VALUE       ;扩展寄存器写入
    MOV     WR4, #WORD2 XFR_NAME
    MOV     WR6, #WORD0 XFR_NAME
    MOV     A, &XFR_VALUE
    MOV     @DR4, R11
ENDM

ANL_XFR MACRO XFR_NAME, XFR_VALUE       ;扩展寄存器"与"运算
    MOV     WR4, #WORD2 XFR_NAME
    MOV     WR6, #WORD0 XFR_NAME
    MOV     R11, @DR4
    ANL     A, &XFR_VALUE
    MOV     @DR4, R11
ENDM

ORL_XFR MACRO XFR_NAME, XFR_VALUE       ;扩展寄存器"或"运算
    MOV     WR4, #WORD2 XFR_NAME
    MOV     WR6, #WORD0 XFR_NAME
    MOV     R11, @DR4
    ORL     A, &XFR_VALUE
    MOV     @DR4, R11
ENDM

GET_XFR MACRO XFR_NAME                  ;扩展寄存器读取
    MOV     WR4, #WORD2 XFR_NAME
    MOV     WR6, #WORD0 XFR_NAME
    MOV     R11, @DR4
ENDM

;*******************************************************************

;*************************** 本地变量声明 **************************/

Mode        DATA    21H
Count       DATA    22H
Dly         DATA    23H

;*******************************************************************
    ORG     0000H      ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    F_Main

    ORG     0400H           ;编译器自动定义到 0FF0400H 地址
F_Main:
    MOV     CKCON,#00H      ;提高访问XRAM速度
    ORL     P_SW2,#080H     ;使能访问XFR

    MOV     P0M1, #00H      ;设置为推挽输出
    MOV     P0M0, #0FFH
    MOV     P4M1, #00H      ;设置为推挽输出
    MOV     P4M0, #0FFH

    MOV     SP, #STACK_POIRTER
    MOV     PSW, #0     ;选择第0组R0~R7

    CLR     P4.1        ;LED Power On
    MOV     Mode, #1
    MOV     Dly, #50
    MOV     R0, #0XFE
L_MainLoop:
    MOV     P0,R0
    
    MOV     A,R0
    RL      A
    MOV     R0,A

    JB      ACC.0,L_MainDelay
    LCALL   F_MCLK_Sel

L_MainDelay:
    MOV     A, Dly
    LCALL   F_delay_ms      ;延时xms
    SJMP    L_MainLoop

;========================================================================
; 函数: F_delay_ms
; 描述: 延时子程序。
; 参数: ACC: 延时ms数.
; 返回: none.
; 版本: VER1.0
; 日期: 2025-11-12
; 备注: 除了ACC和PSW外, 所用到的通用寄存器都入栈
;       由于芯片使能了Cache功能，软件延时时间可能不太准确
;========================================================================
F_delay_ms:
    PUSH    02H     ;入栈R2
    PUSH    03H     ;入栈R3
    PUSH    04H     ;入栈R4

    MOV     R4, A
L_delay_ms_1:
    MOV     WR2, #(Fosc_KHz / 4)
L_delay_ms_2:
    DEC     WR2, #1         ;1T
    JNE     L_delay_ms_2    ;3T
    DJNZ    R4, L_delay_ms_1

    POP     04H     ;出栈R2
    POP     03H     ;出栈R3
    POP     02H     ;出栈R4
    RET

;========================================================================
; 函数: F_MCLK_Sel
; 描述: 主频设置程序。
; 参数: none.
; 返回: none.
; 版本: VER1.0
; 日期: 2013-4-1
;========================================================================
F_MCLK_Sel:
    MOV     A,Mode
    JNZ     F_MCLK_1
F_MCLK_0:
    MOV     Dly, #50
    SETB    P4.7                ;模式0
    SETB    P4.6

    SET_XFR HIRCCR, #080H       ;启动内部 IRC
MCLK0_WAIT:
    GET_XFR HIRCCR
    JNB     ACC.0,MCLK0_WAIT    ;等待时钟稳定

    SET_XFR CLKDIV, #00H        ;时钟不分频
    SET_XFR CLKSEL, #00H        ;选择内部IRC(默认)
    INC     Mode
    RET

F_MCLK_1:
    MOV     A,Mode
    XRL     A,#1
    JNZ     F_MCLK_2

    SETB    P4.7                ;模式1
    CLR     P4.6
    SET_XFR HIRCCR, #080H       ;启动内部 IRC
MCLK1_WAIT:
    GET_XFR HIRCCR
    JNB     ACC.0,MCLK1_WAIT    ;等待时钟稳定

    SET_XFR CLKDIV, #12         ;时钟12分频
    SET_XFR CLKSEL, #00H        ;选择内部IRC(默认)
    INC     Mode
    RET

F_MCLK_2:
    MOV     A,Mode
    XRL     A,#2
    JNZ     F_MCLK_3

    CLR     P4.7                ;模式2
    SETB    P4.6
    MOV     WTST,#1             ;通过WTST增加等待时钟控制Flash读取速度在33MHz以内, 主时钟:480MHz/2/4=60MHz, 读Flash速度:60MHz/(1+1)=30MHz

                                ;首先需要将HIRC主频调节到48MHz
    ANL_XFR HPLLCR, #NOT 010H   ;选择HPLL输入时钟源为HIRC
    SET_XFR HPLLPDIV, #8        ;设置HPLL输入时钟预分频为8（HPLL输入频率必须为6MHz）
;   ORL_XFR HPLLCR, #00H        ;HPLL=6MHz*52=312MHz
;   ORL_XFR HPLLCR, #01H        ;HPLL=6MHz*54=324MHz
;   ORL_XFR HPLLCR, #02H        ;HPLL=6MHz*56=336MHz
;   ORL_XFR HPLLCR, #03H        ;HPLL=6MHz*58=348MHz
;   ORL_XFR HPLLCR, #04H        ;HPLL=6MHz*60=360MHz
;   ORL_XFR HPLLCR, #05H        ;HPLL=6MHz*62=372MHz
;   ORL_XFR HPLLCR, #06H        ;HPLL=6MHz*64=384MHz
;   ORL_XFR HPLLCR, #07H        ;HPLL=6MHz*66=396MHz
;   ORL_XFR HPLLCR, #08H        ;HPLL=6MHz*68=408MHz
;   ORL_XFR HPLLCR, #09H        ;HPLL=6MHz*70=420MHz
;   ORL_XFR HPLLCR, #0AH        ;HPLL=6MHz*72=432MHz
;   ORL_XFR HPLLCR, #0BH        ;HPLL=6MHz*74=444MHz
;   ORL_XFR HPLLCR, #0CH        ;HPLL=6MHz*76=456MHz
;   ORL_XFR HPLLCR, #0DH        ;HPLL=6MHz*78=468MHz
    ORL_XFR HPLLCR, #0EH        ;HPLL=6MHz*80=480MHz
;   ORL_XFR HPLLCR, #0FH        ;HPLL=6MHz*82=492MHz
    ORL_XFR HPLLCR, #080H       ;使能HPLL

    SET_XFR CLKDIV, #4          ;系统时钟=主时钟源/4
    SET_XFR CLKSEL, #04H        ;选择HPLL/2作为主时钟源
    INC     Mode
    RET

F_MCLK_3:
    MOV     A,Mode
    XRL     A,#3
    JNZ     F_MCLK_CLR

    CLR     P4.7                ;模式3
    CLR     P4.6

    MOV     Dly, #1
    SET_XFR IRC32KCR, #080H     ;启动内部 32K IRC
MCLK3_WAIT:
    GET_XFR IRC32KCR
    JNB     ACC.0,MCLK3_WAIT    ;等待时钟稳定

    SET_XFR CLKSEL, #03H        ;选择内部 32K
    SET_XFR CLKDIV, #0          ;时钟不分频
F_MCLK_CLR:
    MOV     Mode, #0
    RET

;F_MCLK_4:
;    MOV     A,Mode
;    XRL     A,#3
;    JNZ     F_MCLK_CLR

;    SET_XFR XOSCCR, #0C0H       ;启动外部晶振
;MCLK4_WAIT:
;    GET_XFR XOSCCR
;    JNB     ACC.0,MCLK4_WAIT    ;等待时钟稳定

;    SET_XFR CLKSEL, #01H        ;选择外部高速晶振
;    SET_XFR CLKDIV, #0          ;时钟不分频
;    MOV     Mode, #0
;    RET

;========================================================================
    END
