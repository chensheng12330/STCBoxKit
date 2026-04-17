;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;/************* 功能说明    **************

;本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

;使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

;edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

;通过P5.4口输出PWM驱动无源蜂鸣器.

;行列扫描按键每个按键按下后蜂鸣器响一下.

;下载时, 选择时钟 48MHz (用户可自行修改频率).

;******************************************/

$include (../../comm/STC32G144K246.INC)

;/************************** 用户定义宏 ****************************/

Fosc_KHz        EQU     48000   ;48000KHz

STACK_POIRTER   EQU     0D0H    ;堆栈开始地址

Timer0_Reload   EQU     (65536 - Fosc_KHz)  ; Timer 0 中断频率, 1000次/秒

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

B_1ms           BIT     20H.0   ; 1ms标志

KeyCode         DATA    38H ; 给用户使用的键码, 1~16为ADC键， 17~32为IO键
cnt50ms         DATA    39H

IO_KeyState     DATA    3AH ; IO行列键状态变量
IO_KeyState1    DATA    3BH
IO_KeyHoldCnt   DATA    3CH ; IO键按下计时

;*******************************************************************
;*******************************************************************
    ORG     0000H               ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    F_Main

    ORG     000BH               ;1  Timer0 interrupt
    LJMP    F_Timer0_Interrupt

;******************** 主程序 **************************/
    ORG     0400H           ;编译器自动定义到 0FF0400H 地址
F_Main:
    MOV     CKCON,#00H      ;提高访问XRAM速度
    ORL     P_SW2,#080H     ;使能访问XFR

    MOV     P5M1, #00H      ;P5.4设置为推挽输出
    MOV     P5M0, #010H

    MOV     P3M1, #00H      ;设置为双向模式
    MOV     P3M0, #00H
    SET_XFR P3PU, #0FFH     ;P3口使能内部上拉电阻

    MOV     SP, #STACK_POIRTER
    MOV     PSW, #0
    USING   0       ;选择第0组R0~R7

;================= 用户初始化程序 ====================================

    CLR     TR0
    ORL     AUXR, #(1 SHL 7)    ; Timer0_1T();
    ANL     TMOD, #NOT 04H      ; Timer0_AsTimer();
    ANL     TMOD, #NOT 03H      ; Timer0_16bitAutoReload();
    MOV     TH0, #Timer0_Reload / 256   ;Timer0_Load(Timer0_Reload);
    MOV     TL0, #Timer0_Reload MOD 256
    SETB    ET0         ; Timer0_InterruptEnable();
    SETB    TR0         ; Timer0_Run();
    
    LCALL   F_PWM_Init  ; PWM初始化
    SETB    EA          ; 打开总中断

    MOV     cnt50ms, #50
    CLR     A
    MOV     IO_KeyState, A
    MOV     IO_KeyState1, A
    MOV     IO_KeyHoldCnt, A
    MOV     KeyCode, A      ; 给用户使用的键码, 17~32有效

;=================== 主循环 ==================================
L_Main_Loop:
    JNB     B_1ms,  L_Main_Loop     ;1ms未到
    CLR     B_1ms

    MOV     A, KeyCode
    JZ      L_Read_IO_Key

    SET_XFR PWMB_ENO, #04H      ;使能 PWM6 输出

    MOV     A, #250
    LCALL   F_delay_ms          ;蜂鸣器响250ms

    SET_XFR PWMB_ENO, #00H      ;禁止 PWM6 输出

    MOV     KeyCode, #0

;======================= 50ms扫描一次行列键盘 ==============================
L_Read_IO_Key:
    DJNZ    cnt50ms, L_Main_Loop     ; (cnt50ms - 1) != 0, jmp
    MOV     cnt50ms, #50    ;
    LCALL   F_IO_KeyScan    ;50ms扫描一次行列键盘

    LJMP    L_Main_Loop

;========================================================================
; 函数: F_PWM_Init
; 描述: PWM初始化程序.
; 参数: none
; 返回: none.
; 版本: V1.0, 2021-3-3
;========================================================================
F_PWM_Init:
    SET_XFR PWMB_CCER1, #00H    ;写 CCMRx 前必须先清零 CCxE 关闭通道
    SET_XFR PWMB_CCMR2, #030H
    SET_XFR PWMB_CCER1, #10H    ;配置通道输出使能和极性

    SET_XFR PWMB_ARRH, #7       ;设置周期时间
    SET_XFR PWMB_ARRL, #0FFH

    SET_XFR PWMB_ENO, #04H      ;使能 PWM6 输出
    SET_XFR PWMB_PS, #04H       ;高级 PWM 通道输出脚选择位, P54

    SET_XFR PWMB_BKR, #080H     ;使能主输出
    ORL_XFR PWMB_CR1, #01H      ;开始计时

    MOV     A, #250
    LCALL   F_delay_ms          ;上电蜂鸣器响500ms
    LCALL   F_delay_ms

    SET_XFR PWMB_ENO, #00H      ;禁止 PWM6 输出

    RET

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

;/*****************************************************
;    行列键扫描程序

;    Y    P32      P33      P34      P35
;          |        |        |        |
;X         |        |        |        |
;P36 ---- K00 ---- K01 ---- K02 ---- K03 ----
;          |        |        |        |
;P37 ---- K04 ---- K05 ---- K06 ---- K07 ----
;          |        |        |        |
;******************************************************/


T_KeyTable:  DB 0,1,2,0,3,0,0,0,4,0,0,0,0,0,0,0

F_IO_KeyDelay:
    PUSH    03H     ;R3入栈
    MOV     R3, #60
    DJNZ    R3, $   ; (n * 4) T
    POP     03H     ;R3出栈
    RET

F_IO_KeyScan:   ;50ms call
    PUSH    06H     ;R6入栈
    PUSH    07H     ;R7入栈

    MOV     R6, IO_KeyState1    ; 保存上一次状态
    
    CLR     P36
    LCALL   F_IO_KeyDelay       ;delay about 250T
    MOV     R7, P3
    ANL     R7, #03CH
    SRL     R7
    SRL     R7
    MOV     IO_KeyState1, R7
    SETB    P36
    
    CLR     P37
    LCALL   F_IO_KeyDelay       ;delay about 250T
    MOV     R7, P3
    ANL     R7, #03CH
    SLL     R7
    SLL     R7
    ORL     R7,IO_KeyState1
    MOV     IO_KeyState1, R7
    SETB    P37

    XRL     IO_KeyState1, #0FFH     ; IO_KeyState1 ^= 0xff; 取反

    MOV     A, R6                   ;if(j == IO_KeyState1), 连续两次读相等
    CJNE    A, IO_KeyState1, L_QuitCheckIoKey   ;不相等, jmp
    
    MOV     R6, IO_KeyState     ;暂存IO_KeyState
    MOV     IO_KeyState, IO_KeyState1
    MOV     A, IO_KeyState
    JZ      L_NoIoKeyPress      ; if(IO_KeyState != 0), 有键按下

    MOV     A, R6   
    JZ      L_CalculateIoKey    ;if(R6 == 0)    F0 = 1; 第一次按下
    MOV     A, R6   
    CJNE    A, IO_KeyState, L_QuitCheckIoKey    ; if(j != IO_KeyState), jmp
    
    INC     IO_KeyHoldCnt   ; if(++IO_KeyHoldCnt >= 20),    1秒后重键
    MOV     A, IO_KeyHoldCnt
    CJNE    A, #20, L_QuitCheckIoKey
    MOV     IO_KeyHoldCnt, #18;
L_CalculateIoKey:
    MOV     A, IO_KeyState
    MOV     KeyCode, A
    SJMP    L_QuitCheckIoKey
    
L_NoIoKeyPress:
    MOV     IO_KeyHoldCnt, #0

L_QuitCheckIoKey:
;    MOV     P0, #0xFF
    POP     07H     ;R7出栈
    POP     06H     ;R6出栈
    RET

;**************** 中断函数 ***************************************************

F_Timer0_Interrupt: ;Timer0 1ms中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈

    SETB    B_1ms           ; 1ms标志

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI

;========================================================================
    END

