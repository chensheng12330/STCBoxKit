;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;/************* 功能说明    **************

;本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

;使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

;edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

;用户可以在宏定义中改变主时钟频率，以及PWMx_PSCR分频改变PWM时钟频率. 范围 8MHz ~ 33MHz.

;红外接收程序。模拟市场上用量最大的NEC的编码。

;用户可以在宏定义中指定用户码.

;使用PWM4产生38KHz载波, 1/3占空比, 每个38KHZ周期发射管发射9us,关闭16.3us.

;使用开发板上的16个ADC按键.

;当键按下, 第一帧为数据, 后面的帧为重复帧,不带数据, 具体定义请自行参考NEC的编码资料.

;键释放后, 停止发送.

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


;***************************** IO口定义 ****************************/

P_IR_TX   BIT P3.4  ;定义红外发送端口

;*************************** 本地变量声明 **************************/

ADC_KeyState    DATA    30H ; ADC键状态变量
ADC_KeyState1   DATA    31H
ADC_KeyState2   DATA    32H
ADC_KeyState3   DATA    33H
ADC_KeyHoldCnt  DATA    34H ; ADC键按下计时

KeyCode         DATA    35H ; 给用户使用的键码

/*************  红外发送相关变量    **************/
#define User_code   0xFF00      //定义红外用户码

FLAG0       DATA    0x20
B_Space     BIT     FLAG0.0 ;发送空闲(延时)标志

tx_cnt      DATA    0x36    ;发送或空闲的脉冲计数(等于38KHZ的脉冲数，对应时间), 红外频率为38KHZ, 周期26.3us
TxTime      DATA    0x38    ;发送时间

;*******************************************************************
;*******************************************************************
    ORG     0000H               ;程序复位入口，编译器自动定义到 0FF0000H 地址
    LJMP    F_Main

    ORG     00D3H               ;26  PWMA interrupt
    LJMP    F_PWMA_Interrupt

;******************** 主程序 **************************/
    ORG     0400H           ;编译器自动定义到 0FF0400H 地址
F_Main:
    MOV     CKCON,#00H      ;提高访问XRAM速度
    ORL     P_SW2,#080H     ;使能访问XFR

    MOV     P3M1, #00H      ;P3.4设置为推挽输出
    MOV     P3M0, #010H

    MOV     P1M1, #020H     ;P1.5设置为高阻输入(ADC5)
    MOV     P1M0, #00H
    ANL_XFR P1IE, #NOT 020H ;禁止ADC口数字信号输入，避免产生漏电流增加功耗

    MOV     SP, #STACK_POIRTER
    MOV     PSW, #0
    USING   0       ;选择第0组R0~R7

;================= 用户初始化程序 ====================================

    SET_XFR ADCTIM, #03FH       ; 设置 ADC 内部时序，ADC采样时间建议设最大值
    MOV     ADCCFG, #02FH       ; 设置转换结果右对齐模式， ADC 时钟为系统时钟/2/16
    MOV     ADC_CONTR, #080H    ; 使能 ADC 模块

    LCALL   F_PWM_Init      ;初始化PWM
    SETB    P_IR_TX
    
    SETB    EA              ;打开总中断
    
    MOV     KeyCode, #0

;=================== 主循环 ==================================
L_Main_Loop:
    MOV     A, #30
    LCALL   F_delay_ms      ;延时30ms
    MOV     A, #5
    LCALL   F_Get_ADC12bitResult    ;ACC - 通道0~15, 查询方式做一次ADC, 返回值(R6 R7)就是ADC结果, == 4096 为错误
    MOV     A, R6
    ANL     A, #0F0H
    JNZ     L_Main_Loop             ; adc >= 4096, 错误
    LCALL   F_CalculateAdcKey       ; 计算按键, (R6 R7) == adc, 返回值在R4 R5.

    MOV     A, KeyCode
    JZ      L_Main_Loop     ;无键循环
    MOV     TxTime, #0      ;
                            ;一帧数据最小长度 = 9 + 4.5 + 0.5625 + 24 * 1.125 + 8 * 2.25 = 59.0625 ms
                            ;一帧数据最大长度 = 9 + 4.5 + 0.5625 + 8 * 1.125 + 24 * 2.25 = 77.0625 ms
    MOV     WR6, #342       ;对应9ms，同步头        9ms
    LCALL   F_IR_TxPulse

    MOV     WR6, #171       ;对应4.5ms，同步头间隔  4.5ms
    LCALL   F_IR_TxSpace

    MOV     WR6, #21        ;发送脉冲           0.5625ms
    LCALL   F_IR_TxPulse

    MOV     A, #LOW  User_code  ;发用户码低字节
    LCALL   F_IR_TxByte
    MOV     A, #HIGH User_code  ;发用户码高字节
    LCALL   F_IR_TxByte
    MOV     A, KeyCode          ;发数据
    LCALL   F_IR_TxByte
    MOV     A, KeyCode          ;发数据反码
    CPL     A
    LCALL   F_IR_TxByte

    MOV     A, TxTime
    CMP     R11, #56      ;一帧按最大77ms发送, 不够的话,补偿时间      108ms
    JNC     L_ADJ_Time

    CLR     c
    MOV     A, #56
    SUBB    A, TxTime
    MOV     TxTime, A
    RRC     A
    RRC     A
    RRC     A
    ANL     A, #0x1F
    ADD     A, TxTime
    LCALL   F_delay_ms      ;TxTime = 56 - TxTime;  TxTime = TxTime + TxTime / 8;   delay_ms(TxTime);
L_ADJ_Time:
    MOV     A, #31          ;delay_ms(31)
    LCALL   F_delay_ms
        
L_WaitKeyRelease:
    MOV     A, ADC_KeyState
    JZ      L_ClearKeyCode

                            ;键未释放, 发送重复帧(无数据)
    MOV     WR6, #342       ;对应9ms，同步头        9ms
    LCALL   F_IR_TxPulse

    MOV     WR6, #86        ;对应2.25ms，同步头间隔 2.25ms
    LCALL   F_IR_TxSpace

    MOV     WR6, #21        ;发送脉冲           0.5625ms
    LCALL   F_IR_TxPulse

    MOV     A, #96          ;delay_ms(96)
    LCALL   F_delay_ms
    MOV     A, #5
    LCALL   F_Get_ADC12bitResult    ;ACC - 通道0~15, 查询方式做一次ADC, 返回值(R6 R7)就是ADC结果, == 4096 为错误
    MOV     A, R6
    ANL     A, #0F0H
    JNZ     L_WaitKeyRelease        ; adc >= 4096, 错误
    LCALL   F_CalculateAdcKey       ; 计算按键, (R6 R7) == adc, 返回值在R4 R5.

    SJMP    L_WaitKeyRelease

L_ClearKeyCode:
    LCALL   F_IR_TxOff          ;发送结束，关闭红外发射
    MOV     KeyCode, #0

    LJMP    L_Main_Loop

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
; 函数: F_Get_ADC12bitResult
; 描述: 查询法读一次ADC结果.
; 参数: ACC: 选择要转换的ADC.
; 返回: (R6 R7) = 12位ADC结果.
; 版本: V1.0, 2020-11-09
;========================================================================
F_Get_ADC12bitResult:   ;ACC - 通道0~7, 查询方式做一次ADC, 返回值(R6 R7)就是ADC结果, == 4096 为错误
    MOV     R7, A           //channel
    MOV     A, ADC_CONTR        ;ADC_CONTR = (ADC_CONTR & 0xd0) | ADC_START | channel; 
    ANL     A, #0D0H
    ORL     A, #40H
    ORL     A, R7
    MOV     ADC_CONTR, A
    NOP
    NOP
    NOP
    NOP

L_WaitAdcLoop:
    MOV     A, ADC_CONTR
    JNB     ACC.5, L_WaitAdcLoop

    ANL     ADC_CONTR, #NOT 020H    ;清除完成标志

    MOV     A, ADC_RES      ;12位AD结果的高4位放ADC_RES的低4位，低8位在ADC_RESL。
    ANL     A, #0FH
    MOV     R6, A
    MOV     R7, ADC_RESL

L_QuitAdc:
    RET

;/***************** ADC键盘计算键码 *****************************
;电路和软件算法设计: Coody
;本ADC键盘方案在很多实际产品设计中, 验证了其稳定可靠, 即使按键使用导电膜,都很可靠.
;16个键,理论上各个键对应的ADC值为 (4096 / 16) * k = 256 * k, k = 1 ~ 16, 特别的, k=16时,对应的ADC值是4095.
;但是实际会有偏差,则判断时限制这个偏差, ADC_OFFSET为+-偏差, 则ADC值在 (256*k-ADC_OFFSET) 与 (256*k+ADC_OFFSET)之间为键有效.
;间隔一定的时间,就采样一次ADC,比如10ms.
;为了避免偶然的ADC值误判, 或者避免ADC在上升或下降时误判, 使用连续3次ADC值均在偏差范围内时, ADC值才认为有效.
;以上算法, 能保证读键非常可靠.
;**********************************************/
ADC_OFFSET  EQU 64
F_CalculateAdcKey:      //R6 R7为输入的ADC值 (u16 adc)
    PUSH    02H     ;R2入栈
    PUSH    03H     ;R3入栈
    PUSH    04H     ;R4入栈
    PUSH    05H     ;R5入栈
    PUSH    DPH     ;DPH入栈
    PUSH    DPL     ;DPL入栈
    
    CMP     WR6, #(256 - ADC_OFFSET)
    JNC     L_ADC_MoreThanOffset
    MOV     ADC_KeyState, #0    ;   if(adc < (256-ADC_OFFSET)), 键状态归0
    MOV     ADC_KeyHoldCnt, #0  ;

L_ADC_MoreThanOffset:
    MOV     WR4, #0100H      ;j = 256
    MOV     R10, #1
L_CheckAdcKeyLoop:
    MOV     WR2, WR4
    SUB     WR2, #ADC_OFFSET
    CMP     WR2, WR6
    JG      L_CheckNextAdcKey ;adc < (j - ADC_OFFSET)
    MOV     WR2, WR4
    ADD     WR2, #ADC_OFFSET
    CMP     WR2, WR6
    JNC     L_CheckAdcKeyEnd ;(adc >= (j - ADC_OFFSET)) && (adc <= (j + ADC_OFFSET))
L_CheckNextAdcKey:
    ADD     WR4, #0100H      ;j = j + 256

    INC     R10, #1
    CMP     R10, #010H
    JLE     L_CheckAdcKeyLoop

L_CheckAdcKeyEnd:
    MOV     ADC_KeyState3, ADC_KeyState2
    MOV     ADC_KeyState2, ADC_KeyState1
    MOV     R11, R10
    CLR     C
    SUBB    A, #17
    JC      L_AdcKeyIsOk
    MOV     ADC_KeyState1, #0   ;if(i > 16) KeyState1 = 0;  //键无效
    LJMP    L_QuitCheckAdcKey

L_AdcKeyIsOk:       ;键有效
    MOV     ADC_KeyState1, R10
    MOV     A, ADC_KeyState3
    CJNE    A, ADC_KeyState2, L_QuitCheckAdcKey     ;if (KeyState3 != KeyState2)
    CJNE    A, ADC_KeyState1, L_QuitCheckAdcKey     ;if (KeyState3 != KeyState1)
    JZ      L_QuitCheckAdcKey                   ;if (KeyState3 == 0)

    MOV     A, ADC_KeyState
    JNZ     L_NotFirstCheck ;不是第一次检测到, jmp
    MOV     KeyCode,  R10    ; 保存键码
    MOV     ADC_KeyState, R10   ; 保存键状态
    MOV     ADC_KeyHoldCnt, #0  ; 清除键按着的时间计数
L_NotFirstCheck:

;    MOV     A, ADC_KeyState
;    XRL     R11, R10
;    JNZ     L_NotCheckAdcKeySame
;                ;if(KeyState == i)  //连续检测到同一键按着
;    INC     ADC_KeyHoldCnt
;    MOV     A, ADC_KeyHoldCnt
;    CJNE    A, #100, L_QuitCheckAdcKey  ;if(++KeyHoldCnt >= 100)    //按下1秒后,以10次每秒的速度Repeat Key
;    MOV     ADC_KeyHoldCnt, #90     ;按下1秒后,以10次每秒的速度Repeat Key
;    MOV     KeyCode, R10         ; 保存键码
;    SJMP    L_QuitCheckAdcKey
;L_NotCheckAdcKeySame:
;    MOV     ADC_KeyHoldCnt, #0  ;   按下时间计数归0

L_QuitCheckAdcKey:
    POP     DPL     ;DPL出栈
    POP     DPH     ;DPH出栈
    POP     05H     ;R5出栈
    POP     04H     ;R4出栈
    POP     03H     ;R3出栈
    POP     02H     ;R2出栈
    RET

;========================================================================
; 函数: F_IR_TxPulse
; 描述: 发送脉冲函数.
; 参数: tx_cntH, tx_cntL: 要发送的38K周期数
; 返回: none.
; 版本: V1.0, 2025-11-22
;========================================================================
F_IR_TxPulse:
    MOV     tx_cnt, WR6
    CLR     B_Space

    SET_XFR PWMA_CCER2, #00H    ;写 CCMRx 前必须先清零 CCxE 关闭通道
    SET_XFR PWMA_CCMR4, #060H   ;设置 PWM4 模式1 输出
    SET_XFR PWMA_CCER2, #030H   ;使能 CC4E 通道, 低电平有效
    SET_XFR PWMA_IER, #010H     ;使能捕获/比较 4 中断

    JNB     B_Space, $   ;等待结束
    RET

;========================================================================
; 函数: F_IR_TxSpace
; 描述: 发送空闲函数.
; 参数: tx_cntH, tx_cntL: 要发送的38K周期数
; 返回: none.
; 版本: V1.0, 2025-11-22
;========================================================================
F_IR_TxSpace:
    MOV     tx_cnt, WR6
    CLR     B_Space

    SET_XFR PWMA_CCER2, #00H    ;写 CCMRx 前必须先清零 CCxE 关闭通道
    SET_XFR PWMA_CCMR4, #040H   ;设置 PWM4 强制为无效电平
    SET_XFR PWMA_CCER2, #030H   ;使能 CC4E 通道, 低电平有效
    SET_XFR PWMA_IER, #010H     ;使能捕获/比较 4 中断

    JNB     B_Space, $   ;等待结束
    RET

;========================================================================
; 函数: F_IR_TxOff
; 描述: 发送结束函数.
; 参数: none
; 返回: none.
; 版本: V1.0, 2024-10-10
;========================================================================
F_IR_TxOff:
    SET_XFR PWMA_CCER2, #00H    ;写 CCMRx 前必须先清零 CCxE 关闭通道
    SET_XFR PWMA_CCMR4, #050H   ;设置 PWM4 强制为有效电平
    SET_XFR PWMA_CCER2, #030H   ;使能 CC4E 通道, 低电平有效
    RET

;========================================================================
; 函数: F_IR_TxByte
; 描述: 发送一个字节函数.
; 参数: ACC: 要发送的字节
; 返回: none.
; 版本: V1.0, 2025-11-22
;========================================================================
F_IR_TxByte:
    PUSH    AR2
    PUSH    AR3

    MOV     R2, #8
    MOV     R3, A
L_IR_TxByteLoop:
    MOV     A, R3
    JNB     ACC.0, L_IR_TxByte_0
    MOV     WR6, #63        ;发送数据1
    LCALL   F_IR_TxSpace
    INC     TxTime          ;TxTime += 2;   //数据1对应 1.6875 + 0.5625 ms
    INC     TxTime
    SJMP    L_IR_TxByte_Pause
L_IR_TxByte_0:
    MOV     WR6, #21        ;发送数据0
    LCALL   F_IR_TxSpace
    INC     TxTime          ;数据0对应 0.5625 + 0.5625 ms
L_IR_TxByte_Pause:
    MOV     WR6, #21        ;发送脉冲
    LCALL   F_IR_TxPulse    ;脉冲都是0.5625ms
    MOV     A, R3
    RR      A               ;下一个位
    MOV     R3, A
    DJNZ    R2, L_IR_TxByteLoop
    POP     AR3
    POP     AR2
    
    RET

;========================================================================
; 函数: F_PWM_Init
; 描述: PWM初始化程序.
; 参数: none
; 返回: none.
; 版本: V1.0, 2025-11-22
;========================================================================
F_PWM_Init:
    SET_XFR PWMA_CCER2, #00H    ;写 CCMRx 前必须先清零 CCxE 关闭通道
    SET_XFR PWMA_CCMR4, #060H   ;设置 PWM4 模式1 输出

    SET_XFR PWMA_PSCRL, #1      ;PWM时钟2分频,48MHz/(1+1)=24MHz
    SET_XFR PWMA_ARRH, #2       ;设置周期时间
    SET_XFR PWMA_ARRL, #077H
    SET_XFR PWMA_CCR4H, #0      ;设置占空比时间
    SET_XFR PWMA_CCR4L, #210

    SET_XFR PWMA_ENO, #040H      ;使能 PWM4P 输出
    SET_XFR PWMA_PS, #0C0H       ;高级 PWM 通道 4P 输出脚选择位, 0x00:P1.6, 0x40:P2.6, 0x80:P6.6, 0xC0:P3.4
    SET_XFR PWMA_BKR, #080H      ;使能主输出

    ORL_XFR PWMA_CR1, #081H      ;使能ARR预装载，开始计时
    RET

;========================================================================
; 函数: F_PWMA_Interrupt
; 描述: PWMA中断处理程序.
; 参数: None
; 返回: none.
; 版本: V1.0, 2012-11-22
;========================================================================
F_PWMA_Interrupt:
    PUSH    PSW
    PUSH    ACC
    PUSH    R4
    PUSH    R5
    PUSH    R6
    PUSH    R7

    GET_XFR PWMA_SR1            ;检测从机状态
    JNB     ACC.4,F_PWMA_QuitInt
    CLR     A
    MOV     @DR4, R11

    MOV     WR6, tx_cnt
    DEC     WR6, #1       ;tx_cnt - 1
    MOV     tx_cnt, WR6
    JNE     F_PWMA_QuitInt

    SET_XFR PWMA_CCER2, #00H    ;写 CCMRx 前必须先清零 CCxE 关闭通道
    SET_XFR PWMA_CCMR4, #040H   ;设置 PWM4 强制为无效电平
    SET_XFR PWMA_CCER2, #030H   ;使能 CC4E 通道, 低电平有效
    SET_XFR PWMA_IER, #00H      ;关闭中断

    SETB    B_Space        ;设置结束标志

F_PWMA_QuitInt:
    POP     R7
    POP     R6
    POP     R5
    POP     R4
    POP     ACC
    POP     PSW
    RETI

;========================================================================
    END

