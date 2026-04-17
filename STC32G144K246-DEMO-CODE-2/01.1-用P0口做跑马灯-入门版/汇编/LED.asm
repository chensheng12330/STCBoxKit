;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;*************  功能说明    **************

;本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

;使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

;edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

;程序使用P0口来演示跑马灯，输出低驱动。

;下载时, 选择时钟 48MHz (用户可自行修改频率)。

;******************************************

$include (../../comm/STC32G144K246.INC)

Fosc_KHz    EQU 48000   ;48000KHz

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
;*******************************************************************
    ORG     0FF:0000H       ;程序复位入口，编译器自动定义到 0FF0000H 地址
//    ORG     0000H           ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    F_Main

;******************** 主程序 **************************/
    ORG     0FF:0400H       ;编译器自动定义到 0FF0400H 地址
//    ORG     0400H           ;编译器自动定义到 0FF0400H 地址
F_Main:
    MOV     CKCON,#00H      ;提高访问XRAM速度
    ORL     P_SW2,#080H     ;使能访问XFR

    MOV     P0M1, #00H      ;设置为推挽输出
    MOV     P0M0, #0FFH
    MOV     P4M1, #00H      ;设置为推挽输出
    MOV     P4M0, #0FFH

    MOV     SP, #STACK_POIRTER
    MOV     PSW, #0         ;选择第0组R0~R7

    CLR     P4.1            ;LED Power On
    MOV     A, #250         ;延时250ms
L_MainLoop:
    CLR     P0.0
    LCALL   F_delay_ms      ;延时250ms
    SETB    P0.0

    CLR     P0.1
    LCALL   F_delay_ms      ;延时250ms
    SETB    P0.1

    CLR     P0.2
    LCALL   F_delay_ms      ;延时250ms
    SETB    P0.2

    CLR     P0.3
    LCALL   F_delay_ms      ;延时250ms
    SETB    P0.3

    CLR     P0.4
    LCALL   F_delay_ms      ;延时250ms
    SETB    P0.4

    CLR     P0.5
    LCALL   F_delay_ms      ;延时250ms
    SETB    P0.5

    CLR     P0.6
    LCALL   F_delay_ms      ;延时250ms
    SETB    P0.6

    CLR     P0.7
    LCALL   F_delay_ms      ;延时250ms
    SETB    P0.7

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
    END

