;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;*************  功能说明    **************

;本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

;使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

;edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

;本程序演示13个定时器的使用, 本例程均使用16位自动重装.

;定时器0做16位自动重装, 中断频率为1000Hz，中断函数从P0.0取反输出500Hz方波信号.

;定时器1做16位自动重装, 中断频率为2000Hz，中断函数从P0.1取反输出1000Hz方波信号.

;定时器2做16位自动重装, 中断频率为3000Hz，中断函数从P0.2取反输出1500Hz方波信号.

;定时器3做16位自动重装, 中断频率为4000Hz，中断函数从P0.3取反输出2000Hz方波信号.

;定时器4做16位自动重装, 中断频率为5000Hz，中断函数从P0.4取反输出2500Hz方波信号.

;定时器5做16位自动重装, 中断频率为900Hz，中断函数从P0.5取反输出450Hz方波信号.

;定时器6做16位自动重装, 中断频率为800Hz，中断函数从P0.6取反输出400Hz方波信号.

;定时器7做16位自动重装, 中断频率为700Hz，中断函数从P0.7取反输出350Hz方波信号.

;定时器8做16位自动重装, 中断频率为600Hz，中断函数从P2.0取反输出300Hz方波信号.

;定时器9做16位自动重装, 中断频率为500Hz，中断函数从P2.1取反输出250Hz方波信号.

;定时器10做16位自动重装, 中断频率为400Hz，中断函数从P2.2取反输出200Hz方波信号.

;定时器11做16位自动重装, 中断频率为300Hz，中断函数从P2.3取反输出150Hz方波信号.

;定时器17做16位自动重装, 中断频率为200Hz，中断函数从P2.4取反输出100Hz方波信号.

;定时器18做16位自动重装, 中断频率为100Hz，中断函数从P2.5取反输出50Hz方波信号.

;下载时, 选择时钟 48MHz (用户可自行修改频率)。

;******************************************/

$include (../../comm/STC32G144K246.INC)

;/************************** 用户定义宏 ****************************/

Fosc_KHz        EQU     48000000   ;48MHz

;定时器 1T 模式
TIM0_RELOAD     EQU     (-(Fosc_KHz / 1000))    ;Timer 0 中断频率, 1000次/秒
TIM1_RELOAD     EQU     (-(Fosc_KHz / 2000))    ;Timer 1 中断频率, 2000次/秒
TIM2_RELOAD     EQU     (-(Fosc_KHz / 3000))    ;Timer 2 中断频率, 3000次/秒
TIM3_RELOAD     EQU     (-(Fosc_KHz / 4000))    ;Timer 3 中断频率, 4000次/秒
TIM4_RELOAD     EQU     (-(Fosc_KHz / 5000))    ;Timer 4 中断频率, 5000次/秒
TIM5_RELOAD     EQU     (-(Fosc_KHz / 900))     ;Timer 5 中断频率, 900次/秒
TIM6_RELOAD     EQU     (-(Fosc_KHz / 800))     ;Timer 6 中断频率, 800次/秒

;定时器 12T 模式
TIM7_RELOAD     EQU     (-(Fosc_KHz / 12 / 700));Timer 7 中断频率, 700次/秒
TIM8_RELOAD     EQU     (-(Fosc_KHz / 12 / 600));Timer 8 中断频率, 600次/秒
TIM9_RELOAD     EQU     (-(Fosc_KHz / 12 / 500));Timer 9 中断频率, 500次/秒
TIM10_RELOAD    EQU     (-(Fosc_KHz / 12 / 400));Timer 10 中断频率, 400次/秒
TIM11_RELOAD    EQU     (-(Fosc_KHz / 12 / 300));Timer 11 中断频率, 300次/秒
TIM17_RELOAD    EQU     (-(Fosc_KHz / 12 / 200));Timer 17 中断频率, 200次/秒
TIM18_RELOAD    EQU     (-(Fosc_KHz / 12 / 100));Timer 18 中断频率, 100次/秒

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
    ORG     0000H               ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    F_Main

    ORG     000BH               ;1  Timer0 interrupt
    LJMP    F_Timer0_Interrupt

    ORG     001BH               ;3  Timer1 interrupt
    LJMP    F_Timer1_Interrupt

    ORG     0063H               ;12  Timer2 interrupt
    LJMP    F_Timer2_Interrupt

    ORG     009BH               ;19  Timer3 interrupt
    LJMP    F_Timer3_Interrupt

    ORG     00A3H               ;20  Timer4 interrupt
    LJMP    F_Timer4_Interrupt

    ORG     021BH               ;67  Timer11 interrupt
    LJMP    F_Timer11_Interrupt

    ORG     0303H               ;96  Timer56 interrupt
    LJMP    F_Timer56_Interrupt

    ORG     030BH               ;97  Timer78 interrupt
    LJMP    F_Timer78_Interrupt

    ORG     0313H               ;98  Timer910 interrupt
    LJMP    F_Timer910_Interrupt

    ORG     031BH               ;99  Timer1718 interrupt
    LJMP    F_Timer1718_Interrupt

;*******************************************************************
;*******************************************************************


;******************** 主程序 **************************/
    ORG     0400H           ;编译器自动定义到 0FF0400H 地址
F_Main:
    MOV     CKCON,#00H      ;提高访问XRAM速度
    ORL     P_SW2,#080H     ;使能访问XFR

    MOV     P0M1, #00H      ;设置为推挽输出
    MOV     P0M0, #0FFH
    MOV     P2M1, #00H      ;设置为推挽输出
    MOV     P2M0, #0FFH
    MOV     P4M1, #00H      ;P41为推挽输出
    MOV     P4M0, #01H

    MOV     SP, #STACK_POIRTER
    MOV     PSW, #0
    USING   0       ;选择第0组R0~R7

;================= 用户初始化程序 ====================================

    LCALL   F_Timer0_init
    LCALL   F_Timer1_init
    LCALL   F_Timer2_init
    LCALL   F_Timer3_init
    LCALL   F_Timer4_init
    LCALL   F_Timer5_init
    LCALL   F_Timer6_init
    LCALL   F_Timer7_init
    LCALL   F_Timer8_init
    LCALL   F_Timer9_init
    LCALL   F_Timer10_init
    LCALL   F_Timer11_init
    LCALL   F_Timer17_init
    LCALL   F_Timer18_init
    SETB    EA
    
    CLR     P4.1        ;LED Power On

;=================== 主循环 ==================================
L_Main_Loop:

    LJMP    L_Main_Loop

;========================================================================
; 函数: F_Timer0_init
; 描述: timer0初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer0_init:
    CLR     TR0 ; 停止计数
    SETB    ET0 ; 允许中断
;   SETB    PT0 ; 高优先级中断
    ANL     TMOD, #NOT 0x03     ;
    ORL     TMOD, #0            ; 工作模式, 0: 16位自动重装, 1: 16位定时/计数, 2: 8位自动重装, 3: 16位自动重装, 不可屏蔽中断
;   ORL     TMOD, #0x04         ; 计数模式
    ANL     TMOD, #NOT 0x04     ; 定时模式
;   ORL     INTCLKO, #0x01      ; 输出时钟
    ANL     INTCLKO, #NOT 0x01  ; 不输出时钟

;   ANL     AUXR, #NOT 0x80     ; 12T mode
    ORL     AUXR, #0x80         ; 1T mode
    MOV     TH0, #HIGH TIM0_RELOAD
    MOV     TL0, #LOW  TIM0_RELOAD
    SETB    TR0 ; 开始运行
    RET

;========================================================================
; 函数: F_Timer1_init
; 描述: timer1初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer1_init:
    CLR     TR1 ; 停止计数
    SETB    ET1 ; 允许中断
;   SETB    PT1 ; 高优先级中断
    ANL     TMOD, #NOT 0x30     ;
    ORL     TMOD, #(0 SHL 4)    ; 工作模式, 0: 16位自动重装, 1: 16位定时/计数, 2: 8位自动重装, 3: 16位自动重装, 不可屏蔽中断
;   ORL     TMOD, #0x40         ; 计数模式
    ANL     TMOD, #NOT 0x40     ; 定时模式
;   ORL     INTCLKO, #0x02      ; 输出时钟
    ANL     INTCLKO, #NOT 0x02  ; 不输出时钟

;   ANL     AUXR, #NOT 0x40     ; 12T mode
    ORL     AUXR, #0x40         ; 1T mode
    MOV     TH1, #HIGH TIM1_RELOAD
    MOV     TL1, #LOW  TIM1_RELOAD
    SETB    TR1 ; 开始运行
    RET

;========================================================================
; 函数: F_Timer2_init
; 描述: timer2初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer2_init:
    ANL     AUXR, #NOT 0x1c     ; 停止计数, 定时模式, 12T模式

;   ANL     IE2, #NOT (1 SHL 2) ; 禁止中断
    ORL     IE2, #(1 SHL 2)     ; 允许中断
;   ORL     INTCLKO, #0x04      ; 输出时钟
;   ORL     AUXR, #(1 SHL 3)    ; 计数模式

;   ANL     AUXR, #NOT (1 SHL 2); 12T mode
    ORL     AUXR, #(1 SHL 2)    ; 1T mode
    MOV     T2H, #HIGH TIM2_RELOAD
    MOV     T2L, #LOW  TIM2_RELOAD

    ORL     AUXR, #(1 SHL 4)    ; 开始运行
    RET

;========================================================================
; 函数: F_Timer3_init
; 描述: timer3初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer3_init:
    ANL     T4T3M, #NOT 0x0F        ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL     IE2, #NOT (1 SHL 5)     ; 禁止中断
    ORL     IE2, #(1 SHL 5)         ; 允许中断
;   ORL     T4T3M, #0x01            ; 输出时钟
;   ORL     T4T3M, #(1 SHL 2)       ; 计数模式

;   ANL     T4T3M, #NOT (1 SHL 1)   ; 12T mode
    ORL     T4T3M, #(1 SHL 1)       ; 1T mode
    MOV     T3H, #HIGH TIM3_RELOAD
    MOV     T3L, #LOW  TIM3_RELOAD

    ORL     T4T3M, #(1 SHL 3)       ; 开始运行
    RET

;========================================================================
; 函数: F_Timer4_init
; 描述: timer4初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer4_init:
    ANL     T4T3M, #NOT 0xF0        ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL     IE2, #NOT (1 SHL 6)     ; 禁止中断
    ORL     IE2, #(1 SHL 6)         ; 允许中断
;   ORL     T4T3M, #0x10            ; 输出时钟
;   ORL     T4T3M, #(1 SHL 6)       ; 计数模式

;   ANL     T4T3M, #NOT (1 SHL 5)   ; 12T mode
    ORL     T4T3M, #(1 SHL 5)       ; 1T mode
    MOV     T4H, #HIGH TIM4_RELOAD
    MOV     T4L, #LOW  TIM4_RELOAD

    ORL     T4T3M, #(1 SHL 7)       ; 开始运行
    RET

;========================================================================
; 函数: F_Timer5_init
; 描述: Timer5初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer5_init:
    ANL_XFR T6T5M, #NOT 0x0F        ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL_XFR T6T5CFG, #NOT 0x01      ; 禁止中断
    ORL_XFR T6T5CFG, #0x01          ; 允许中断
;   ORL_XFR T6T5M, #0x01            ; 输出时钟
;   ORL_XFR T6T5M, #(1 SHL 2)       ; 计数模式

;   ANL_XFR T6T5M, #NOT (1 SHL 1)   ; 12T mode
    ORL_XFR T6T5M, #(1 SHL 1)       ; 1T mode
    SET_XFR TH5, #HIGH TIM5_RELOAD
    SET_XFR TL5, #LOW  TIM5_RELOAD

    ORL_XFR T6T5M, #(1 SHL 3)       ; 开始运行
    RET

;========================================================================
; 函数: F_Timer6_init
; 描述: Timer6初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer6_init:
    ANL_XFR T6T5M, #NOT 0xF0        ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL_XFR T6T5CFG, #NOT 0x10      ; 禁止中断
    ORL_XFR T6T5CFG, #0x10          ; 允许中断
;   ORL_XFR T6T5M, #0x10            ; 输出时钟
;   ORL_XFR T6T5M, #(1 SHL 6)       ; 计数模式

;   ANL_XFR T6T5M, #NOT (1 SHL 5)   ; 12T mode
    ORL_XFR T6T5M, #(1 SHL 5)       ; 1T mode
    SET_XFR TH6, #HIGH TIM6_RELOAD
    SET_XFR TL6, #LOW  TIM6_RELOAD

    ORL_XFR T6T5M, #(1 SHL 7)       ; 开始运行
    RET

;========================================================================
; 函数: F_Timer7_init
; 描述: Timer7初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer7_init:
    ANL_XFR T8T7M, #NOT 0x0F        ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL_XFR T8T7CFG, #NOT 0x01      ; 禁止中断
    ORL_XFR T8T7CFG, #0x01          ; 允许中断
;   ORL_XFR T8T7M, #0x01            ; 输出时钟
;   ORL_XFR T8T7M, #(1 SHL 2)       ; 计数模式

    ANL_XFR T8T7M, #NOT (1 SHL 1)   ; 12T mode
;   ORL_XFR T8T7M, #(1 SHL 1)       ; 1T mode
    SET_XFR TH7, #HIGH TIM7_RELOAD
    SET_XFR TL7, #LOW  TIM7_RELOAD

    ORL_XFR T8T7M, #(1 SHL 3)       ; 开始运行
    RET

;========================================================================
; 函数: F_Timer8_init
; 描述: Timer8初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer8_init:
    ANL_XFR T8T7M, #NOT 0xF0        ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL_XFR T8T7CFG, #NOT 0x10      ; 禁止中断
    ORL_XFR T8T7CFG, #0x10          ; 允许中断
;   ORL_XFR T8T7M, #0x10            ; 输出时钟
;   ORL_XFR T8T7M, #(1 SHL 6)       ; 计数模式

    ANL_XFR T8T7M, #NOT (1 SHL 5)   ; 12T mode
;   ORL_XFR T8T7M, #(1 SHL 5)       ; 1T mode
    SET_XFR TH8, #HIGH TIM8_RELOAD
    SET_XFR TL8, #LOW  TIM8_RELOAD

    ORL_XFR T8T7M, #(1 SHL 7)       ; 开始运行
    RET

;========================================================================
; 函数: F_Timer9_init
; 描述: Timer9初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer9_init:
    ANL_XFR T10T9M, #NOT 0x0F       ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL_XFR T10T9CFG, #NOT 0x01     ; 禁止中断
    ORL_XFR T10T9CFG, #0x01         ; 允许中断
;   ORL_XFR T10T9M, #0x01           ; 输出时钟
;   ORL_XFR T10T9M, #(1 SHL 2)      ; 计数模式

    ANL_XFR T10T9M, #NOT (1 SHL 1)  ; 12T mode
;   ORL_XFR T10T9M, #(1 SHL 1)      ; 1T mode
    SET_XFR TH9, #HIGH TIM9_RELOAD
    SET_XFR TL9, #LOW  TIM9_RELOAD

    ORL_XFR T10T9M, #(1 SHL 3)      ; 开始运行
    RET

;========================================================================
; 函数: F_Timer10_init
; 描述: Timer10初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer10_init:
    ANL_XFR T10T9M, #NOT 0xF0       ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL_XFR T10T9CFG, #NOT 0x10     ; 禁止中断
    ORL_XFR T10T9CFG, #0x10         ; 允许中断
;   ORL_XFR T10T9M, #0x10           ; 输出时钟
;   ORL_XFR T10T9M, #(1 SHL 6)      ; 计数模式

    ANL_XFR T10T9M, #NOT (1 SHL 5)  ; 12T mode
;   ORL_XFR T10T9M, #(1 SHL 5)      ; 1T mode
    SET_XFR TH10, #HIGH TIM10_RELOAD
    SET_XFR TL10, #LOW  TIM10_RELOAD

    ORL_XFR T10T9M, #(1 SHL 7)      ; 开始运行
    RET

;========================================================================
; 函数: F_Timer11_init
; 描述: Timer11初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer11_init:
    SET_XFR T11CR, #0x00            ; 停止计数, 定时模式, 12T模式, 不输出时钟, 禁止中断

;   ANL_XFR T11CR, #NOT 0x02        ; 禁止中断
    ORL_XFR T11CR, #0x02            ; 允许中断
;   ORL_XFR T11CR, #0x20            ; 输出时钟
;   ORL_XFR T11CR, #(1 SHL 6)       ; 计数模式

    ANL_XFR T11CR, #NOT (1 SHL 4)   ; 12T mode
;   ORL_XFR T11CR, #(1 SHL 4)       ; 1T mode
    SET_XFR T11H, #HIGH TIM11_RELOAD
    SET_XFR T11L, #LOW  TIM11_RELOAD

    ORL_XFR T11CR, #(1 SHL 7)       ; 开始运行
    RET

;========================================================================
; 函数: F_Timer17_init
; 描述: Timer17初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer17_init:
    ANL_XFR T18T17M, #NOT 0x0F      ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL_XFR T18T17CFG, #NOT 0x01    ; 禁止中断
    ORL_XFR T18T17CFG, #0x01        ; 允许中断
;   ORL_XFR T18T17M, #0x01          ; 输出时钟
;   ORL_XFR T18T17M, #(1 SHL 2)     ; 计数模式

    ANL_XFR T18T17M, #NOT (1 SHL 1) ; 12T mode
;   ORL_XFR T18T17M, #(1 SHL 1)     ; 1T mode
    SET_XFR TH17, #HIGH TIM17_RELOAD
    SET_XFR TL17, #LOW  TIM17_RELOAD

    ORL_XFR T18T17M, #(1 SHL 3)     ; 开始运行
    RET

;========================================================================
; 函数: F_Timer18_init
; 描述: Timer18初始化函数.
; 参数: none.
; 返回: none.
; 版本: V1.0, 2025-11-12
;========================================================================
F_Timer18_init:
    ANL_XFR T18T17M, #NOT 0xF0      ; 停止计数, 定时模式, 12T模式, 不输出时钟

;   ANL_XFR T18T17CFG, #NOT 0x10    ; 禁止中断
    ORL_XFR T18T17CFG, #0x10        ; 允许中断
;   ORL_XFR T18T17M, #0x10          ; 输出时钟
;   ORL_XFR T18T17M, #(1 SHL 6)     ; 计数模式

    ANL_XFR T18T17M, #NOT (1 SHL 5) ; 12T mode
;   ORL_XFR T18T17M, #(1 SHL 5)     ; 1T mode
    SET_XFR TH18, #HIGH TIM18_RELOAD
    SET_XFR TL18, #LOW  TIM18_RELOAD

    ORL_XFR T18T17M, #(1 SHL 7)     ; 开始运行
    RET

;**************** 中断函数 ***************************************************
F_Timer0_Interrupt: ;Timer0 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈

    CPL     P0.0

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
F_Timer1_Interrupt: ;Timer1 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈

    CPL     P0.1

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
F_Timer2_Interrupt: ;Timer2 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈

    CPL     P0.2

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
F_Timer3_Interrupt: ;Timer3 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈

    CPL     P0.3

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
F_Timer4_Interrupt: ;Timer4 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈

    CPL     P0.4

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
F_Timer56_Interrupt:;Timer5/Timer6 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈
    
    GET_XFR T6T5CFG
    JNB     ACC.3, F_Timer6_Check   ;判断T5IF是否为1
    ANL_XFR T6T5CFG, #NOT 0x08      ;清除T5IF标志位

    CPL     P0.5

F_Timer6_Check:
    GET_XFR T6T5CFG
    JNB     ACC.7, F_Timer56_End    ;判断T6IF是否为1
    ANL_XFR T6T5CFG, #NOT 0x80      ;清除T6IF标志位

    CPL     P0.6

F_Timer56_End:

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
F_Timer78_Interrupt:;Timer7/Timer8 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈
    
    GET_XFR T8T7CFG
    JNB     ACC.3, F_Timer8_Check   ;判断T7IF是否为1
    ANL_XFR T8T7CFG, #NOT 0x08      ;清除T7IF标志位

    CPL     P0.7

F_Timer8_Check:
    GET_XFR T8T7CFG
    JNB     ACC.7, F_Timer78_End    ;判断T8IF是否为1
    ANL_XFR T8T7CFG, #NOT 0x80      ;清除T8IF标志位

    CPL     P2.0

F_Timer78_End:

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
F_Timer910_Interrupt:;Timer9/Timer10 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈
    
    GET_XFR T10T9CFG
    JNB     ACC.3, F_Timer10_Check  ;判断T9IF是否为1
    ANL_XFR T10T9CFG, #NOT 0x08     ;清除T9IF标志位

    CPL     P2.1

F_Timer10_Check:
    GET_XFR T10T9CFG
    JNB     ACC.7, F_Timer910_End   ;判断T10IF是否为1
    ANL_XFR T10T9CFG, #NOT 0x80     ;清除T10IF标志位

    CPL     P2.2

F_Timer910_End:

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
F_Timer11_Interrupt:;Timer11 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈

    CPL     P2.3

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
F_Timer1718_Interrupt:;Timer17/Timer18 中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈
    
    GET_XFR T18T17CFG
    JNB     ACC.3, F_Timer18_Check  ;判断T17IF是否为1
    ANL_XFR T18T17CFG, #NOT 0x08    ;清除T17IF标志位

    CPL     P2.4

F_Timer18_Check:
    GET_XFR T18T17CFG
    JNB     ACC.7, F_Timer1718_End  ;判断T18IF是否为1
    ANL_XFR T18T17CFG, #NOT 0x80    ;清除T18IF标志位

    CPL     P2.5

F_Timer1718_End:

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
    END

