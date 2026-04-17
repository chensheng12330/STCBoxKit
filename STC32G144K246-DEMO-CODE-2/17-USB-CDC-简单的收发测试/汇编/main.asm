;/*---------------------------------------------------------------------*/
;/* --- Web: www.STCAI.com ---------------------------------------------*/
;/*---------------------------------------------------------------------*/

;*************  本程序功能说明  **************

;本例程基于STC32G144K246为主控芯片的实验箱进行编写测试。

;使用Keil C251编译器，Memory Model推荐设置XSmall模式，默认定义变量在edata，单时钟存取访问速度快。

;edata建议保留1K给堆栈使用，空间不够时可将大数组、不常用变量加xdata关键字定义到xdata空间。

;调用"stc_usb_cdc_32g.lib"库文件配置USB-CDC虚拟串口设备。

;使用USB数据线连接实验箱与电脑，打开串口助手识别到的COM口，通过串口助手发送数据给MCU，MCU返回数据进行收发测试。

;下载时, 选择时钟 48MHz (用户可自行修改频率)。

;******************************************/

$include (../../comm/STC32G144K246.INC)

;************************************************

    DEVSTATE_ATTACHED       EQU     0
    DEVSTATE_POWERED        EQU     1
    DEVSTATE_DEFAULT        EQU     2
    DEVSTATE_ADDRESS        EQU     3
    DEVSTATE_CONFIGURED     EQU     4
    DEVSTATE_SUSPENDED      EQU     5
    
    EXTRN   CODE(USB_INIT)
    EXTRN   CODE(USB_OUT_DONE)
    EXTRN   CODE(USB_SENDDATA)
    
    EXTRN   EDATA(DEVICESTATE)
    EXTRN   EDATA(OUTNUMBER)
    
    EXTRN   BIT(BUSBFEATUREREADY)
    EXTRN   BIT(BUSBINBUSY)
    EXTRN   BIT(BUSBOUTREADY)
    EXTRN   XDATA(USBFEATUREBUFFER)
    EXTRN   XDATA(USBINBUFFER)
    EXTRN   XDATA(USBOUTBUFFER)

;************************************************

    CSEG    AT  0000H
    LJMP    RESET                       ;复位跳转

;************************************************

?PR?MAIN    SEGMENT CODE                ;定义代码段
    RSEG    ?PR?MAIN
RESET:
    MOV     DR60,#0400H
    MOV     CKCON,#00H
    SETB    EAXFR

    LCALL   USB_INIT                    ;初始化USB模块
    
    SETB    EA
    
L_MainLoop:
    JNB     BUSBOUTREADY,L_MainLoop     ;查询是否有接收到数据
    
    MOV     WR0,#WORD2 TAB_STRING       ;数据内容
    MOV     WR2,#WORD0 TAB_STRING
    MOV     R6,#00H                     ;数据长度
    MOV     R7,#0EH
    LCALL   USB_SENDDATA                ;输出数据
 
    MOV     WR0,#WORD2 USBOUTBUFFER     ;数据内容
    MOV     WR2,#WORD0 USBOUTBUFFER
    MOV     R6,#00H
    MOV     R7,OUTNUMBER                ;数据长度
    LCALL   USB_SENDDATA                ;数据原路返回
 
    LCALL   USB_OUT_DONE                ;接收的数据处理完成后再调用此函数
    
    JMP     L_MainLoop

;************************************************

TAB_STRING:
    DB      "Hello World!",0DH,0AH,0

;************************************************

    END
