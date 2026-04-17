;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;*************  功能说明    **************

; 本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

; 使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

; edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

; 用STC的MCU的IO方式驱动8位数码管。

; 显示效果为: 显示秒计数, 5秒后不喂狗, 等复位.

; 下载时, 选择时钟 48MHz (用户可自行修改频率).

;******************************************

$include (../../comm/STC32G144K246.INC)

;/************************** 用户定义宏 ****************************/

Fosc_KHz        EQU     48000   ;48000KHz

STACK_POIRTER   EQU     0D0H    ; 堆栈开始地址

DIS_DOT         EQU     020H
DIS_BLACK       EQU     010H
DIS_            EQU     011H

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

;WDT_CONTR DATA 0xC1     ;Watch-Dog-Timer Control register
;                                      7     6     5      4       3      2   1   0     Reset Value
;                                  WDT_FLAG  -  EN_WDT CLR_WDT IDLE_WDT PS2 PS1 PS0    xx00,0000
D_WDT_FLAG      EQU (1 SHL 7)
D_EN_WDT        EQU (1 SHL 5)
D_CLR_WDT       EQU (1 SHL 4)   ;auto clear
D_IDLE_WDT      EQU (1 SHL 3)   ;WDT counter when Idle
D_WDT_SCALE_2   EQU 0
D_WDT_SCALE_4   EQU 1
D_WDT_SCALE_8   EQU 2       ;T=393216*N/fo
D_WDT_SCALE_16  EQU 3
D_WDT_SCALE_32  EQU 4
D_WDT_SCALE_64  EQU 5
D_WDT_SCALE_128 EQU 6
D_WDT_SCALE_256 EQU 7
        
;*************************** 本地变量声明 **************************/
LED8            DATA    30H     ; 显示缓冲 30H ~ 37H
display_index   DATA    38H     ; 显示位索引

msecond         DATA    39H     ;
tes_cnt         DATA    3BH     ; 测试用的计数变量

;*******************************************************************
;*******************************************************************
    ORG     0000H               ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    F_Main

;*******************************************************************
;*******************************************************************


;******************** 主程序 **************************/
    ORG     0400H           ;编译器自动定义到 0FF0400H 地址
F_Main:
    MOV     CKCON,#00H      ;提高访问XRAM速度
    ORL     P_SW2,#080H     ;使能访问XFR

    MOV     P0M1, #00H      ;设置为推挽输出
    MOV     P0M0, #0FFH
    SET_XFR PAM1, #00H      ;设置为推挽输出
    SET_XFR PAM0, #0FFH

    MOV     SP, #STACK_POIRTER
    MOV     PSW, #0
    USING   0       ;选择第0组R0~R7

;================= 用户初始化程序 ====================================
    MOV     A, #00000100B        ;设置看门狗复位需要检测P3.2的状态，否则看门狗复位后进入USB下载模式
    MOV     WR6, #WORD0 RSTFLAG
    MOV     WR4, #WORD2 RSTFLAG
    MOV     @DR4, R11

    MOV     display_index, #0
    MOV     R0, #LED8
    MOV     R2, #8
L_ClearLoop:
    MOV     @R0, #DIS_BLACK     ;上电消隐
    INC     R0
    DJNZ    R2, L_ClearLoop

    MOV     tes_cnt, #0
    MOV     LED8+0, tes_cnt

;=================== 主循环 =========================================
L_MainLoop:
    MOV     A, #1           ;延时1ms
    LCALL   F_delay_ms  
    LCALL   F_DisplayScan

    MOV     A, tes_cnt
    CLR     C
    SUBB    A, #6   ; if(tes_cnt <= 5)  //5秒后不喂狗, 将复位,
    JNC     L_QuitWatchDog
    MOV     WDT_CONTR, #(D_EN_WDT + D_CLR_WDT + D_WDT_SCALE_16) ; 喂狗
L_QuitWatchDog:
    MOV     WR6, msecond
    INC     WR6, #1         ;msecond + 1
    MOV     msecond, WR6
    CMP     WR6, #1000
    JC      L_MainLoop      ;if(msecond < 1000), jmp
    MOV     WR6, #0
    MOV     msecond, WR6    ;msecond = 0

    INC     tes_cnt     ; 测试计数+1
    MOV     LED8+0, tes_cnt ;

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

; *********************** 显示相关程序 ****************************************
T_Display:                      ;标准字库
;    0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
DB  03FH,006H,05BH,04FH,066H,06DH,07DH,007H,07FH,06FH,077H,07CH,039H,05EH,079H,071H
;  black  -    H    J    K    L    N    o    P    U    t    G    Q    r    M    y
DB  000H,040H,076H,01EH,070H,038H,037H,05CH,073H,03EH,078H,03dH,067H,050H,037H,06EH
;    0.   1.   2.   3.   4.   5.   6.   7.   8.   9.   -1
DB  0BFH,086H,0DBH,0CFH,0E6H,0EDH,0FDH,087H,0FFH,0EFH,046H

T_COM:
DB  001H,002H,004H,008H,010H,020H,040H,080H     ;   位码

;========================================================================
; 函数: F_DisplayScan
; 描述: 显示扫描子程序。
; 参数: none.
; 返回: none.
; 版本: VER1.0
; 日期: 2013-4-1
; 备注: 除了ACCC和PSW外, 所用到的通用寄存器都入栈
;========================================================================
F_DisplayScan:
    PUSH    DPH     ;DPH入栈
    PUSH    DPL     ;DPL入栈
    PUSH    00H     ;R0 入栈
    
    MOV     DPTR, #T_COM
    MOV     A, display_index
    MOVC    A, @A+DPTR
    CPL     A
    SET_XFR PAOUT,ACC
    
    MOV     DPTR, #T_Display
    MOV     A, display_index
    ADD     A, #LED8
    MOV     R0, A
    MOV     A, @R0
    MOVC    A, @A+DPTR
    CPL     A
    MOV     P0,A

    INC     display_index
    MOV     A, display_index
    ANL     A, #0F8H            ; if(display_index >= 8)
    JZ      L_QuitDisplayScan
    MOV     display_index, #0;  ;8位结束回0
    
L_QuitDisplayScan:
    POP     00H     ;R0 出栈
    POP     DPL     ;DPL出栈
    POP     DPH     ;DPH出栈
    RET

;========================================================================
    END
