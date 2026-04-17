;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;*************  功能说明    **************

;本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

;使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

;edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

;用STC的MCU的IO方式驱动8位数码管。

;显示效果为: 数码时钟.

;使用Timer0的16位自动重装来产生1ms节拍,程序运行于这个节拍下, 用户修改MCU主时钟频率时,自动定时于1ms.

;左边4位LED显示时间(小时,分钟), 右边最后两位显示按键值.

;行列扫描按键键码为1~8.

;键按下超过1秒后,将以10键/秒的速度提供重键输出. 用户只需要检测KeyCode是否非0来判断键是否按下.

;调整时间键:
;键码1: 小时+.
;键码2: 小时-.
;键码3: 分钟+.
;键码4: 分钟-.

;下载时, 选择时钟 48MHz (用户可自行修改频率).

;******************************************/

$include (../../comm/STC32G144K246.INC)

;/****************************** 用户定义宏 ***********************************/

Fosc_KHz        EQU     48000   ;48000KHz
Timer0_Reload   EQU     (65536 - Fosc_KHz)  ; Timer 0 中断频率, 1000次/秒

STACK_POIRTER   EQU     0D0H    ;堆栈开始地址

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


;*************************** 本地变量声明 **************************/
Flag0           DATA    20H
B_1ms           BIT     Flag0.0 ;   1ms标志

LED8            DATA    30H     ;   显示缓冲 30H ~ 37H
display_index   DATA    38H     ;   显示位索引

usrhour         DATA    39H     ;RTC变量
usrminute       DATA    3AH
usrsecond       DATA    3BH     ;
msecond         DATA    3CH     ; 2 byte

IO_KeyState     DATA    3EH ; IO行列键状态变量
IO_KeyState1    DATA    3FH
IO_KeyHoldCnt   DATA    40H ; IO键按下计时

KeyCode         DATA    41H ; 给用户使用的键码, 1~16为ADC键， 17~32为IO键

cnt10ms         DATA    42H;
cnt50ms         DATA    43H;

;*******************************************************************
;*******************************************************************
    ORG     0000H               ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    F_Main

    ORG     000BH               ;1  Timer0 interrupt
    LJMP    F_Timer0_Interrupt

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

    MOV     P3M1, #00H      ;设置为双向模式
    MOV     P3M0, #00H
    SET_XFR P3PU, #0FFH     ;P3口使能内部上拉电阻

    MOV     SP, #STACK_POIRTER
    MOV     PSW, #0     ;选择第0组R0~R7

;================= 用户初始化程序 ====================================

    MOV     display_index, #0
    MOV     R0, #LED8
    MOV     R2, #8
L_ClearLoop:
    MOV     @R0, #DIS_BLACK     ;上电消隐
    INC     R0
    DJNZ    R2, L_ClearLoop
    
    CLR     TR0
    ORL     AUXR, #(1 SHL 7)    ; Timer0_1T();
    ANL     TMOD, #NOT 04H      ; Timer0_AsTimer();
    ANL     TMOD, #NOT 03H      ; Timer0_16bitAutoReload();
    MOV     TH0, #Timer0_Reload / 256   ;Timer0_Load(Timer0_Reload);
    MOV     TL0, #Timer0_Reload MOD 256
    SETB    ET0         ; Timer0_InterruptEnable();
    SETB    TR0         ; Timer0_Run();
    SETB    EA          ; 打开总中断
    
    MOV     usrhour,   #12 ; 初始化时间值
    MOV     usrminute, #0
    MOV     usrsecond, #0
    LCALL   F_DisplayRTC
    
    MOV     cnt50ms, #50
    MOV     cnt10ms, #10

    CLR     A
    MOV     IO_KeyState, A
    MOV     IO_KeyState1, A
    MOV     IO_KeyHoldCnt, A

    MOV     KeyCode, A      ; 给用户使用的键码, 17~32有效

;=================== 主循环 =========================================
L_Main_Loop:
    JNB     B_1ms,  L_Main_Loop     ;1ms未到
    CLR     B_1ms
    
    MOV     WR6, msecond
    INC     WR6, #1         ;msecond + 1
    MOV     msecond, WR6
    CMP     WR6, #1000
    JC      L_Quit_Check_1000ms  ;if(msecond < 1000), jmp
    MOV     WR6, #0
    MOV     msecond, WR6    ;msecond = 0

    LCALL   F_RTC
    LCALL   F_DisplayRTC
L_Quit_Check_1000ms:
    MOV     WR6, msecond
    CMP     WR6, #500
    JNE     L_Read_IO_Key
    LCALL   F_DisplayRTC    ;小时后的小数点做秒闪

;=================== 50ms扫描一次行列键盘 ============================
L_Read_IO_Key:
    DJNZ    cnt50ms, L_KeyProcess     ; (cnt50ms - 1) != 0, jmp
    MOV     cnt50ms, #50    ;
    LCALL   F_IO_KeyScan    ;50ms扫描一次行列键盘

;=================== 按键处理 =======================================
L_KeyProcess:
    MOV     A, KeyCode
    JZ      L_Main_Loop
                        ;有键按下
    MOV     A, KeyCode
    JNB     ACC.0,L_Quit_K0

    MOV     LED8+0, #1  ; 显示键码
    INC     usrhour     ; usrhour + 1
    MOV     A, usrhour
    CLR     C
    SUBB    A, #24
    JC      L_K0_Display
    MOV     usrhour, #0
L_K0_Display:
    LCALL   F_DisplayRTC
L_Quit_K0:

    MOV     A, KeyCode
    JNB     ACC.1,L_Quit_K1
    MOV     LED8+0, #2  ; 显示键码
    DEC     usrhour    ; usrhour - 1
    MOV     A, usrhour
    CJNE    A, #255, L_K1_Display
    MOV     usrhour, #23
L_K1_Display:
    LCALL   F_DisplayRTC
L_Quit_K1:

    MOV     A, KeyCode
    JNB     ACC.2,L_Quit_K2
    MOV     LED8+0, #3  ; 显示键码
    MOV     usrsecond, #0      ;调整分钟时清除秒
    INC     usrminute  ; usrminute + 1
    MOV     A, usrminute
    CLR     C
    SUBB    A, #60
    JC      L_K2_Display
    MOV     usrminute, #0
L_K2_Display:
    LCALL   F_DisplayRTC
L_Quit_K2:

    MOV     A, KeyCode
    JNB     ACC.3,L_Quit_K3
    MOV     LED8+0, #4  ; 显示键码
    MOV     usrsecond, #0      ;调整分钟时清除秒
    DEC     usrminute  ; usrminute - 1
    MOV     A, usrminute
    CJNE    A, #255, L_K3_Display
    MOV     usrminute, #59
L_K3_Display:
    LCALL   F_DisplayRTC
L_Quit_K3:

    MOV     A, KeyCode
    JB      ACC.4,L_Dis_K4
    JB      ACC.5,L_Dis_K5
    JB      ACC.6,L_Dis_K6
    JB      ACC.7,L_Dis_K7
    LJMP    L_Quit_Key

L_Dis_K4:
    MOV     LED8+0, #5  ; 显示键码
    LJMP    L_Quit_Key

L_Dis_K5:
    MOV     LED8+0, #6  ; 显示键码
    LJMP    L_Quit_Key

L_Dis_K6:
    MOV     LED8+0, #7  ; 显示键码
    LJMP    L_Quit_Key

L_Dis_K7:
    MOV     LED8+0, #8  ; 显示键码
;    LJMP    L_Quit_Key

L_Quit_Key:
    MOV     KeyCode, #0

    LJMP    L_Main_Loop

;//========================================================================
;// 函数: F_DisplayRTC
;// 描述: 显示时钟子程序。
;// 参数: none.
;// 返回: none.
;// 版本: VER1.0
;// 日期: 2025-4-1
;// 备注: 除了ACCC和PSW外, 所用到的通用寄存器都入栈
;//========================================================================
F_DisplayRTC:
    PUSH    B       ;B入栈
    
    MOV     A, usrhour
    MOV     B, #10
    DIV     AB
    MOV     LED8+7, A
    MOV     LED8+6, B
    
    MOV     A, usrminute
    MOV     B, #10
    DIV     AB
    MOV     LED8+5, A;
    MOV     LED8+4, B;

    MOV     WR6, msecond
    CMP     WR6, #500
    JC      L_QuitDisplayRTC    ;if(msecond < 500), jmp
    ORL     LED8+6, #DIS_DOT    ; 小时后的小数点做秒闪
L_QuitDisplayRTC:
    POP     B       ;B出栈
    RET

;//========================================================================
;// 函数: F_RTC
;// 描述: RTC演示子程序。
;// 参数: none.
;// 返回: none.
;// 版本: VER1.0
;// 日期: 2025-4-1
;// 备注: 除了ACCC和PSW外, 所用到的通用寄存器都入栈
;//========================================================================
F_RTC:
    INC     usrsecond      ; usrsecond + 1
    MOV     A, usrsecond
    CLR     C
    SUBB    A,#60
    JC      L_QuitRTC   ; usrsecond >= 60?
    MOV     usrsecond, #0;

    INC     usrminute      ; usrminute + 1
    MOV     A, usrminute
    CLR     C
    SUBB    A,#60
    JC      L_QuitRTC   ; usrminute >= 60?
    MOV     usrminute, #0

    INC     usrhour        ; usrhour + 1
    MOV     A, usrhour
    CLR     C
    SUBB    A,#24
    JC      L_QuitRTC   ; usrhour >= 24?
    MOV     usrhour, #0
L_QuitRTC:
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
    POP     07H     ;R7出栈
    POP     06H     ;R6出栈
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

;//========================================================================
;// 函数: F_DisplayScan
;// 描述: 显示扫描子程序。
;// 参数: none.
;// 返回: none.
;// 版本: VER1.0
;// 日期: 2025-4-1
;// 备注: 除了ACCC和PSW外, 所用到的通用寄存器都入栈
;//========================================================================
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

;**************** 中断函数 ***********************************************
F_Timer0_Interrupt: ;Timer0 1ms中断函数
    PUSH    PSW     ;PSW入栈
    PUSH    ACC     ;ACC入栈

    LCALL   F_DisplayScan   ; 1ms扫描显示一位
    SETB    B_1ms           ; 1ms标志

    POP     ACC     ;ACC出栈
    POP     PSW     ;PSW出栈
    RETI
    
;//========================================================================
    END
