;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;/************* 功能说明    **************

;本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

;使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

;edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

;IO口初始化，端口模式配置，端口输入/输出参考程序。

;下载时, 选择时钟 48MHz (用户可自行修改频率)。

;******************************************/

$include (../../comm/STC32G144K246.INC)

;/************************** 用户定义宏 ****************************/

Fosc_KHz    EQU 48000   ;48000KHz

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
    ORG     0000H           ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    MAIN

    ORG     0400H           ;编译器自动定义到 0FF0400H 地址
MAIN:
    MOV     CKCON,#00H      ;提高访问XRAM速度
    ORL     P_SW2,#080H     ;使能访问XFR

    MOV     P0M1, #00H      ;设置为推挽输出
    MOV     P0M0, #0FFH
    MOV     P1M1, #080H     ;设置为推挽输出,P17高阻输入(P13与P17邦定在一起，它们不能同时输出，避免输出不同电平产生大电流)
    MOV     P1M0, #07FH
    MOV     P2M1, #00H      ;设置为推挽输出
    MOV     P2M0, #0FFH
    MOV     P3M1, #00H      ;设置为推挽输出
    MOV     P3M0, #0FFH
    MOV     P4M1, #00H      ;设置为推挽输出
    MOV     P4M0, #0FFH
    MOV     P5M1, #010H     ;设置为推挽输出,P54高阻输入
    MOV     P5M0, #0EFH
    MOV     P6M1, #00H      ;设置为推挽输出
    MOV     P6M0, #0FFH
    MOV     P7M1, #00H      ;设置为推挽输出
    MOV     P7M0, #0FFH

    SET_XFR P8M1, #0C0H     ;设置P86,P87高阻输入
    SET_XFR P8M0, #00H
    SET_XFR P9M1, #00H      ;设置为推挽输出
    SET_XFR P9M0, #0FFH
    SET_XFR PAM1, #0FFH ;   设置为开漏模式
    SET_XFR PAM0, #0FFH
    SET_XFR PBM1, #00H      ;设置为推挽输出
    SET_XFR PBM0, #0FFH

    SET_XFR PAPU, #0BFH     ;设置开漏模式后，需要使能上拉电阻才能输出高电平

    CLR     P4.1            ;P0~P7口按照传统51方式进行位操作
L_MainLoop:
    MOV     P0, #00H        ;P0~P7口按照赋值内容输出电平

    SET_XFR P9OUT, #00H     ;P8~PB口按照赋值内容输出电平

    SET_XFR PACLRB, #055H   ;P8~PB口写1的位输出低电平

    SETB    P4.6            ;实验箱上P4.6与P8.7相连
    GET_XFR P8IN            ;读取P8口电平到ACC
    JNB     ACC.7, Read1_Low;判断P8.7是否为1
    SETB    P4.7
    JMP     Read1_End
Read1_Low:
    CLR     P4.7
Read1_End:

    MOV     A, #250         ;延时250ms
    LCALL   F_delay_ms
    LCALL   F_delay_ms

    MOV     P0, #0FFH       ;P0~P7口按照赋值内容输出电平

    SET_XFR P9OUT, #0FFH    ;P8~PB口按照赋值内容输出电平

    SET_XFR PASETB, #055H   ;P8~PB口写1的位输出高电平

    CLR     P4.6            ;实验箱上P4.6与P8.7相连
    GET_XFR P8IN            ;读取P8口电平到ACC
    JNB     ACC.7, Read2_Low;判断P8.7是否为1
    SETB    P4.7
    JMP     Read2_End
Read2_Low:
    CLR     P4.7
Read2_End:

    MOV     A, #250         ;延时250ms
    LCALL   F_delay_ms
    LCALL   F_delay_ms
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

