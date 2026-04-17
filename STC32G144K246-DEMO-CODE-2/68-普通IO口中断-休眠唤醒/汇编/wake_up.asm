;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;*************  功能说明    **************

; 本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

; 使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

; edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

; 显示效果为: 上电后跑马灯显示2秒, 然后进入睡眠模式.

; 按板上的P32、P33、P34、P35按键唤醒, 继续显示2秒后再进入睡眠模式.

; 下载时, 选择时钟 48MHz (用户可自行修改频率).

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

;*************************** 本地变量声明 **************************/

msecond     DATA    39H     ;

;*******************************************************************
;*******************************************************************
    ORG     0000H               ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    F_Main

    ORG     0143H               ;P3 口中断入口地址
    LJMP    F_P3_Interrupt      

;*******************************************************************
;*******************************************************************


;******************** 主程序 **************************/
    ORG     0400H           ;编译器自动定义到 0FF0400H 地址
F_Main:
    MOV     CKCON,#00H      ;提高访问XRAM速度
    ORL     P_SW2,#080H     ;使能访问XFR

    MOV     P0M1, #00H      ;设置为推挽输出
    MOV     P0M0, #0FFH
    MOV     P3M1, #03CH     ;设置P3.5~P3.2为高阻输入
    MOV     P3M0, #00H
    MOV     P4M1, #00H      ;设置P4.7,P4.1为推挽输出
    MOV     P4M0, #082H
    
    ORL_XFR P3PU, #03CH     ;使能P3.5~P3.2内部上拉电阻

    MOV     SP, #STACK_POIRTER
    MOV     PSW, #0
    USING   0       ;选择第0组R0~R7

;================= 用户初始化程序 ====================================
    CLR     P4.1        ;LED Power On

    ;PnIM2,PnIM1,PnIM0  000:下降沿中断; 001:上升沿中断; 010:低电平中断; 011:高电平中断; 100:边沿中断
    SET_XFR P3IM0, #00H     ;下降沿中断
    SET_XFR P3IM1, #00H
    SET_XFR P3IM2, #00H
    SET_XFR P3INTE, #03CH   ;使能 P3.2~P3.5 口中断
    SET_XFR P3WKUE, #03CH   ;使能 P3.2~P3.5 口中断唤醒
    SET_XFR P3INTF, #00H    ;清中断标志

    MOV     R4, #0XFE
    SETB    EA      ;允许总中断

;=================== 主循环 ==================================
L_MainLoop:
    MOV     A, #100         ;延时100ms
    LCALL   F_delay_ms  

    ;跑马灯指示工作状态
    MOV     P0,R4
    MOV     A,R4
    RL      A
    MOV     R4,A

    ;2秒后MCU进入休眠状态
    MOV     WR6, msecond
    INC     WR6, #1         ;msecond + 1
    MOV     msecond, WR6
    CMP     WR6, #20
    JC      L_MainLoop      ;2秒后睡眠
    MOV     WR6, #0
    MOV     msecond, WR6    ;msecond = 0

    MOV     P0,#0xff    ;关闭显示，省电

    ORL     PCON, #0x02     ;Sleep
    NOP
    NOP
    NOP
    NOP
    NOP
    NOP
    NOP

    LJMP    L_MainLoop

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
; 函数: F_P3_Interrupt
; 描述: P3中断函数.
; 参数: none.
; 返回: none.
; 版本: VER1.0
; 日期: 2025-1-10
; 备注: 所用到的通用寄存器都入栈保护, 退出时恢复原来数据不改变.
;========================================================================
F_P3_Interrupt:
    PUSH    01H     ;入栈R1
    PUSH    04H     ;入栈R4
    PUSH    05H     ;入栈R5
    PUSH    06H     ;入栈R6
    PUSH    07H     ;入栈R7

    SET_XFR P3INTF, #00H    ;清中断标志

    POP     07H     ;出栈R7
    POP     06H     ;出栈R6
    POP     05H     ;出栈R5
    POP     04H     ;出栈R4
    POP     01H     ;出栈R1
    RETI
    
;========================================================================

    END

