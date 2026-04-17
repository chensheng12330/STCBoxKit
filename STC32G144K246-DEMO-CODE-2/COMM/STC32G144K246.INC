;STC32G144K246.INC

$NOMOD51

$SAVE
$NOLIST

/////////////////////////////////////////////////

_BIT0       EQU         01H
_BIT1       EQU         02H
_BIT2       EQU         04H
_BIT3       EQU         08H
_BIT4       EQU         10H
_BIT5       EQU         20H
_BIT6       EQU         40H
_BIT7       EQU         80H

/////////////////////////////////////////////////

P0          DATA        080H
P00         BIT         P0.0
P01         BIT         P0.1
P02         BIT         P0.2
P03         BIT         P0.3
P04         BIT         P0.4
P05         BIT         P0.5
P06         BIT         P0.6
P07         BIT         P0.7

SP          DATA        081H
DPL         DATA        082H
DPH         DATA        083H
DPXL        DATA        084H
SPH         DATA        085H

DPUST       DATA        086H

PCON        DATA        087H
SMOD        BIT         PCON.7
SMOD0       BIT         PCON.6
LVDF        BIT         PCON.5
POF         BIT         PCON.4
GF1         BIT         PCON.3
GF0         BIT         PCON.2
PD          BIT         PCON.1
IDL         BIT         PCON.0

TCON        DATA        088H
TF1         BIT         TCON.7
TR1         BIT         TCON.6
TF0         BIT         TCON.5
TR0         BIT         TCON.4
IE1         BIT         TCON.3
IT1         BIT         TCON.2
IE0         BIT         TCON.1
IT0         BIT         TCON.0

TMOD        DATA        089H
T1_GATE     BIT         TMOD.7
T1_CT       BIT         TMOD.6
T1_M1       BIT         TMOD.5
T1_M0       BIT         TMOD.4
T0_GATE     BIT         TMOD.3
T0_CT       BIT         TMOD.2
T0_M1       BIT         TMOD.1
T0_M0       BIT         TMOD.0

TL0         DATA        08AH
TL1         DATA        08BH
TH0         DATA        08CH
TH1         DATA        08DH

AUXR        DATA        08EH
T012        BIT         AUXR.7
T1X12       BIT         AUXR.6
S1M06       BIT         AUXR.5
T2R         BIT         AUXR.4
T2_CT       BIT         AUXR.3
T2X12       BIT         AUXR.2
EXTRAM      BIT         AUXR.1
S1BRT       BIT         AUXR.0

INTCLKO     DATA        08FH
EX4         BIT         INTCLKO.6
EX3         BIT         INTCLKO.5
EX2         BIT         INTCLKO.4
T2CLKO      BIT         INTCLKO.2
T1CLKO      BIT         INTCLKO.1
T0CLKO      BIT         INTCLKO.0

P1          DATA        090H
P10         BIT         P1.0
P11         BIT         P1.1
P12         BIT         P1.2
P13         BIT         P1.3
P14         BIT         P1.4
P15         BIT         P1.5
P16         BIT         P1.6
P17         BIT         P1.7

P1M1        DATA        091H
P1M0        DATA        092H
P0M1        DATA        093H
P0M0        DATA        094H
P2M1        DATA        095H
P2M0        DATA        096H

AUXR2       DATA        097H
RAMTINY     BIT         AUXR2.7
CPUMODE     BIT         AUXR2.6
LINSEL      BIT         AUXR2.5
LIN2EN      BIT         AUXR2.4
CANEDIN     BIT         AUXR2.3
CAN2EN      BIT         AUXR2.2
CANEN       BIT         AUXR2.1
LINEN       BIT         AUXR2.0

SCON        DATA        098H
SM0         BIT         SCON.7
SM1         BIT         SCON.6
SM2         BIT         SCON.5
REN         BIT         SCON.4
TB8         BIT         SCON.3
RB8         BIT         SCON.2
TI          BIT         SCON.1
RI          BIT         SCON.0

SBUF        DATA        099H

S2CON       DATA        09AH
S2SM0       BIT         S2CON.7
S2SM1       BIT         S2CON.6
S2SM2       BIT         S2CON.5
S2REN       BIT         S2CON.4
S2TB8       BIT         S2CON.3
S2RB8       BIT         S2CON.2
S2TI        BIT         S2CON.1
S2RI        BIT         S2CON.0

S2BUF       DATA        09BH

IRCBAND     DATA        09DH
USBCKS      BIT         IRCBAND.7
USBCKS2     BIT         IRCBAND.6
HIRCSEL1    BIT         IRCBAND.1
HIRCSEL0    BIT         IRCBAND.0

LIRTRIM     DATA        09EH
IRTRIM      DATA        09FH

P2          DATA        0A0H
P20         BIT         P2.0
P21         BIT         P2.1
P22         BIT         P2.2
P23         BIT         P2.3
P24         BIT         P2.4
P25         BIT         P2.5
P26         BIT         P2.6
P27         BIT         P2.7

BUS_SPEED   DATA        0A1H

P_SW1       DATA        0A2H
S1_S1       BIT         P_SW1.7
S1_S0       BIT         P_SW1.6
CAN_S1      BIT         P_SW1.5
CAN_S0      BIT         P_SW1.4
SPI_S1      BIT         P_SW1.3
SPI_S0      BIT         P_SW1.2
LIN_S1      BIT         P_SW1.1
LIN_S0      BIT         P_SW1.0

VRTRIM      DATA        0A6H

IE          DATA        0A8H
EA          BIT         IE.7
ELVD        BIT         IE.6
EADC        BIT         IE.5
ES          BIT         IE.4
ET1         BIT         IE.3
EX1         BIT         IE.2
ET0         BIT         IE.1
EX0         BIT         IE.0

SADDR       DATA        0A9H
WKTCL       DATA        0AAH
WKTCH       DATA        0ABH
    sbit    WKTEN       =           WKTCH^7;

S3CON       DATA        0ACH
S3SM0       BIT         S3CON.7
S3ST3       BIT         S3CON.6
S3SM2       BIT         S3CON.5
S3REN       BIT         S3CON.4
S3TB8       BIT         S3CON.3
S3RB8       BIT         S3CON.2
S3TI        BIT         S3CON.1
S3RI        BIT         S3CON.0

S3BUF       DATA        0ADH
TA          DATA        0AEH

IE2         DATA        0AFH
EUSB        BIT         IE2.7
ET4         BIT         IE2.6
ET3         BIT         IE2.5
ES4         BIT         IE2.4
ES3         BIT         IE2.3
ET2         BIT         IE2.2
ESPI        BIT         IE2.1
ES2         BIT         IE2.0

P3          DATA        0B0H
P30         BIT         P3.0
P31         BIT         P3.1
P32         BIT         P3.2
P33         BIT         P3.3
P34         BIT         P3.4
P35         BIT         P3.5
P36         BIT         P3.6
P37         BIT         P3.7

RD          BIT         P3.7
WR          BIT         P3.6
T1          BIT         P3.5
T0          BIT         P3.4
INT1        BIT         P3.3
INT0        BIT         P3.2
TXD         BIT         P3.1
RXD         BIT         P3.0

P3M1        DATA        0B1H
P3M0        DATA        0B2H
P4M1        DATA        0B3H
P4M0        DATA        0B4H

IP2         DATA        0B5H
PUSB        BIT         IP2.7
PI2C        BIT         IP2.6
PCMP        BIT         IP2.5
PX4         BIT         IP2.4
PPWMB       BIT         IP2.3
PPWMA       BIT         IP2.2
PSPI        BIT         IP2.1
PS2         BIT         IP2.0

IP2H        DATA        0B6H
PUSBH       BIT         IP2H.7
PI2CH       BIT         IP2H.6
PCMPH       BIT         IP2H.5
PX4H        BIT         IP2H.4
PPWMBH      BIT         IP2H.3
PPWMAH      BIT         IP2H.2
PSPIH       BIT         IP2H.1
PS2H        BIT         IP2H.0

IPH         DATA        0B7H
PPCAH       BIT         IPH.6
PLVDH       BIT         IPH.6
PADCH       BIT         IPH.5
PSH         BIT         IPH.4
PT1H        BIT         IPH.3
PX1H        BIT         IPH.2
PT0H        BIT         IPH.1
PX0H        BIT         IPH.0

IP          DATA        0B8H
PPCA        BIT         IP.7
PLVD        BIT         IP.6
PADC        BIT         IP.5
PS          BIT         IP.4
PT1         BIT         IP.3
PX1         BIT         IP.2
PT0         BIT         IP.1
PX0         BIT         IP.0

SADEN       DATA        0B9H

P_SW2       DATA        0BAH
EAXFR       BIT         P_SW2.7
I2C_S1      BIT         P_SW2.5
I2C_S0      BIT         P_SW2.4
CMPO_S      BIT         P_SW2.3
S4_S        BIT         P_SW2.2
S3_S        BIT         P_SW2.1
S2_S        BIT         P_SW2.0

P_SW3       DATA        0BBH
I2S_S1      BIT         P_SW3.7
I2S_S0      BIT         P_SW3.6
S2SPI_S1    BIT         P_SW3.5
S2SPI_S0    BIT         P_SW3.4
S1SPI_S1    BIT         P_SW3.3
S1SPI_S0    BIT         P_SW3.2
CAN2_S1     BIT         P_SW3.1
CAN2_S0     BIT         P_SW3.0

ADC_CONTR   DATA        0BCH
ADC_POWER   BIT         ADC_CONTR.7
ADC_START   BIT         ADC_CONTR.6
ADC_FLAG    BIT         ADC_CONTR.5
ADC_EPWMT   BIT         ADC_CONTR.4

ADC_RES     DATA        0BDH
ADC_RESL    DATA        0BEH

P_SW4       DATA        0BFH
QSPI_S1     BIT         P_SW4.1
QSPI_S0     BIT         P_SW4.0

P4          DATA        0C0H
P40         BIT         P4.0
P41         BIT         P4.1
P42         BIT         P4.2
P43         BIT         P4.3
P44         BIT         P4.4
P45         BIT         P4.5
P46         BIT         P4.6
P47         BIT         P4.7

WDT_CONTR   DATA        0C1H
WDT_FLAG    BIT         WDT_CONTR.7
EN_WDT      BIT         WDT_CONTR.5
CLR_WDT     BIT         WDT_CONTR.4
IDL_WDT     BIT         WDT_CONTR.3

IAP_DATA    DATA        0C2H
IAP_ADDRH   DATA        0C3H
IAP_ADDRL   DATA        0C4H
IAP_CMD     DATA        0C5H
IAP_TRIG    DATA        0C6H

IAP_CONTR   DATA        0C7H
IAPEN       BIT         IAP_CONTR.7
SWBS        BIT         IAP_CONTR.6
SWRST       BIT         IAP_CONTR.5
CMD_FAIL    BIT         IAP_CONTR.4
SWBS2       BIT         IAP_CONTR.3

P5          DATA        0C8H
P50         BIT         P5.0
P51         BIT         P5.1
P52         BIT         P5.2
P53         BIT         P5.3
P54         BIT         P5.4
P55         BIT         P5.5
P56         BIT         P5.6
P57         BIT         P5.7

P5M1        DATA        0C9H
P5M0        DATA        0CAH
P6M1        DATA        0CBH
P6M0        DATA        0CCH

SPSTAT      DATA        0CDH
SPIF        BIT         SPSTAT.7
WCOL        BIT         SPSTAT.6

SPCTL       DATA        0CEH
SSIG        BIT         SPCTL.7
SPEN        BIT         SPCTL.6
DORD        BIT         SPCTL.5
MSTR        BIT         SPCTL.4
CPOL        BIT         SPCTL.3
CPHA        BIT         SPCTL.2
SPR1        BIT         SPCTL.1
SPR0        BIT         SPCTL.0

SPDAT       DATA        0CFH

PSW         DATA        0D0H
CY          BIT         PSW.7
AC          BIT         PSW.6
F0          BIT         PSW.5
RS1         BIT         PSW.4
RS0         BIT         PSW.3
OV          BIT         PSW.2
F1          BIT         PSW.1
P           BIT         PSW.0

PSW1        DATA        0D1H
N           BIT         PSW1.5
Z           BIT         PSW1.1

T4H         DATA        0D2H
T4L         DATA        0D3H
T3H         DATA        0D4H
T3L         DATA        0D5H
T2H         DATA        0D6H
T2L         DATA        0D7H

TH4         DATA        0D2H
TL4         DATA        0D3H
TH3         DATA        0D4H
TL3         DATA        0D5H
TH2         DATA        0D6H
TL2         DATA        0D7H

DPUOP       DATA        0D8H

USBCLK      DATA        0DCH

T3T4M       DATA        0DDH
T4T3M       DATA        0DDH
T4R         BIT         T4T3M.7
T4_CT       BIT         T4T3M.6
T4X12       BIT         T4T3M.5
T4CLKO      BIT         T4T3M.4
T3R         BIT         T4T3M.3
T3_CT       BIT         T4T3M.2
T3X12       BIT         T4T3M.1
T3CLKO      BIT         T4T3M.0

ADCCFG      DATA        0DEH
RESFMT      BIT         ADCCFG.5

IP3         DATA        0DFH
PI2S        BIT         IP3.3
PRTC        BIT         IP3.2
PS4         BIT         IP3.1
PS3         BIT         IP3.0

ACC         DATA        0E0H
P7M1        DATA        0E1H
P7M0        DATA        0E2H
DPS         DATA        0E3H

CMPCR1      DATA        0E6H
CMPEN       BIT         CMPCR1.7
CMPIF       BIT         CMPCR1.6
PIE         BIT         CMPCR1.5
NIE         BIT         CMPCR1.4
CMPOE       BIT         CMPCR1.1
CMPRES      BIT         CMPCR1.0

CMPCR2      DATA        0E7H
INVCMPO     BIT         CMPCR2.7
DISFLT      BIT         CMPCR2.6

P6          DATA        0E8H
P60         BIT         P6.0
P61         BIT         P6.1
P62         BIT         P6.2
P63         BIT         P6.3
P64         BIT         P6.4
P65         BIT         P6.5
P66         BIT         P6.6
P67         BIT         P6.7

WTST        DATA        0E9H
CKCON       DATA        0EAH
RAMEXE      BIT         CKCON.7

MXAX        DATA        0EBH
USBDAT      DATA        0ECH
DMAIR       DATA        0EDH

IP3H        DATA        0EEH
PI2SH       BIT         IP3H.3
PRTCH       BIT         IP3H.2
PS4H        BIT         IP3H.1
PS3H        BIT         IP3H.0

AUXINTIF    DATA        0EFH
INT4IF      BIT         AUXINTIF.6
INT3IF      BIT         AUXINTIF.5
INT2IF      BIT         AUXINTIF.4
T4IF        BIT         AUXINTIF.2
T3IF        BIT         AUXINTIF.1
T2IF        BIT         AUXINTIF.0

B           DATA        0F0H

USBCON      DATA        0F4H
ENUSB       BIT         USBCON.7
ENUSBRST    BIT         USBCON.6
PS2M        BIT         USBCON.5
PUEN        BIT         USBCON.4
PDEN        BIT         USBCON.3
DFREC       BIT         USBCON.2
DP          BIT         USBCON.1
DM          BIT         USBCON.0

IAP_TPS     DATA        0F5H
IAP_ADDRE   DATA        0F6H

P7          DATA        0F8H
P70         BIT         P7.0
P71         BIT         P7.1
P72         BIT         P7.2
P73         BIT         P7.3
P74         BIT         P7.4
P75         BIT         P7.5
P76         BIT         P7.6
P77         BIT         P7.7

LINICR      DATA        0F9H
PLINH       BIT         LINICR.3
LINIF       BIT         LINICR.2
LINIE       BIT         LINICR.1
PLINL       BIT         LINICR.0
LINAR       DATA        0FAH
LINDR       DATA        0FBH

USBADR      DATA        0FCH

S4CON       DATA        0FDH
S4SM0       BIT         S4CON.7
S4ST4       BIT         S4CON.6
S4SM2       BIT         S4CON.5
S4REN       BIT         S4CON.4
S4TB8       BIT         S4CON.3
S4RB8       BIT         S4CON.2
S4TI        BIT         S4CON.1
S4RI        BIT         S4CON.0

S4BUF       DATA        0FEH

RSTCFG      DATA        0FFH
ENLVR       BIT         RSTCFG.6
P54RST      BIT         RSTCFG.4

;
;如下特殊功能寄存器位于扩展RAM区域
;访问这些寄存器,需先将P_SW2的BIT7设置为1,才可正常读写
;

CLKSEL          EQU     07EFE00H
CLKDIV          EQU     07EFE01H
HIRCCR          EQU     07EFE02H
XOSCCR          EQU     07EFE03H
IRC32KCR        EQU     07EFE04H
MCLKOCR         EQU     07EFE05H
IRCDB           EQU     07EFE06H
IRC48MCR        EQU     07EFE07H
X32KCR          EQU     07EFE08H
IRC48MATRIM     EQU     07EFE09H
IRC48MBTRIM     EQU     07EFE0AH
HSCLKDIV        EQU     07EFE0BH
HPLLCR          EQU     07EFE0CH
HPLLPDIV        EQU     07EFE0DH
HPLL2CR         EQU     07EFE0EH
HPLL2PDIV       EQU     07EFE0FH

P0PU            EQU     07EFE10H
P1PU            EQU     07EFE11H
P2PU            EQU     07EFE12H
P3PU            EQU     07EFE13H
P4PU            EQU     07EFE14H
P5PU            EQU     07EFE15H
P6PU            EQU     07EFE16H
P7PU            EQU     07EFE17H

P0NCS           EQU     07EFE18H
P1NCS           EQU     07EFE19H
P2NCS           EQU     07EFE1AH
P3NCS           EQU     07EFE1BH
P4NCS           EQU     07EFE1CH
P5NCS           EQU     07EFE1DH
P6NCS           EQU     07EFE1EH
P7NCS           EQU     07EFE1FH

P0SR            EQU     07EFE20H
P1SR            EQU     07EFE21H
P2SR            EQU     07EFE22H
P3SR            EQU     07EFE23H
P4SR            EQU     07EFE24H
P5SR            EQU     07EFE25H
P6SR            EQU     07EFE26H
P7SR            EQU     07EFE27H

P0DR            EQU     07EFE28H
P1DR            EQU     07EFE29H
P2DR            EQU     07EFE2AH
P3DR            EQU     07EFE2BH
P4DR            EQU     07EFE2CH
P5DR            EQU     07EFE2DH
P6DR            EQU     07EFE2EH
P7DR            EQU     07EFE2FH

P0IE            EQU     07EFE30H
P1IE            EQU     07EFE31H
P2IE            EQU     07EFE32H
P3IE            EQU     07EFE33H
P4IE            EQU     07EFE34H
P5IE            EQU     07EFE35H
P6IE            EQU     07EFE36H
P7IE            EQU     07EFE37H

P0PD            EQU     07EFE40H
P1PD            EQU     07EFE41H
P2PD            EQU     07EFE42H
P3PD            EQU     07EFE43H
P4PD            EQU     07EFE44H
P5PD            EQU     07EFE45H
P6PD            EQU     07EFE46H
P7PD            EQU     07EFE47H

P0BP            EQU     07EFE48H
P1BP            EQU     07EFE49H
P2BP            EQU     07EFE4AH
P3BP            EQU     07EFE4BH
P4BP            EQU     07EFE4CH
P5BP            EQU     07EFE4DH
P6BP            EQU     07EFE4EH
P7BP            EQU     07EFE4FH

LCMIFCFG        EQU     07EFE50H
LCMIFCFG2       EQU     07EFE51H
LCMIFCR         EQU     07EFE52H
LCMIFSTA        EQU     07EFE53H
LCMIFDATL       EQU     07EFE54H
LCMIFDATH       EQU     07EFE55H
LCMIFPSCR       EQU     07EFE56H

RSTCR6          EQU     07EFE58H
RSTCR7          EQU     07EFE59H
RSTCR8          EQU     07EFE5AH
RSTCR9          EQU     07EFE5BH
RSTCR10         EQU     07EFE5CH
RSTCR11         EQU     07EFE5DH
RSTCR12         EQU     07EFE5EH
RSTCR13         EQU     07EFE5FH

RTCCR           EQU     07EFE60H
RTCCFG          EQU     07EFE61H
RTCIEN          EQU     07EFE62H
RTCIF           EQU     07EFE63H
ALAHOUR         EQU     07EFE64H
ALAMIN          EQU     07EFE65H
ALASEC          EQU     07EFE66H
ALASSEC         EQU     07EFE67H
INIYEAR         EQU     07EFE68H
INIMONTH        EQU     07EFE69H
INIDAY          EQU     07EFE6AH
INIHOUR         EQU     07EFE6BH
INIMIN          EQU     07EFE6CH
INISEC          EQU     07EFE6DH
INISSEC         EQU     07EFE6EH
RTCWEEK         EQU     07EFE6FH
RTCYEAR         EQU     07EFE70H
RTCMONTH        EQU     07EFE71H
RTCDAY          EQU     07EFE72H
RTCHOUR         EQU     07EFE73H
RTCMIN          EQU     07EFE74H
RTCSEC          EQU     07EFE75H
RTCSSEC         EQU     07EFE76H

T11CR           EQU     07EFE78H
T11PS           EQU     07EFE79H
T11H            EQU     07EFE7AH
T11L            EQU     07EFE7BH

I2CCFG          EQU     07EFE80H
I2CMSCR         EQU     07EFE81H
I2CMSST         EQU     07EFE82H
I2CSLCR         EQU     07EFE83H
I2CSLST         EQU     07EFE84H
I2CSLADR        EQU     07EFE85H
I2CTXD          EQU     07EFE86H
I2CRXD          EQU     07EFE87H
I2CMSAUX        EQU     07EFE88H
I2CPSCR         EQU     07EFE89H

SPI_CLKDIV      EQU     07EFE90H
PWMA_CLKDIV     EQU     07EFE91H
PWMB_CLKDIV     EQU     07EFE92H
TFPU_CLKDIV     EQU     07EFE93H
I2S_CLKDIV      EQU     07EFE94H
I2S2_CLKDIV     EQU     07EFE95H
PWMC_CLKDIV     EQU     07EFE96H
PWMD_CLKDIV     EQU     07EFE97H

RSTFLAG         EQU     07EFE99H
RSTCR0          EQU     07EFE9AH
RSTCR1          EQU     07EFE9BH
RSTCR2          EQU     07EFE9CH
RSTCR3          EQU     07EFE9DH
RSTCR4          EQU     07EFE9EH
RSTCR5          EQU     07EFE9FH

TM0PS           EQU     07EFEA0H
TM1PS           EQU     07EFEA1H
TM2PS           EQU     07EFEA2H
TM3PS           EQU     07EFEA3H
TM4PS           EQU     07EFEA4H
ADCTIM          EQU     07EFEA8H
INTXIT          EQU     07EFEA9H
ADC_RESH        EQU     07EFEAAH
ADC2_RESH       EQU     07EFEABH
TIMER_PS        EQU     07EFEACH
ADCEXCFG        EQU     07EFEADH
CMPEXCFG        EQU     07EFEAEH
ADCEXCFG2       EQU     07EFEAFH

PWMA_ETRPS      EQU     07EFEB0H
PWMA_ENO        EQU     07EFEB1H
PWMA_PS         EQU     07EFEB2H
PWMA_IOAUX      EQU     07EFEB3H
PWMB_ETRPS      EQU     07EFEB4H
PWMB_ENO        EQU     07EFEB5H
PWMB_PS         EQU     07EFEB6H
PWMB_IOAUX      EQU     07EFEB7H
PWMA_PS2        EQU     07EFEB8H
PWMA_RCRH       EQU     07EFEB9H
PWMB_RCRH       EQU     07EFEBAH

PWMA_CR1        EQU     07EFEC0H
PWMA_CR2        EQU     07EFEC1H
PWMA_SMCR       EQU     07EFEC2H
PWMA_ETR        EQU     07EFEC3H
PWMA_IER        EQU     07EFEC4H
PWMA_SR1        EQU     07EFEC5H
PWMA_SR2        EQU     07EFEC6H
PWMA_EGR        EQU     07EFEC7H
PWMA_CCMR1      EQU     07EFEC8H
PWMA_CCMR2      EQU     07EFEC9H
PWMA_CCMR3      EQU     07EFECAH
PWMA_CCMR4      EQU     07EFECBH
PWMA_CCER1      EQU     07EFECCH
PWMA_CCER2      EQU     07EFECDH
PWMA_CNTRH      EQU     07EFECEH
PWMA_CNTRL      EQU     07EFECFH
PWMA_PSCRH      EQU     07EFED0H
PWMA_PSCRL      EQU     07EFED1H
PWMA_ARRH       EQU     07EFED2H
PWMA_ARRL       EQU     07EFED3H
PWMA_RCR        EQU     07EFED4H
PWMA_CCR1H      EQU     07EFED5H
PWMA_CCR1L      EQU     07EFED6H
PWMA_CCR2H      EQU     07EFED7H
PWMA_CCR2L      EQU     07EFED8H
PWMA_CCR3H      EQU     07EFED9H
PWMA_CCR3L      EQU     07EFEDAH
PWMA_CCR4H      EQU     07EFEDBH
PWMA_CCR4L      EQU     07EFEDCH
PWMA_BKR        EQU     07EFEDDH
PWMA_DTR        EQU     07EFEDEH
PWMA_OISR       EQU     07EFEDFH

PWMB_CR1        EQU     07EFEE0H
PWMB_CR2        EQU     07EFEE1H
PWMB_SMCR       EQU     07EFEE2H
PWMB_ETR        EQU     07EFEE3H
PWMB_IER        EQU     07EFEE4H
PWMB_SR1        EQU     07EFEE5H
PWMB_SR2        EQU     07EFEE6H
PWMB_EGR        EQU     07EFEE7H
PWMB_CCMR1      EQU     07EFEE8H
PWMB_CCMR2      EQU     07EFEE9H
PWMB_CCMR3      EQU     07EFEEAH
PWMB_CCMR4      EQU     07EFEEBH
PWMB_CCER1      EQU     07EFEECH
PWMB_CCER2      EQU     07EFEEDH
PWMB_CNTRH      EQU     07EFEEEH
PWMB_CNTRL      EQU     07EFEEFH
PWMB_PSCRH      EQU     07EFEF0H
PWMB_PSCRL      EQU     07EFEF1H
PWMB_ARRH       EQU     07EFEF2H
PWMB_ARRL       EQU     07EFEF3H
PWMB_RCR        EQU     07EFEF4H
PWMB_CCR5H      EQU     07EFEF5H
PWMB_CCR5L      EQU     07EFEF6H
PWMB_CCR6H      EQU     07EFEF7H
PWMB_CCR6L      EQU     07EFEF8H
PWMB_CCR7H      EQU     07EFEF9H
PWMB_CCR7L      EQU     07EFEFAH
PWMB_CCR8H      EQU     07EFEFBH
PWMB_CCR8L      EQU     07EFEFCH
PWMB_BKR        EQU     07EFEFDH
PWMB_DTR        EQU     07EFEFEH
PWMB_OISR       EQU     07EFEFFH

P0INTE          EQU     07EFD00H
P1INTE          EQU     07EFD01H
P2INTE          EQU     07EFD02H
P3INTE          EQU     07EFD03H
P4INTE          EQU     07EFD04H
P5INTE          EQU     07EFD05H
P6INTE          EQU     07EFD06H
P7INTE          EQU     07EFD07H
P8INTE          EQU     07EFD08H
P9INTE          EQU     07EFD09H
PAINTE          EQU     07EFD0AH
PBINTE          EQU     07EFD0BH
PCINTE          EQU     07EFD0CH
PDINTE          EQU     07EFD0DH
PEINTE          EQU     07EFD0EH
PFINTE          EQU     07EFD0FH

P0INTF          EQU     07EFD10H
P1INTF          EQU     07EFD11H
P2INTF          EQU     07EFD12H
P3INTF          EQU     07EFD13H
P4INTF          EQU     07EFD14H
P5INTF          EQU     07EFD15H
P6INTF          EQU     07EFD16H
P7INTF          EQU     07EFD17H
P8INTF          EQU     07EFD18H
P9INTF          EQU     07EFD19H
PAINTF          EQU     07EFD1AH
PBINTF          EQU     07EFD1BH
PCINTF          EQU     07EFD1CH
PDINTF          EQU     07EFD1DH
PEINTF          EQU     07EFD1EH
PFINTF          EQU     07EFD1FH

P0IM0           EQU     07EFD20H
P1IM0           EQU     07EFD21H
P2IM0           EQU     07EFD22H
P3IM0           EQU     07EFD23H
P4IM0           EQU     07EFD24H
P5IM0           EQU     07EFD25H
P6IM0           EQU     07EFD26H
P7IM0           EQU     07EFD27H
P8IM0           EQU     07EFD28H
P9IM0           EQU     07EFD29H
PAIM0           EQU     07EFD2AH
PBIM0           EQU     07EFD2BH
PCIM0           EQU     07EFD2CH
PDIM0           EQU     07EFD2DH
PEIM0           EQU     07EFD2EH
PFIM0           EQU     07EFD2FH

P0IM1           EQU     07EFD30H
P1IM1           EQU     07EFD31H
P2IM1           EQU     07EFD32H
P3IM1           EQU     07EFD33H
P4IM1           EQU     07EFD34H
P5IM1           EQU     07EFD35H
P6IM1           EQU     07EFD36H
P7IM1           EQU     07EFD37H
P8IM1           EQU     07EFD38H
P9IM1           EQU     07EFD39H
PAIM1           EQU     07EFD3AH
PBIM1           EQU     07EFD3BH
PCIM1           EQU     07EFD3CH
PDIM1           EQU     07EFD3DH
PEIM1           EQU     07EFD3EH
PFIM1           EQU     07EFD3FH

P0WKUE          EQU     07EFD40H
P1WKUE          EQU     07EFD41H
P2WKUE          EQU     07EFD42H
P3WKUE          EQU     07EFD43H
P4WKUE          EQU     07EFD44H
P5WKUE          EQU     07EFD45H
P6WKUE          EQU     07EFD46H
P7WKUE          EQU     07EFD47H
P8WKUE          EQU     07EFD48H
P9WKUE          EQU     07EFD49H
PAWKUE          EQU     07EFD4AH
PBWKUE          EQU     07EFD4BH
PCWKUE          EQU     07EFD4CH
PDWKUE          EQU     07EFD4DH
PEWKUE          EQU     07EFD4EH
PFWKUE          EQU     07EFD4FH

PINIPL          EQU     07EFD60H
PINIPH          EQU     07EFD61H
PIN2IPL         EQU     07EFD62H
PIN2IPH         EQU     07EFD63H

P_SWX1          EQU     07EFD69H
P_SWX2          EQU     07EFD6AH
P_SWX3          EQU     07EFD6BH
P_SWX4          EQU     07EFD6CH
P_SWX5          EQU     07EFD6DH
P_SWX6          EQU     07EFD6EH
P_SWX7          EQU     07EFD6FH

UR1TOCR         EQU     07EFD70H
UR1TOSR         EQU     07EFD71H
UR1TOTH         EQU     07EFD72H
UR1TOTL         EQU     07EFD73H
UR2TOCR         EQU     07EFD74H
UR2TOSR         EQU     07EFD75H
UR2TOTH         EQU     07EFD76H
UR2TOTL         EQU     07EFD77H
UR3TOCR         EQU     07EFD78H
UR3TOSR         EQU     07EFD79H
UR3TOTH         EQU     07EFD7AH
UR3TOTL         EQU     07EFD7BH
UR4TOCR         EQU     07EFD7CH
UR4TOSR         EQU     07EFD7DH
UR4TOTH         EQU     07EFD7EH
UR4TOTL         EQU     07EFD7FH
SPITOCR         EQU     07EFD80H
SPITOSR         EQU     07EFD81H
SPITOTH         EQU     07EFD82H
SPITOTL         EQU     07EFD83H
I2CTOCR         EQU     07EFD84H
I2CTOSR         EQU     07EFD85H
I2CTOTH         EQU     07EFD86H
I2CTOTL         EQU     07EFD87H

UR1TOTE         EQU     07EFD88H
UR2TOTE         EQU     07EFD89H
UR3TOTE         EQU     07EFD8AH
UR4TOTE         EQU     07EFD8BH
SPITOTE         EQU     07EFD8CH
I2CTOTE         EQU     07EFD8DH

I2S2CR          EQU     07EFD90H
I2S2SR          EQU     07EFD91H
I2S2DRH         EQU     07EFD92H
I2S2DRL         EQU     07EFD93H
I2S2PRH         EQU     07EFD94H
I2S2PRL         EQU     07EFD95H
I2S2CFGH        EQU     07EFD96H
I2S2CFGL        EQU     07EFD97H

I2SCR           EQU     07EFD98H
I2SSR           EQU     07EFD99H
I2SDRH          EQU     07EFD9AH
I2SDRL          EQU     07EFD9BH
I2SPRH          EQU     07EFD9CH
I2SPRL          EQU     07EFD9DH
I2SCFGH         EQU     07EFD9EH
I2SCFGL         EQU     07EFD9FH
I2SMD           EQU     07EFDA0H
I2SMCKDIV       EQU     07EFDA1H
I2SINSEL        EQU     07EFDA2H

I2S2MD          EQU     07EFDA4H
I2S2MCKDIV      EQU     07EFDA5H
I2S2INSEL       EQU     07EFDA6H

CRECR           EQU     07EFDA8H
CRECNTH         EQU     07EFDA9H
CRECNTL         EQU     07EFDAAH
CRERES          EQU     07EFDABH
CRECFG          EQU     07EFDACH

S2CFG           EQU     07EFDB4H
S2ADDR          EQU     07EFDB5H
S2ADEN          EQU     07EFDB6H

S3CFG           EQU     07EFDB8H
S3ADDR          EQU     07EFDB9H
S3ADEN          EQU     07EFDBAH

S4CFG           EQU     07EFDBCH
S4ADDR          EQU     07EFDBDH
S4ADEN          EQU     07EFDBEH

USARTCR1        EQU     07EFDC0H
USARTCR2        EQU     07EFDC1H
USARTCR3        EQU     07EFDC2H
USARTCR4        EQU     07EFDC3H
USARTCR5        EQU     07EFDC4H
USARTGTR        EQU     07EFDC5H
USARTBRH        EQU     07EFDC6H
USARTBRL        EQU     07EFDC7H

USART2CR1       EQU     07EFDC8H
USART2CR2       EQU     07EFDC9H
USART2CR3       EQU     07EFDCAH
USART2CR4       EQU     07EFDCBH
USART2CR5       EQU     07EFDCCH
USART2GTR       EQU     07EFDCDH
USART2BRH       EQU     07EFDCEH
USART2BRL       EQU     07EFDCFH

USART3CR1       EQU     07EFDD0H
USART3CR2       EQU     07EFDD1H
USART3CR3       EQU     07EFDD2H
USART3CR4       EQU     07EFDD3H
USART3CR5       EQU     07EFDD4H
USART3GTR       EQU     07EFDD5H
USART3BRH       EQU     07EFDD6H
USART3BRL       EQU     07EFDD7H

USART4CR1       EQU     07EFDD8H
USART4CR2       EQU     07EFDD9H
USART4CR3       EQU     07EFDDAH
USART4CR4       EQU     07EFDDBH
USART4CR5       EQU     07EFDDCH
USART4GTR       EQU     07EFDDDH
USART4BRH       EQU     07EFDDEH
USART4BRL       EQU     07EFDDFH

CHIPID          EQU     07EFDE0H

CHIPID0         EQU     07EFDE0H
CHIPID1         EQU     07EFDE1H
CHIPID2         EQU     07EFDE2H
CHIPID3         EQU     07EFDE3H
CHIPID4         EQU     07EFDE4H
CHIPID5         EQU     07EFDE5H
CHIPID6         EQU     07EFDE6H
CHIPID7         EQU     07EFDE7H
CHIPID8         EQU     07EFDE8H
CHIPID9         EQU     07EFDE9H
CHIPID10        EQU     07EFDEAH
CHIPID11        EQU     07EFDEBH
CHIPID12        EQU     07EFDECH
CHIPID13        EQU     07EFDEDH
CHIPID14        EQU     07EFDEEH
CHIPID15        EQU     07EFDEFH
CHIPID16        EQU     07EFDF0H
CHIPID17        EQU     07EFDF1H
CHIPID18        EQU     07EFDF2H
CHIPID19        EQU     07EFDF3H
CHIPID20        EQU     07EFDF4H
CHIPID21        EQU     07EFDF5H
CHIPID22        EQU     07EFDF6H
CHIPID23        EQU     07EFDF7H
CHIPID24        EQU     07EFDF8H
CHIPID25        EQU     07EFDF9H
CHIPID26        EQU     07EFDFAH
CHIPID27        EQU     07EFDFBH
CHIPID28        EQU     07EFDFCH
CHIPID29        EQU     07EFDFDH
CHIPID30        EQU     07EFDFEH
CHIPID31        EQU     07EFDFFH

CRC_CR          EQU     07EFB30H
CRC_DIN         EQU     07EFB31H
CRC_DOH         EQU     07EFB32H
CRC_DOL         EQU     07EFB33H
CRC_DO0         EQU     07EFB32H
CRC_DO1         EQU     07EFB33H
CRC_DO2         EQU     07EFB34H
CRC_DO3         EQU     07EFB35H

ADC2_CONTR      EQU     07EFB38H
ADC2CFG         EQU     07EFB39H
ADC2_RES        EQU     07EFB3AH
ADC2_RESL       EQU     07EFB3BH
ADC2TIM         EQU     07EFB3CH
ADC2EXCFG       EQU     07EFB3DH
ADC2INTR        EQU     07EFB3EH
ADC2EXCFG2      EQU     07EFB3FH

CMP1_6P6N_CR1   EQU     07EFB70H
CMP1_6P6N_CR2   EQU     07EFB71H
CMP1_6P6N_CR3   EQU     07EFB72H
CMP1_6P6N_CR4   EQU     07EFB73H
CMP2_6P6N_CR1   EQU     07EFB74H
CMP2_6P6N_CR2   EQU     07EFB75H
CMP2_6P6N_CR3   EQU     07EFB76H
CMP2_6P6N_CR4   EQU     07EFB77H
CMP3_6P6N_CR1   EQU     07EFB78H
CMP3_6P6N_CR2   EQU     07EFB79H
CMP3_6P6N_CR3   EQU     07EFB7AH
CMP3_6P6N_CR4   EQU     07EFB7BH
CMP4_6P6N_CR1   EQU     07EFB7CH
CMP4_6P6N_CR2   EQU     07EFB7DH
CMP4_6P6N_CR3   EQU     07EFB7EH
CMP4_6P6N_CR4   EQU     07EFB7FH

TM5PS           EQU     07EFBB0H
TM6PS           EQU     07EFBB1H
T6T5CFG         EQU     07EFBB2H
T6T5M           EQU     07EFBB3H
TH6             EQU     07EFBB4H
TL6             EQU     07EFBB5H
TH5             EQU     07EFBB6H
TL5             EQU     07EFBB7H

TM7PS           EQU     07EFBB8H
TM8PS           EQU     07EFBB9H
T8T7CFG         EQU     07EFBBAH
T8T7M           EQU     07EFBBBH
TH8             EQU     07EFBBCH
TL8             EQU     07EFBBDH
TH7             EQU     07EFBBEH
TL7             EQU     07EFBBFH

TM9PS           EQU     07EFBC0H
TM10PS          EQU     07EFBC1H
T10T9CFG        EQU     07EFBC2H
T10T9M          EQU     07EFBC3H
TH10            EQU     07EFBC4H
TL10            EQU     07EFBC5H
TH9             EQU     07EFBC6H
TL9             EQU     07EFBC7H

TM17PS          EQU     07EFBC8H
TM18PS          EQU     07EFBC9H
T18T17CFG       EQU     07EFBCAH
T18T17M         EQU     07EFBCBH
TH18            EQU     07EFBCCH
TL18            EQU     07EFBCDH
TH17            EQU     07EFBCEH
TL17            EQU     07EFBCFH

CHIPIDX         EQU     07EFBD0H

CHIPIDX0        EQU     07EFBD0H
CHIPIDX1        EQU     07EFBD1H
CHIPIDX2        EQU     07EFBD2H
CHIPIDX3        EQU     07EFBD3H
CHIPIDX4        EQU     07EFBD4H
CHIPIDX5        EQU     07EFBD5H
CHIPIDX6        EQU     07EFBD6H
CHIPIDX7        EQU     07EFBD7H
CHIPIDX8        EQU     07EFBD8H
CHIPIDX9        EQU     07EFBD9H
CHIPIDX10       EQU     07EFBDAH
CHIPIDX11       EQU     07EFBDBH
CHIPIDX12       EQU     07EFBDCH
CHIPIDX13       EQU     07EFBDDH
CHIPIDX14       EQU     07EFBDEH
CHIPIDX15       EQU     07EFBDFH
CHIPIDX16       EQU     07EFBE0H
CHIPIDX17       EQU     07EFBE1H
CHIPIDX18       EQU     07EFBE2H
CHIPIDX19       EQU     07EFBE3H
CHIPIDX20       EQU     07EFBE4H
CHIPIDX21       EQU     07EFBE5H
CHIPIDX22       EQU     07EFBE6H
CHIPIDX23       EQU     07EFBE7H
CHIPIDX24       EQU     07EFBE8H
CHIPIDX25       EQU     07EFBE9H
CHIPIDX26       EQU     07EFBEAH
CHIPIDX27       EQU     07EFBEBH
CHIPIDX28       EQU     07EFBECH
CHIPIDX29       EQU     07EFBEDH
CHIPIDX30       EQU     07EFBEEH
CHIPIDX31       EQU     07EFBEFH

HSPWMA_CFG      EQU     07EFBF0H
HSPWMA_ADR      EQU     07EFBF1H
HSPWMA_DAT      EQU     07EFBF2H
HSPWMA_ADRH     EQU     07EFBF3H
HSPWMB_CFG      EQU     07EFBF4H
HSPWMB_ADR      EQU     07EFBF5H
HSPWMB_DAT      EQU     07EFBF6H
HSPWMB_ADRH     EQU     07EFBF7H

HSSPI_CFG       EQU     07EFBF8H
HSSPI_CFG2      EQU     07EFBF9H
HSSPI_STA       EQU     07EFBFAH
HSSPI_PSCR      EQU     07EFBFBH

DMA_M2M_CFG     EQU     07EFA00H
DMA_M2M_CR      EQU     07EFA01H
DMA_M2M_STA     EQU     07EFA02H
DMA_M2M_AMT     EQU     07EFA03H
DMA_M2M_DONE    EQU     07EFA04H
DMA_M2M_TXAH    EQU     07EFA05H
DMA_M2M_TXAL    EQU     07EFA06H
DMA_M2M_RXAH    EQU     07EFA07H
DMA_M2M_RXAL    EQU     07EFA08H

DMA_ADC_CFG     EQU     07EFA10H
DMA_ADC_CR      EQU     07EFA11H
DMA_ADC_STA     EQU     07EFA12H
DMA_ADC_AMT     EQU     07EFA13H
DMA_ADC_DONE    EQU     07EFA14H
DMA_ADC_RXAH    EQU     07EFA17H
DMA_ADC_RXAL    EQU     07EFA18H
DMA_ADC_CFG2    EQU     07EFA19H
DMA_ADC_CHSW0   EQU     07EFA1AH
DMA_ADC_CHSW1   EQU     07EFA1BH
DMA_ADC_ITVH    EQU     07EFA1EH
DMA_ADC_ITVL    EQU     07EFA1FH

DMA_SPI_CFG     EQU     07EFA20H
DMA_SPI_CR      EQU     07EFA21H
DMA_SPI_STA     EQU     07EFA22H
DMA_SPI_AMT     EQU     07EFA23H
DMA_SPI_DONE    EQU     07EFA24H
DMA_SPI_TXAH    EQU     07EFA25H
DMA_SPI_TXAL    EQU     07EFA26H
DMA_SPI_RXAH    EQU     07EFA27H
DMA_SPI_RXAL    EQU     07EFA28H
DMA_SPI_CFG2    EQU     07EFA29H
DMA_SPI_ITVH    EQU     07EFA2EH
DMA_SPI_ITVL    EQU     07EFA2FH

DMA_UR1T_CFG    EQU     07EFA30H
DMA_UR1T_CR     EQU     07EFA31H
DMA_UR1T_STA    EQU     07EFA32H
DMA_UR1T_AMT    EQU     07EFA33H
DMA_UR1T_DONE   EQU     07EFA34H
DMA_UR1T_TXAH   EQU     07EFA35H
DMA_UR1T_TXAL   EQU     07EFA36H
DMA_UR1R_CFG    EQU     07EFA38H
DMA_UR1R_CR     EQU     07EFA39H
DMA_UR1R_STA    EQU     07EFA3AH
DMA_UR1R_AMT    EQU     07EFA3BH
DMA_UR1R_DONE   EQU     07EFA3CH
DMA_UR1R_RXAH   EQU     07EFA3DH
DMA_UR1R_RXAL   EQU     07EFA3EH

DMA_UR2T_CFG    EQU     07EFA40H
DMA_UR2T_CR     EQU     07EFA41H
DMA_UR2T_STA    EQU     07EFA42H
DMA_UR2T_AMT    EQU     07EFA43H
DMA_UR2T_DONE   EQU     07EFA44H
DMA_UR2T_TXAH   EQU     07EFA45H
DMA_UR2T_TXAL   EQU     07EFA46H
DMA_UR2R_CFG    EQU     07EFA48H
DMA_UR2R_CR     EQU     07EFA49H
DMA_UR2R_STA    EQU     07EFA4AH
DMA_UR2R_AMT    EQU     07EFA4BH
DMA_UR2R_DONE   EQU     07EFA4CH
DMA_UR2R_RXAH   EQU     07EFA4DH
DMA_UR2R_RXAL   EQU     07EFA4EH

DMA_UR3T_CFG    EQU     07EFA50H
DMA_UR3T_CR     EQU     07EFA51H
DMA_UR3T_STA    EQU     07EFA52H
DMA_UR3T_AMT    EQU     07EFA53H
DMA_UR3T_DONE   EQU     07EFA54H
DMA_UR3T_TXAH   EQU     07EFA55H
DMA_UR3T_TXAL   EQU     07EFA56H
DMA_UR3R_CFG    EQU     07EFA58H
DMA_UR3R_CR     EQU     07EFA59H
DMA_UR3R_STA    EQU     07EFA5AH
DMA_UR3R_AMT    EQU     07EFA5BH
DMA_UR3R_DONE   EQU     07EFA5CH
DMA_UR3R_RXAH   EQU     07EFA5DH
DMA_UR3R_RXAL   EQU     07EFA5EH

DMA_UR4T_CFG    EQU     07EFA60H
DMA_UR4T_CR     EQU     07EFA61H
DMA_UR4T_STA    EQU     07EFA62H
DMA_UR4T_AMT    EQU     07EFA63H
DMA_UR4T_DONE   EQU     07EFA64H
DMA_UR4T_TXAH   EQU     07EFA65H
DMA_UR4T_TXAL   EQU     07EFA66H
DMA_UR4R_CFG    EQU     07EFA68H
DMA_UR4R_CR     EQU     07EFA69H
DMA_UR4R_STA    EQU     07EFA6AH
DMA_UR4R_AMT    EQU     07EFA6BH
DMA_UR4R_DONE   EQU     07EFA6CH
DMA_UR4R_RXAH   EQU     07EFA6DH
DMA_UR4R_RXAL   EQU     07EFA6EH

DMA_LCM_CFG     EQU     07EFA70H
DMA_LCM_CR      EQU     07EFA71H
DMA_LCM_STA     EQU     07EFA72H
DMA_LCM_AMT     EQU     07EFA73H
DMA_LCM_DONE    EQU     07EFA74H
DMA_LCM_TXAH    EQU     07EFA75H
DMA_LCM_TXAL    EQU     07EFA76H
DMA_LCM_RXAH    EQU     07EFA77H
DMA_LCM_RXAL    EQU     07EFA78H
DMA_LCM_ITVH    EQU     07EFA7EH
DMA_LCM_ITVL    EQU     07EFA7FH

DMA_M2M_AMTH    EQU     07EFA80H
DMA_M2M_DONEH   EQU     07EFA81H
DMA_ADC_AMTH    EQU     07EFA82H
DMA_ADC_DONEH   EQU     07EFA83H
DMA_SPI_AMTH    EQU     07EFA84H
DMA_SPI_DONEH   EQU     07EFA85H
DMA_LCM_AMTH    EQU     07EFA86H
DMA_LCM_DONEH   EQU     07EFA87H
DMA_UR1T_AMTH   EQU     07EFA88H
DMA_UR1T_DONEH  EQU     07EFA89H
DMA_UR1R_AMTH   EQU     07EFA8AH
DMA_UR1R_DONEH  EQU     07EFA8BH
DMA_UR2T_AMTH   EQU     07EFA8CH
DMA_UR2T_DONEH  EQU     07EFA8DH
DMA_UR2R_AMTH   EQU     07EFA8EH
DMA_UR2R_DONEH  EQU     07EFA8FH
DMA_UR3T_AMTH   EQU     07EFA90H
DMA_UR3T_DONEH  EQU     07EFA91H
DMA_UR3R_AMTH   EQU     07EFA92H
DMA_UR3R_DONEH  EQU     07EFA93H
DMA_UR4T_AMTH   EQU     07EFA94H
DMA_UR4T_DONEH  EQU     07EFA95H
DMA_UR4R_AMTH   EQU     07EFA96H
DMA_UR4R_DONEH  EQU     07EFA97H

DMA_I2CT_CFG    EQU     07EFA98H
DMA_I2CT_CR     EQU     07EFA99H
DMA_I2CT_STA    EQU     07EFA9AH
DMA_I2CT_AMT    EQU     07EFA9BH
DMA_I2CT_DONE   EQU     07EFA9CH
DMA_I2CT_TXAH   EQU     07EFA9DH
DMA_I2CT_TXAL   EQU     07EFA9EH
DMA_I2CR_CFG    EQU     07EFAA0H
DMA_I2CR_CR     EQU     07EFAA1H
DMA_I2CR_STA    EQU     07EFAA2H
DMA_I2CR_AMT    EQU     07EFAA3H
DMA_I2CR_DONE   EQU     07EFAA4H
DMA_I2CR_RXAH   EQU     07EFAA5H
DMA_I2CR_RXAL   EQU     07EFAA6H

DMA_I2CT_AMTH   EQU     07EFAA8H
DMA_I2CT_DONEH  EQU     07EFAA9H
DMA_I2CR_AMTH   EQU     07EFAAAH
DMA_I2CR_DONEH  EQU     07EFAABH
DMA_I2C_CR      EQU     07EFAADH
DMA_I2C_ST1     EQU     07EFAAEH
DMA_I2C_ST2     EQU     07EFAAFH

DMA_I2ST_CFG    EQU     07EFAB0H
DMA_I2ST_CR     EQU     07EFAB1H
DMA_I2ST_STA    EQU     07EFAB2H
DMA_I2ST_AMT    EQU     07EFAB3H
DMA_I2ST_DONE   EQU     07EFAB4H
DMA_I2ST_TXAH   EQU     07EFAB5H
DMA_I2ST_TXAL   EQU     07EFAB6H
DMA_I2SR_CFG    EQU     07EFAB8H
DMA_I2SR_CR     EQU     07EFAB9H
DMA_I2SR_STA    EQU     07EFABAH
DMA_I2SR_AMT    EQU     07EFABBH
DMA_I2SR_DONE   EQU     07EFABCH
DMA_I2SR_RXAH   EQU     07EFABDH
DMA_I2SR_RXAL   EQU     07EFABEH

DMA_I2ST_AMTH   EQU     07EFAC0H
DMA_I2ST_DONEH  EQU     07EFAC1H
DMA_I2SR_AMTH   EQU     07EFAC2H
DMA_I2SR_DONEH  EQU     07EFAC3H
DMA_I2C_ITVH    EQU     07EFAC4H
DMA_I2C_ITVL    EQU     07EFAC5H
DMA_I2S_ITVH    EQU     07EFAC6H
DMA_I2S_ITVL    EQU     07EFAC7H
DMA_UR1_ITVH    EQU     07EFAC8H
DMA_UR1_ITVL    EQU     07EFAC9H
DMA_UR2_ITVH    EQU     07EFACAH
DMA_UR2_ITVL    EQU     07EFACBH
DMA_UR3_ITVH    EQU     07EFACCH
DMA_UR3_ITVL    EQU     07EFACDH
DMA_UR4_ITVH    EQU     07EFACEH
DMA_UR4_ITVL    EQU     07EFACFH

DMA_QSPI_CFG    EQU     07EFAD0H
DMA_QSPI_CR     EQU     07EFAD1H
DMA_QSPI_STA    EQU     07EFAD2H
DMA_QSPI_AMT    EQU     07EFAD3H
DMA_QSPI_DONE   EQU     07EFAD4H
DMA_QSPI_TXAH   EQU     07EFAD5H
DMA_QSPI_TXAL   EQU     07EFAD6H
DMA_QSPI_RXAH   EQU     07EFAD7H
DMA_QSPI_RXAL   EQU     07EFAD8H
DMA_QSPI_AMTH   EQU     07EFADBH
DMA_QSPI_DONEH  EQU     07EFADCH
DMA_QSPI_ITVH   EQU     07EFADEH
DMA_QSPI_ITVL   EQU     07EFADFH

DMA_ADC2_CFG    EQU     07EFAE0H
DMA_ADC2_CR     EQU     07EFAE1H
DMA_ADC2_STA    EQU     07EFAE2H
DMA_ADC2_CFG2   EQU     07EFAE3H
DMA_ADC2_AMTH   EQU     07EFAE4H
DMA_ADC2_AMT    EQU     07EFAE5H
DMA_ADC2_DONEH  EQU     07EFAE6H
DMA_ADC2_DONE   EQU     07EFAE7H
DMA_ADC2_RXAH   EQU     07EFAE8H
DMA_ADC2_RXAL   EQU     07EFAE9H
DMA_ADC2_CHSW0  EQU     07EFAEAH
DMA_ADC2_CHSW1  EQU     07EFAEBH
DMA_ADC2_ITVH   EQU     07EFAEEH
DMA_ADC2_ITVL   EQU     07EFAEFH

DMA_P2P1_DEST   EQU     07EFAF0H
DMA_P2P1_SRC    EQU     07EFAF1H
DMA_P2P2_DEST   EQU     07EFAF2H
DMA_P2P2_SRC    EQU     07EFAF3H

P2P_SRC_UR1RX   EQU     01H
P2P_SRC_UR2RX   EQU     02H
P2P_SRC_UR3RX   EQU     03H
P2P_SRC_UR4RX   EQU     04H
P2P_SRC_SPI1RX  EQU     05H
P2P_SRC_I2C1RX  EQU     06H
P2P_SRC_LCMRX   EQU     07H
P2P_SRC_QSPIRX  EQU     08H
P2P_SRC_ADC1    EQU     09H
P2P_SRC_I2S1RX  EQU     0AH
P2P_SRC_UR5RX   EQU     0BH
P2P_SRC_UR6RX   EQU     0CH
P2P_SRC_UR7RX   EQU     0DH
P2P_SRC_UR8RX   EQU     0EH
P2P_SRC_SPI2RX  EQU     0FH
P2P_SRC_SPI3RX  EQU     10H
P2P_SRC_SPI4RX  EQU     11H
P2P_SRC_I2C2RX  EQU     12H
P2P_SRC_I2S2RX  EQU     13H
P2P_SRC_CAN1RX  EQU     16H
P2P_SRC_CAN2RX  EQU     17H
P2P_SRC_ADC2    EQU     18H

P2P_DEST_UR1TX  EQU     01H
P2P_DEST_UR2TX  EQU     02H
P2P_DEST_UR3TX  EQU     03H
P2P_DEST_UR4TX  EQU     04H
P2P_DEST_SPI1TX EQU     05H
P2P_DEST_I2C1TX EQU     06H
P2P_DEST_LCMTX  EQU     07H
P2P_DEST_QSPITX EQU     08H
P2P_DEST_I2S1TX EQU     0AH
P2P_DEST_UR5TX  EQU     0BH
P2P_DEST_UR6TX  EQU     0CH
P2P_DEST_UR7TX  EQU     0DH
P2P_DEST_UR8TX  EQU     0EH
P2P_DEST_SPI2TX EQU     0FH
P2P_DEST_SPI3TX EQU     10H
P2P_DEST_SPI4TX EQU     11H
P2P_DEST_I2C2TX EQU     12H
P2P_DEST_I2S2TX EQU     13H
P2P_DEST_DAC1TX EQU     14H
P2P_DEST_DAC2TX EQU     15H
P2P_DEST_CAN1TX EQU     16H
P2P_DEST_CAN2TX EQU     17H

DMA_ARB_CFG     EQU     07EFAF8H
DMA_ARB_STA     EQU     07EFAF9H

QSPI_CR1        EQU     07EF900H
QSPI_CR2        EQU     07EF901H
QSPI_CR3        EQU     07EF902H
QSPI_CR4        EQU     07EF903H
QSPI_DCR1       EQU     07EF904H
QSPI_DCR2       EQU     07EF905H
QSPI_SR1        EQU     07EF906H
QSPI_SR2        EQU     07EF907H
QSPI_FCR        EQU     07EF908H
QSPI_DLR1       EQU     07EF910H
QSPI_DLR2       EQU     07EF911H
QSPI_CCR1       EQU     07EF914H
QSPI_CCR2       EQU     07EF915H
QSPI_CCR3       EQU     07EF916H
QSPI_CCR4       EQU     07EF917H
QSPI_AR1        EQU     07EF918H
QSPI_AR2        EQU     07EF919H
QSPI_AR3        EQU     07EF91AH
QSPI_AR4        EQU     07EF91BH
QSPI_ABR        EQU     07EF91CH
QSPI_ABR1       EQU     07EF91CH
QSPI_ABR2       EQU     07EF91DH
QSPI_ABR3       EQU     07EF91EH
QSPI_ABR4       EQU     07EF91FH
QSPI_DR         EQU     07EF920H
QSPI_PSMKR1     EQU     07EF924H
QSPI_PSMAR1     EQU     07EF928H
QSPI_PIR1       EQU     07EF92CH
QSPI_PIR2       EQU     07EF92DH

PWMA_ENO2       EQU     07EF930H
PWMA_IOAUX2     EQU     07EF931H
PWMA_CR3        EQU     07EF932H
PWMA_SR3        EQU     07EF933H
PWMA_CCER3      EQU     07EF934H
PWMA_CCMR1X     EQU     07EF938H
PWMA_CCMR2X     EQU     07EF939H
PWMA_CCMR3X     EQU     07EF93AH
PWMA_CCMR4X     EQU     07EF93BH
PWMA_CCMR5      EQU     07EF93CH
PWMA_CCMR5X     EQU     07EF93DH
PWMA_CCMR6      EQU     07EF93EH
PWMA_CCMR6X     EQU     07EF93FH
PWMA_CCR5H      EQU     07EF940H
PWMA_CCR5L      EQU     07EF941H
PWMA_CCR5X      EQU     07EF942H
PWMA_CCR6H      EQU     07EF943H
PWMA_CCR6L      EQU     07EF944H
PWMA_DER        EQU     07EF948H
PWMA_DBA        EQU     07EF949H
PWMA_DBL        EQU     07EF94AH
PWMA_DMACR      EQU     07EF94BH

PWMC_ENO2       EQU     07EF950H
PWMC_IOAUX2     EQU     07EF951H
PWMC_CR3        EQU     07EF952H
PWMC_SR3        EQU     07EF953H
PWMC_CCER3      EQU     07EF954H
PWMC_CCMR1X     EQU     07EF958H
PWMC_CCMR2X     EQU     07EF959H
PWMC_CCMR3X     EQU     07EF95AH
PWMC_CCMR4X     EQU     07EF95BH
PWMC_CCMR5      EQU     07EF95CH
PWMC_CCMR5X     EQU     07EF95DH
PWMC_CCMR6      EQU     07EF95EH
PWMC_CCMR6X     EQU     07EF95FH
PWMC_CCR5H      EQU     07EF960H
PWMC_CCR5L      EQU     07EF961H
PWMC_CCR5X      EQU     07EF962H
PWMC_CCR6H      EQU     07EF963H
PWMC_CCR6L      EQU     07EF964H
PWMC_DER        EQU     07EF968H
PWMC_DBA        EQU     07EF969H
PWMC_DBL        EQU     07EF96AH
PWMC_DMACR      EQU     07EF96BH

HSPWMC_CFG      EQU     07EF970H
HSPWMC_ADR      EQU     07EF971H
HSPWMC_DAT      EQU     07EF972H
HSPWMC_ADRH     EQU     07EF973H
HSPWMD_CFG      EQU     07EF974H
HSPWMD_ADR      EQU     07EF975H
HSPWMD_DAT      EQU     07EF976H
HSPWMD_ADRH     EQU     07EF977H

DMA_PWMAT_CFG   EQU     07EF980H
DMA_PWMAT_CR    EQU     07EF981H
DMA_PWMAT_STA   EQU     07EF982H
DMA_PWMAT_AMTH  EQU     07EF984H
DMA_PWMAT_AMT   EQU     07EF985H
DMA_PWMAT_DONEH EQU     07EF986H
DMA_PWMAT_DONE  EQU     07EF987H
DMA_PWMAT_TXAH  EQU     07EF988H
DMA_PWMAT_TXAL  EQU     07EF989H
DMA_PWMA_ITVH   EQU     07EF98EH
DMA_PWMA_ITVL   EQU     07EF98FH

DMA_PWMAR_CFG   EQU     07EF990H
DMA_PWMAR_CR    EQU     07EF991H
DMA_PWMAR_STA   EQU     07EF992H
DMA_PWMAR_AMTH  EQU     07EF994H
DMA_PWMAR_AMT   EQU     07EF995H
DMA_PWMAR_DONEH EQU     07EF996H
DMA_PWMAR_DONE  EQU     07EF997H
DMA_PWMAR_RXAH  EQU     07EF998H
DMA_PWMAR_RXAL  EQU     07EF999H

DMA_PWMCT_CFG   EQU     07EF9A0H
DMA_PWMCT_CR    EQU     07EF9A1H
DMA_PWMCT_STA   EQU     07EF9A2H
DMA_PWMCT_AMTH  EQU     07EF9A4H
DMA_PWMCT_AMT   EQU     07EF9A5H
DMA_PWMCT_DONEH EQU     07EF9A6H
DMA_PWMCT_DONE  EQU     07EF9A7H
DMA_PWMCT_TXAH  EQU     07EF9A8H
DMA_PWMCT_TXAL  EQU     07EF9A9H
DMA_PWMC_ITVH   EQU     07EF9AEH
DMA_PWMC_ITVL   EQU     07EF9AFH

DMA_PWMCR_CFG   EQU     07EF9B0H
DMA_PWMCR_CR    EQU     07EF9B1H
DMA_PWMCR_STA   EQU     07EF9B2H
DMA_PWMCR_AMTH  EQU     07EF9B4H
DMA_PWMCR_AMT   EQU     07EF9B5H
DMA_PWMCR_DONEH EQU     07EF9B6H
DMA_PWMCR_DONE  EQU     07EF9B7H
DMA_PWMCR_RXAH  EQU     07EF9B8H
DMA_PWMCR_RXAL  EQU     07EF9B9H

P8PU            EQU     07EF9C0H
P9PU            EQU     07EF9C1H
PAPU            EQU     07EF9C2H
PBPU            EQU     07EF9C3H
PCPU            EQU     07EF9C4H
PDPU            EQU     07EF9C5H
PEPU            EQU     07EF9C6H
PFPU            EQU     07EF9C7H

P8NCS           EQU     07EF9C8H
P9NCS           EQU     07EF9C9H
PANCS           EQU     07EF9CAH
PBNCS           EQU     07EF9CBH
PCNCS           EQU     07EF9CCH
PDNCS           EQU     07EF9CDH
PENCS           EQU     07EF9CEH
PFNCS           EQU     07EF9CFH

P8SR            EQU     07EF9D0H
P9SR            EQU     07EF9D1H
PASR            EQU     07EF9D2H
PBSR            EQU     07EF9D3H
PCSR            EQU     07EF9D4H
PDSR            EQU     07EF9D5H
PESR            EQU     07EF9D6H
PFSR            EQU     07EF9D7H

P8DR            EQU     07EF9D8H
P9DR            EQU     07EF9D9H
PADR            EQU     07EF9DAH
PBDR            EQU     07EF9DBH
PCDR            EQU     07EF9DCH
PDDR            EQU     07EF9DDH
PEDR            EQU     07EF9DEH
PFDR            EQU     07EF9DFH

P8IE            EQU     07EF9E0H
P9IE            EQU     07EF9E1H
PAIE            EQU     07EF9E2H
PBIE            EQU     07EF9E3H
PCIE            EQU     07EF9E4H
PDIE            EQU     07EF9E5H
PEIE            EQU     07EF9E6H
PFIE            EQU     07EF9E7H

P8PD            EQU     07EF9F0H
P9PD            EQU     07EF9F1H
PAPD            EQU     07EF9F2H
PBPD            EQU     07EF9F3H
PCPD            EQU     07EF9F4H
PDPD            EQU     07EF9F5H
PEPD            EQU     07EF9F6H
PFPD            EQU     07EF9F7H

P8BP            EQU     07EF9F8H
P9BP            EQU     07EF9F9H
PABP            EQU     07EF9FAH
PBBP            EQU     07EF9FBH
PCBP            EQU     07EF9FCH
PDBP            EQU     07EF9FDH
PEBP            EQU     07EF9FEH
PFBP            EQU     07EF9FFH

SPI2CTL         EQU     07EF800H
SPI2STAT        EQU     07EF801H
SPI2DAT         EQU     07EF802H
SPI2TOTE        EQU     07EF803H
SPI2TOCR        EQU     07EF804H
SPI2TOSR        EQU     07EF805H
SPI2TOTH        EQU     07EF806H
SPI2TOTL        EQU     07EF807H
SPI2_CLKDIV     EQU     07EF808H
HSSPI2_CFG      EQU     07EF809H
HSSPI2_CFG2     EQU     07EF80AH
HSSPI2_STA      EQU     07EF80BH
HSSPI2_PSCR     EQU     07EF80CH

DMA_SPI2_CFG    EQU     07EF810H
DMA_SPI2_CR     EQU     07EF811H
DMA_SPI2_STA    EQU     07EF812H
DMA_SPI2_CFG2   EQU     07EF813H
DMA_SPI2_AMTH   EQU     07EF814H
DMA_SPI2_AMT    EQU     07EF815H
DMA_SPI2_DONEH  EQU     07EF816H
DMA_SPI2_DONE   EQU     07EF817H
DMA_SPI2_TXAH   EQU     07EF818H
DMA_SPI2_TXAL   EQU     07EF819H
DMA_SPI2_RXAH   EQU     07EF81AH
DMA_SPI2_RXAL   EQU     07EF81BH
DMA_SPI2_ITVH   EQU     07EF81EH
DMA_SPI2_ITVL   EQU     07EF81FH

SPI3CTL         EQU     07EF820H
SPI3STAT        EQU     07EF821H
SPI3DAT         EQU     07EF822H
SPI3TOTE        EQU     07EF823H
SPI3TOCR        EQU     07EF824H
SPI3TOSR        EQU     07EF825H
SPI3TOTH        EQU     07EF826H
SPI3TOTL        EQU     07EF827H
SPI3_CLKDIV     EQU     07EF828H
HSSPI3_CFG      EQU     07EF829H
HSSPI3_CFG2     EQU     07EF82AH
HSSPI3_STA      EQU     07EF82BH
HSSPI3_PSCR     EQU     07EF82CH

DMA_SPI3_CFG    EQU     07EF830H
DMA_SPI3_CR     EQU     07EF831H
DMA_SPI3_STA    EQU     07EF832H
DMA_SPI3_CFG2   EQU     07EF833H
DMA_SPI3_AMTH   EQU     07EF834H
DMA_SPI3_AMT    EQU     07EF835H
DMA_SPI3_DONEH  EQU     07EF836H
DMA_SPI3_DONE   EQU     07EF837H
DMA_SPI3_TXAH   EQU     07EF838H
DMA_SPI3_TXAL   EQU     07EF839H
DMA_SPI3_RXAH   EQU     07EF83AH
DMA_SPI3_RXAL   EQU     07EF83BH
DMA_SPI3_ITVH   EQU     07EF83EH
DMA_SPI3_ITVL   EQU     07EF83FH

I2C2CFG         EQU     07EF860H
I2C2MSCR        EQU     07EF861H
I2C2MSST        EQU     07EF862H
I2C2SLCR        EQU     07EF863H
I2C2SLST        EQU     07EF864H
I2C2SLADR       EQU     07EF865H
I2C2TXD         EQU     07EF866H
I2C2RXD         EQU     07EF867H
I2C2MSAUX       EQU     07EF868H
I2C2PSCR        EQU     07EF869H
I2C2TOTE        EQU     07EF86BH
I2C2TOCR        EQU     07EF86CH
I2C2TOSR        EQU     07EF86DH
I2C2TOTH        EQU     07EF86EH
I2C2TOTL        EQU     07EF86FH

DMA_I2C2T_CFG   EQU     07EF870H
DMA_I2C2T_CR    EQU     07EF871H
DMA_I2C2T_STA   EQU     07EF872H
DMA_I2C2T_AMTH  EQU     07EF874H
DMA_I2C2T_AMT   EQU     07EF875H
DMA_I2C2T_DONEH EQU     07EF876H
DMA_I2C2T_DONE  EQU     07EF877H
DMA_I2C2T_TXAH  EQU     07EF878H
DMA_I2C2T_TXAL  EQU     07EF879H

DMA_I2C2_CR     EQU     07EF87BH
DMA_I2C2_ST1    EQU     07EF87CH
DMA_I2C2_ST2    EQU     07EF87DH
DMA_I2C2_ITVH   EQU     07EF87EH
DMA_I2C2_ITVL   EQU     07EF87FH

DMA_I2C2R_CFG   EQU     07EF880H
DMA_I2C2R_CR    EQU     07EF881H
DMA_I2C2R_STA   EQU     07EF882H
DMA_I2C2R_AMTH  EQU     07EF884H
DMA_I2C2R_AMT   EQU     07EF885H
DMA_I2C2R_DONEH EQU     07EF886H
DMA_I2C2R_DONE  EQU     07EF887H
DMA_I2C2R_RXAH  EQU     07EF888H
DMA_I2C2R_RXAL  EQU     07EF889H

DMA_I2S2T_CFG   EQU     07EF890H
DMA_I2S2T_CR    EQU     07EF891H
DMA_I2S2T_STA   EQU     07EF892H
DMA_I2S2T_AMTH  EQU     07EF894H
DMA_I2S2T_AMT   EQU     07EF895H
DMA_I2S2T_DONEH EQU     07EF896H
DMA_I2S2T_DONE  EQU     07EF897H
DMA_I2S2T_TXAH  EQU     07EF898H
DMA_I2S2T_TXAL  EQU     07EF899H
DMA_I2S2_ITVH   EQU     07EF89EH
DMA_I2S2_ITVL   EQU     07EF89FH

DMA_I2S2R_CFG   EQU     07EF8A0H
DMA_I2S2R_CR    EQU     07EF8A1H
DMA_I2S2R_STA   EQU     07EF8A2H
DMA_I2S2R_AMTH  EQU     07EF8A4H
DMA_I2S2R_AMT   EQU     07EF8A5H
DMA_I2S2R_DONEH EQU     07EF8A6H
DMA_I2S2R_DONE  EQU     07EF8A7H
DMA_I2S2R_RXAH  EQU     07EF8A8H
DMA_I2S2R_RXAL  EQU     07EF8A9H

PWMC_ETRPS      EQU     07EF8B0H
PWMC_ENO        EQU     07EF8B1H
PWMC_PS         EQU     07EF8B2H
PWMC_IOAUX      EQU     07EF8B3H
PWMD_ETRPS      EQU     07EF8B4H
PWMD_ENO        EQU     07EF8B5H
PWMD_PS         EQU     07EF8B6H
PWMD_IOAUX      EQU     07EF8B7H
PWMC_PS2        EQU     07EF8B8H
PWMC_RCRH       EQU     07EF8B9H
PWMD_RCRH       EQU     07EF8BAH

PWMC_CR1        EQU     07EF8C0H
PWMC_CR2        EQU     07EF8C1H
PWMC_SMCR       EQU     07EF8C2H
PWMC_ETR        EQU     07EF8C3H
PWMC_IER        EQU     07EF8C4H
PWMC_SR1        EQU     07EF8C5H
PWMC_SR2        EQU     07EF8C6H
PWMC_EGR        EQU     07EF8C7H
PWMC_CCMR1      EQU     07EF8C8H
PWMC_CCMR2      EQU     07EF8C9H
PWMC_CCMR3      EQU     07EF8CAH
PWMC_CCMR4      EQU     07EF8CBH
PWMC_CCER1      EQU     07EF8CCH
PWMC_CCER2      EQU     07EF8CDH
PWMC_CNTRH      EQU     07EF8CEH
PWMC_CNTRL      EQU     07EF8CFH
PWMC_PSCRH      EQU     07EF8D0H
PWMC_PSCRL      EQU     07EF8D1H
PWMC_ARRH       EQU     07EF8D2H
PWMC_ARRL       EQU     07EF8D3H
PWMC_RCR        EQU     07EF8D4H
PWMC_CCR1H      EQU     07EF8D5H
PWMC_CCR1L      EQU     07EF8D6H
PWMC_CCR2H      EQU     07EF8D7H
PWMC_CCR2L      EQU     07EF8D8H
PWMC_CCR3H      EQU     07EF8D9H
PWMC_CCR3L      EQU     07EF8DAH
PWMC_CCR4H      EQU     07EF8DBH
PWMC_CCR4L      EQU     07EF8DCH
PWMC_BKR        EQU     07EF8DDH
PWMC_DTR        EQU     07EF8DEH
PWMC_OISR       EQU     07EF8DFH

PWMD_CR1        EQU     07EF8E0H
PWMD_CR2        EQU     07EF8E1H
PWMD_SMCR       EQU     07EF8E2H
PWMD_ETR        EQU     07EF8E3H
PWMD_IER        EQU     07EF8E4H
PWMD_SR1        EQU     07EF8E5H
PWMD_SR2        EQU     07EF8E6H
PWMD_EGR        EQU     07EF8E7H
PWMD_CCMR1      EQU     07EF8E8H
PWMD_CCMR2      EQU     07EF8E9H
PWMD_CCMR3      EQU     07EF8EAH
PWMD_CCMR4      EQU     07EF8EBH
PWMD_CCER1      EQU     07EF8ECH
PWMD_CCER2      EQU     07EF8EDH
PWMD_CNTRH      EQU     07EF8EEH
PWMD_CNTRL      EQU     07EF8EFH
PWMD_PSCRH      EQU     07EF8F0H
PWMD_PSCRL      EQU     07EF8F1H
PWMD_ARRH       EQU     07EF8F2H
PWMD_ARRL       EQU     07EF8F3H
PWMD_RCR        EQU     07EF8F4H
PWMD_CCR5H      EQU     07EF8F5H
PWMD_CCR5L      EQU     07EF8F6H
PWMD_CCR6H      EQU     07EF8F7H
PWMD_CCR6L      EQU     07EF8F8H
PWMD_CCR7H      EQU     07EF8F9H
PWMD_CCR7L      EQU     07EF8FAH
PWMD_CCR8H      EQU     07EF8FBH
PWMD_CCR8L      EQU     07EF8FCH
PWMD_BKR        EQU     07EF8FDH
PWMD_DTR        EQU     07EF8FEH
PWMD_OISR       EQU     07EF8FFH


P8OUT           EQU     07EF700H
P9OUT           EQU     07EF701H
PAOUT           EQU     07EF702H
PBOUT           EQU     07EF703H
PCOUT           EQU     07EF704H
PDOUT           EQU     07EF705H
PEOUT           EQU     07EF706H
PFOUT           EQU     07EF707H

P8IN            EQU     07EF708H
P9IN            EQU     07EF709H
PAIN            EQU     07EF70AH
PBIN            EQU     07EF70BH
PCIN            EQU     07EF70CH
PDIN            EQU     07EF70DH
PEIN            EQU     07EF70EH
PFIN            EQU     07EF70FH

P8M0            EQU     07EF710H
P9M0            EQU     07EF711H
PAM0            EQU     07EF712H
PBM0            EQU     07EF713H
PCM0            EQU     07EF714H
PDM0            EQU     07EF715H
PEM0            EQU     07EF716H
PFM0            EQU     07EF717H

P8M1            EQU     07EF718H
P9M1            EQU     07EF719H
PAM1            EQU     07EF71AH
PBM1            EQU     07EF71BH
PCM1            EQU     07EF71CH
PDM1            EQU     07EF71DH
PEM1            EQU     07EF71EH
PFM1            EQU     07EF71FH

P8SETB          EQU     07EF720H
P9SETB          EQU     07EF721H
PASETB          EQU     07EF722H
PBSETB          EQU     07EF723H
PCSETB          EQU     07EF724H
PDSETB          EQU     07EF725H
PESETB          EQU     07EF726H
PFSETB          EQU     07EF727H

P8CLRB          EQU     07EF728H
P9CLRB          EQU     07EF729H
PACLRB          EQU     07EF72AH
PBCLRB          EQU     07EF72BH
PCCLRB          EQU     07EF72CH
PDCLRB          EQU     07EF72DH
PECLRB          EQU     07EF72EH
PFCLRB          EQU     07EF72FH

S5CON           EQU     07EF740H
S5BUF           EQU     07EF741H
S5INTR          EQU     07EF742H
UR5TOTE         EQU     07EF743H
UR5TOCR         EQU     07EF744H
UR5TOSR         EQU     07EF745H
UR5TOTH         EQU     07EF746H
UR5TOTL         EQU     07EF747H

USART5CR1       EQU     07EF748H
USART5CR2       EQU     07EF749H
USART5CR3       EQU     07EF74AH
USART5CR4       EQU     07EF74BH
USART5CR5       EQU     07EF74CH
USART5GTR       EQU     07EF74DH
USART5BR1       EQU     07EF74EH
USART5BR2       EQU     07EF74FH

DMA_UR5T_CFG    EQU     07EF750H
DMA_UR5T_CR     EQU     07EF751H
DMA_UR5T_STA    EQU     07EF752H
DMA_UR5T_AMTH   EQU     07EF754H
DMA_UR5T_AMT    EQU     07EF755H
DMA_UR5T_DONEH  EQU     07EF756H
DMA_UR5T_DONE   EQU     07EF757H
DMA_UR5T_TXAH   EQU     07EF758H
DMA_UR5T_TXAL   EQU     07EF759H
DMA_UR5_ITVH    EQU     07EF75EH
DMA_UR5_ITVL    EQU     07EF75FH

DMA_UR5R_CFG    EQU     07EF760H
DMA_UR5R_CR     EQU     07EF761H
DMA_UR5R_STA    EQU     07EF762H
DMA_UR5R_AMTH   EQU     07EF764H
DMA_UR5R_AMT    EQU     07EF765H
DMA_UR5R_DONEH  EQU     07EF766H
DMA_UR5R_DONE   EQU     07EF767H
DMA_UR5R_RXAH   EQU     07EF768H
DMA_UR5R_RXAL   EQU     07EF769H

S5CFG           EQU     07EF76DH
S5ADDR          EQU     07EF76EH
S5ADEN          EQU     07EF76FH

S6CON           EQU     07EF770H
S6BUF           EQU     07EF771H
S6INTR          EQU     07EF772H
UR6TOTE         EQU     07EF773H
UR6TOCR         EQU     07EF774H
UR6TOSR         EQU     07EF775H
UR6TOTH         EQU     07EF776H
UR6TOTL         EQU     07EF777H

USART6CR1       EQU     07EF778H
USART6CR2       EQU     07EF779H
USART6CR3       EQU     07EF77AH
USART6CR4       EQU     07EF77BH
USART6CR5       EQU     07EF77CH
USART6GTR       EQU     07EF77DH
USART6BR1       EQU     07EF77EH
USART6BR2       EQU     07EF77FH

DMA_UR6T_CFG    EQU     07EF780H
DMA_UR6T_CR     EQU     07EF781H
DMA_UR6T_STA    EQU     07EF782H
DMA_UR6T_AMTH   EQU     07EF784H
DMA_UR6T_AMT    EQU     07EF785H
DMA_UR6T_DONEH  EQU     07EF786H
DMA_UR6T_DONE   EQU     07EF787H
DMA_UR6T_TXAH   EQU     07EF788H
DMA_UR6T_TXAL   EQU     07EF789H
DMA_UR6_ITVH    EQU     07EF78EH
DMA_UR6_ITVL    EQU     07EF78FH

DMA_UR6R_CFG    EQU     07EF790H
DMA_UR6R_CR     EQU     07EF791H
DMA_UR6R_STA    EQU     07EF792H
DMA_UR6R_AMTH   EQU     07EF794H
DMA_UR6R_AMT    EQU     07EF795H
DMA_UR6R_DONEH  EQU     07EF796H
DMA_UR6R_DONE   EQU     07EF797H
DMA_UR6R_RXAH   EQU     07EF798H
DMA_UR6R_RXAL   EQU     07EF799H

S6CFG           EQU     07EF79DH
S6ADDR          EQU     07EF79EH
S6ADEN          EQU     07EF79FH

S7CON           EQU     07EF7A0H
S7BUF           EQU     07EF7A1H
S7INTR          EQU     07EF7A2H
UR7TOTE         EQU     07EF7A3H
UR7TOCR         EQU     07EF7A4H
UR7TOSR         EQU     07EF7A5H
UR7TOTH         EQU     07EF7A6H
UR7TOTL         EQU     07EF7A7H

USART7CR1       EQU     07EF7A8H
USART7CR2       EQU     07EF7A9H
USART7CR3       EQU     07EF7AAH
USART7CR4       EQU     07EF7ABH
USART7CR5       EQU     07EF7ACH
USART7GTR       EQU     07EF7ADH
USART7BR1       EQU     07EF7AEH
USART7BR2       EQU     07EF7AFH

DMA_UR7T_CFG    EQU     07EF7B0H
DMA_UR7T_CR     EQU     07EF7B1H
DMA_UR7T_STA    EQU     07EF7B2H
DMA_UR7T_AMTH   EQU     07EF7B4H
DMA_UR7T_AMT    EQU     07EF7B5H
DMA_UR7T_DONEH  EQU     07EF7B6H
DMA_UR7T_DONE   EQU     07EF7B7H
DMA_UR7T_TXAH   EQU     07EF7B8H
DMA_UR7T_TXAL   EQU     07EF7B9H
DMA_UR7_ITVH    EQU     07EF7BEH
DMA_UR7_ITVL    EQU     07EF7BFH

DMA_UR7R_CFG    EQU     07EF7C0H
DMA_UR7R_CR     EQU     07EF7C1H
DMA_UR7R_STA    EQU     07EF7C2H
DMA_UR7R_AMTH   EQU     07EF7C4H
DMA_UR7R_AMT    EQU     07EF7C5H
DMA_UR7R_DONEH  EQU     07EF7C6H
DMA_UR7R_DONE   EQU     07EF7C7H
DMA_UR7R_RXAH   EQU     07EF7C8H
DMA_UR7R_RXAL   EQU     07EF7C9H

S7CFG           EQU     07EF7CDH
S7ADDR          EQU     07EF7CEH
S7ADEN          EQU     07EF7CFH

S8CON           EQU     07EF7D0H
S8BUF           EQU     07EF7D1H
S8INTR          EQU     07EF7D2H
UR8TOTE         EQU     07EF7D3H
UR8TOCR         EQU     07EF7D4H
UR8TOSR         EQU     07EF7D5H
UR8TOTH         EQU     07EF7D6H
UR8TOTL         EQU     07EF7D7H

USART8CR1       EQU     07EF7D8H
USART8CR2       EQU     07EF7D9H
USART8CR3       EQU     07EF7DAH
USART8CR4       EQU     07EF7DBH
USART8CR5       EQU     07EF7DCH
USART8GTR       EQU     07EF7DDH
USART8BR1       EQU     07EF7DEH
USART8BR2       EQU     07EF7DFH

DMA_UR8T_CFG    EQU     07EF7E0H
DMA_UR8T_CR     EQU     07EF7E1H
DMA_UR8T_STA    EQU     07EF7E2H
DMA_UR8T_AMTH   EQU     07EF7E4H
DMA_UR8T_AMT    EQU     07EF7E5H
DMA_UR8T_DONEH  EQU     07EF7E6H
DMA_UR8T_DONE   EQU     07EF7E7H
DMA_UR8T_TXAH   EQU     07EF7E8H
DMA_UR8T_TXAL   EQU     07EF7E9H
DMA_UR8_ITVH    EQU     07EF7EEH
DMA_UR8_ITVL    EQU     07EF7EFH

DMA_UR8R_CFG    EQU     07EF7F0H
DMA_UR8R_CR     EQU     07EF7F1H
DMA_UR8R_STA    EQU     07EF7F2H
DMA_UR8R_AMTH   EQU     07EF7F4H
DMA_UR8R_AMT    EQU     07EF7F5H
DMA_UR8R_DONEH  EQU     07EF7F6H
DMA_UR8R_DONE   EQU     07EF7F7H
DMA_UR8R_RXAH   EQU     07EF7F8H
DMA_UR8R_RXAL   EQU     07EF7F9H

S8CFG           EQU     07EF7FDH
S8ADDR          EQU     07EF7FEH
S8ADEN          EQU     07EF7FFH

PGA1_CR1        EQU     07EF600H
PGA1_CR2        EQU     07EF601H
PGA2_CR1        EQU     07EF604H
PGA2_CR2        EQU     07EF605H
PGA3_CR1        EQU     07EF608H
PGA3_CR2        EQU     07EF609H
PGA4_CR1        EQU     07EF60CH
PGA4_CR2        EQU     07EF60DH

DAC1_CR         EQU     07EF610H
DAC1_STA        EQU     07EF611H
DAC1_DATH       EQU     07EF612H
DAC1_DATL       EQU     07EF613H
DAC1_DIVH       EQU     07EF614H
DAC1_DIVL       EQU     07EF615H

DMA_DAC1_CFG    EQU     07EF618H
DMA_DAC1_CR     EQU     07EF619H
DMA_DAC1_STA    EQU     07EF61AH
DMA_DAC1_AMTH   EQU     07EF61CH
DMA_DAC1_AMT    EQU     07EF61DH
DMA_DAC1_DONEH  EQU     07EF61EH
DMA_DAC1_DONE   EQU     07EF61FH
DMA_DAC1_TXAH   EQU     07EF620H
DMA_DAC1_TXAL   EQU     07EF621H
DMA_DAC1_CR1    EQU     07EF623H
DMA_DAC1_ITVH   EQU     07EF626H
DMA_DAC1_ITVL   EQU     07EF627H

DAC2_CR         EQU     07EF628H
DAC2_STA        EQU     07EF629H
DAC2_DATH       EQU     07EF62AH
DAC2_DATL       EQU     07EF62BH
DAC2_DIVH       EQU     07EF62CH
DAC2_DIVL       EQU     07EF62DH

DMA_DAC2_CFG    EQU     07EF630H
DMA_DAC2_CR     EQU     07EF631H
DMA_DAC2_STA    EQU     07EF632H
DMA_DAC2_AMTH   EQU     07EF634H
DMA_DAC2_AMT    EQU     07EF635H
DMA_DAC2_DONEH  EQU     07EF636H
DMA_DAC2_DONE   EQU     07EF637H
DMA_DAC2_TXAH   EQU     07EF638H
DMA_DAC2_TXAL   EQU     07EF639H
DMA_DAC2_CR1    EQU     07EF63BH
DMA_DAC2_ITVH   EQU     07EF63EH
DMA_DAC2_ITVL   EQU     07EF63FH

DMA_PWMET_CFG   EQU     07EF668H
DMA_PWMET_CR    EQU     07EF669H
DMA_PWMET_STA   EQU     07EF66AH
DMA_PWMET_AMTH  EQU     07EF66CH
DMA_PWMET_AMT   EQU     07EF66DH
DMA_PWMET_DONEH EQU     07EF66EH
DMA_PWMET_DONE  EQU     07EF66FH
DMA_PWMET_TXAH  EQU     07EF670H
DMA_PWMET_TXAL  EQU     07EF671H
DMA_PWME_ITVH   EQU     07EF676H
DMA_PWME_ITVL   EQU     07EF677H

DMA_PWMER_CFG   EQU     07EF678H
DMA_PWMER_CR    EQU     07EF679H
DMA_PWMER_STA   EQU     07EF67AH
DMA_PWMER_AMTH  EQU     07EF67CH
DMA_PWMER_AMT   EQU     07EF67DH
DMA_PWMER_DONEH EQU     07EF67EH
DMA_PWMER_DONE  EQU     07EF67FH
DMA_PWMER_RXAH  EQU     07EF680H
DMA_PWMER_RXAL  EQU     07EF681H

HSPWME_CFG      EQU     07EF688H
HSPWME_ADR      EQU     07EF689H
HSPWME_DAT      EQU     07EF68AH
PWME_CLKDIV     EQU     07EF68BH
HSPWMF_CFG      EQU     07EF68CH
HSPWMF_ADR      EQU     07EF68DH
HSPWMF_DAT      EQU     07EF68EH
PWMF_CLKDIV     EQU     07EF68FH

PWME_ENO2       EQU     07EF690H
PWME_IOAUX2     EQU     07EF691H
PWME_CR3        EQU     07EF692H
PWME_SR3        EQU     07EF693H
PWME_CCER3      EQU     07EF694H
PWME_CCMR1X     EQU     07EF698H
PWME_CCMR2X     EQU     07EF699H
PWME_CCMR3X     EQU     07EF69AH
PWME_CCMR4X     EQU     07EF69BH
PWME_CCMR5      EQU     07EF69CH
PWME_CCMR5X     EQU     07EF69DH
PWME_CCMR6      EQU     07EF69EH
PWME_CCMR6X     EQU     07EF69FH
PWME_CCR5H      EQU     07EF6A0H
PWME_CCR5L      EQU     07EF6A1H
PWME_CCR5X      EQU     07EF6A2H
PWME_CCR6H      EQU     07EF6A3H
PWME_CCR6L      EQU     07EF6A4H
PWME_DER        EQU     07EF6A8H
PWME_DBA        EQU     07EF6A9H
PWME_DBL        EQU     07EF6AAH
PWME_DMACR      EQU     07EF6ABH

PWME_ETRPS      EQU     07EF6B0H
PWME_ENO        EQU     07EF6B1H
PWME_PS         EQU     07EF6B2H
PWME_IOAUX      EQU     07EF6B3H
PWMF_ETRPS      EQU     07EF6B4H
PWMF_ENO        EQU     07EF6B5H
PWMF_PS         EQU     07EF6B6H
PWMF_IOAUX      EQU     07EF6B7H
PWME_PS2        EQU     07EF6B8H
PWME_RCRH       EQU     07EF6B9H
PWMF_RCRH       EQU     07EF6BAH

PWME_CR1        EQU     07EF6C0H
PWME_CR2        EQU     07EF6C1H
PWME_SMCR       EQU     07EF6C2H
PWME_ETR        EQU     07EF6C3H
PWME_IER        EQU     07EF6C4H
PWME_SR1        EQU     07EF6C5H
PWME_SR2        EQU     07EF6C6H
PWME_EGR        EQU     07EF6C7H
PWME_CCMR1      EQU     07EF6C8H
PWME_CCMR2      EQU     07EF6C9H
PWME_CCMR3      EQU     07EF6CAH
PWME_CCMR4      EQU     07EF6CBH
PWME_CCER1      EQU     07EF6CCH
PWME_CCER2      EQU     07EF6CDH
PWME_CNTRH      EQU     07EF6CEH
PWME_CNTRL      EQU     07EF6CFH
PWME_PSCRH      EQU     07EF6D0H
PWME_PSCRL      EQU     07EF6D1H
PWME_ARRH       EQU     07EF6D2H
PWME_ARRL       EQU     07EF6D3H
PWME_RCR        EQU     07EF6D4H
PWME_CCR1H      EQU     07EF6D5H
PWME_CCR1L      EQU     07EF6D6H
PWME_CCR2H      EQU     07EF6D7H
PWME_CCR2L      EQU     07EF6D8H
PWME_CCR3H      EQU     07EF6D9H
PWME_CCR3L      EQU     07EF6DAH
PWME_CCR4H      EQU     07EF6DBH
PWME_CCR4L      EQU     07EF6DCH
PWME_BKR        EQU     07EF6DDH
PWME_DTR        EQU     07EF6DEH
PWME_OISR       EQU     07EF6DFH

PWMF_CR1        EQU     07EF6E0H
PWMF_CR2        EQU     07EF6E1H
PWMF_SMCR       EQU     07EF6E2H
PWMF_ETR        EQU     07EF6E3H
PWMF_IER        EQU     07EF6E4H
PWMF_SR1        EQU     07EF6E5H
PWMF_SR2        EQU     07EF6E6H
PWMF_EGR        EQU     07EF6E7H
PWMF_CCMR1      EQU     07EF6E8H
PWMF_CCMR2      EQU     07EF6E9H
PWMF_CCMR3      EQU     07EF6EAH
PWMF_CCMR4      EQU     07EF6EBH
PWMF_CCER1      EQU     07EF6ECH
PWMF_CCER2      EQU     07EF6EDH
PWMF_CNTRH      EQU     07EF6EEH
PWMF_CNTRL      EQU     07EF6EFH
PWMF_PSCRH      EQU     07EF6F0H
PWMF_PSCRL      EQU     07EF6F1H
PWMF_ARRH       EQU     07EF6F2H
PWMF_ARRL       EQU     07EF6F3H
PWMF_RCR        EQU     07EF6F4H
PWMF_CCR5H      EQU     07EF6F5H
PWMF_CCR5L      EQU     07EF6F6H
PWMF_CCR6H      EQU     07EF6F7H
PWMF_CCR6L      EQU     07EF6F8H
PWMF_CCR7H      EQU     07EF6F9H
PWMF_CCR7L      EQU     07EF6FAH
PWMF_CCR8H      EQU     07EF6FBH
PWMF_CCR8L      EQU     07EF6FCH
PWMF_BKR        EQU     07EF6FDH
PWMF_DTR        EQU     07EF6FEH
PWMF_OISR       EQU     07EF6FFH

P0OS            EQU     07EF500H
P1OS            EQU     07EF501H
P2OS            EQU     07EF502H
P3OS            EQU     07EF503H
P4OS            EQU     07EF504H
P5OS            EQU     07EF505H
P6OS            EQU     07EF506H
P7OS            EQU     07EF507H
P8OS            EQU     07EF508H
P9OS            EQU     07EF509H
PAOS            EQU     07EF50AH
PBOS            EQU     07EF50BH
PCOS            EQU     07EF50CH
PDOS            EQU     07EF50DH
PEOS            EQU     07EF50EH
PFOS            EQU     07EF50FH

P0OD            EQU     07EF510H
P1OD            EQU     07EF511H
P2OD            EQU     07EF512H
P3OD            EQU     07EF513H
P4OD            EQU     07EF514H
P5OD            EQU     07EF515H
P6OD            EQU     07EF516H
P7OD            EQU     07EF517H
P8OD            EQU     07EF518H
P9OD            EQU     07EF519H
PAOD            EQU     07EF51AH
PBOD            EQU     07EF51BH
PCOD            EQU     07EF51CH
PDOD            EQU     07EF51DH
PEOD            EQU     07EF51EH
PFOD            EQU     07EF51FH

DMA_CAN1T_CFG   EQU     07EF520H
DMA_CAN1T_CR    EQU     07EF521H
DMA_CAN1T_STA   EQU     07EF522H
DMA_CAN1T_AMTH  EQU     07EF524H
DMA_CAN1T_AMT   EQU     07EF525H
DMA_CAN1T_DONEH EQU     07EF526H
DMA_CAN1T_DONE  EQU     07EF527H
DMA_CAN1T_TXAH  EQU     07EF528H
DMA_CAN1T_TXAL  EQU     07EF529H
DMA_CAN1T_FRM   EQU     07EF52BH
DMA_CAN1T_FCNTH EQU     07EF52CH
DMA_CAN1T_FCNTL EQU     07EF52DH
DMA_CAN1_ITVH   EQU     07EF52EH
DMA_CAN1_ITVL   EQU     07EF52FH

DMA_CAN1R_CFG   EQU     07EF530H
DMA_CAN1R_CR    EQU     07EF531H
DMA_CAN1R_STA   EQU     07EF532H
CAN1_AUX_CR     EQU     07EF533H
DMA_CAN1R_AMTH  EQU     07EF534H
DMA_CAN1R_AMT   EQU     07EF535H
DMA_CAN1R_DONEH EQU     07EF536H
DMA_CAN1R_DONE  EQU     07EF537H
DMA_CAN1R_RXAH  EQU     07EF538H
DMA_CAN1R_RXAL  EQU     07EF539H
DMA_CAN1R_FRM   EQU     07EF53BH
DMA_CAN1R_FCNTH EQU     07EF53CH
DMA_CAN1R_FCNTL EQU     07EF53DH

DMA_CAN2T_CFG   EQU     07EF540H
DMA_CAN2T_CR    EQU     07EF541H
DMA_CAN2T_STA   EQU     07EF542H
DMA_CAN2T_AMTH  EQU     07EF544H
DMA_CAN2T_AMT   EQU     07EF545H
DMA_CAN2T_DONEH EQU     07EF546H
DMA_CAN2T_DONE  EQU     07EF547H
DMA_CAN2T_TXAH  EQU     07EF548H
DMA_CAN2T_TXAL  EQU     07EF549H
DMA_CAN2T_FRM   EQU     07EF54BH
DMA_CAN2T_FCNTH EQU     07EF54CH
DMA_CAN2T_FCNTL EQU     07EF54DH
DMA_CAN2_ITVH   EQU     07EF54EH
DMA_CAN2_ITVL   EQU     07EF54FH

DMA_CAN2R_CFG   EQU     07EF550H
DMA_CAN2R_CR    EQU     07EF551H
CAN2_AUX_CR     EQU     07EF553H
DMA_CAN2R_STA   EQU     07EF552H
DMA_CAN2R_AMTH  EQU     07EF554H
DMA_CAN2R_AMT   EQU     07EF555H
DMA_CAN2R_DONEH EQU     07EF556H
DMA_CAN2R_DONE  EQU     07EF557H
DMA_CAN2R_RXAH  EQU     07EF558H
DMA_CAN2R_RXAL  EQU     07EF559H
DMA_CAN2R_FRM   EQU     07EF55BH
DMA_CAN2R_FCNTH EQU     07EF55CH
DMA_CAN2R_FCNTL EQU     07EF55DH

IAP_XDATA0      EQU     07EF5F0H
IAP_XDATA1      EQU     07EF5F1H
IAP_XDATA2      EQU     07EF5F2H
IAP_XDATA3      EQU     07EF5F3H
IAP_XDATA4      EQU     07EF5F4H
IAP_XDATA5      EQU     07EF5F5H
IAP_XDATA6      EQU     07EF5F6H
IAP_XDATA7      EQU     07EF5F7H
IAP_XDATA8      EQU     07EF5F8H
IAP_XDATA9      EQU     07EF5F9H
IAP_XDATAA      EQU     07EF5FAH
IAP_XDATAB      EQU     07EF5FBH
IAP_XDATAC      EQU     07EF5FCH
IAP_XDATAD      EQU     07EF5FDH
IAP_XDATAE      EQU     07EF5FEH
IAP_XDATAF      EQU     07EF5FFH

CAN_RBUF        EQU     07EF400H
CAN_TBUF        EQU     07EF450H
CAN_TTS         EQU     07EF498H
CAN_CFG_STAT    EQU     07EF4A0H
CAN_TCMD        EQU     07EF4A1H
CAN_TCTRL       EQU     07EF4A2H
CAN_RCTRL       EQU     07EF4A3H
CAN_TIE         EQU     07EF4A4H
CAN_RTIF        EQU     07EF4A5H
CAN_ERRINT      EQU     07EF4A6H
CAN_LIMIT       EQU     07EF4A7H
CAN_S_SEG1      EQU     07EF4A8H
CAN_S_SEG2      EQU     07EF4A9H
CAN_S_SJW       EQU     07EF4AAH
CAN_S_PRESC     EQU     07EF4ABH
CAN_F_SEG1      EQU     07EF4ACH
CAN_F_SEG2      EQU     07EF4ADH
CAN_F_SJW       EQU     07EF4AEH
CAN_F_PRESC     EQU     07EF4AFH
CAN_EALCAP      EQU     07EF4B0H
CAN_TDC         EQU     07EF4B1H
CAN_RECNT       EQU     07EF4B2H
CAN_TECNT       EQU     07EF4B3H
CAN_ACFCTRL     EQU     07EF4B4H
CAN_TIMECFG     EQU     07EF4B5H
CAN_ACF_EN0     EQU     07EF4B6H
CAN_ACF_EN1     EQU     07EF4B7H
CAN_ACF0        EQU     07EF4B8H
CAN_ACF1        EQU     07EF4B9H
CAN_ACF2        EQU     07EF4BAH
CAN_ACF3        EQU     07EF4BBH
CAN_VER0        EQU     07EF4BCH
CAN_VER1        EQU     07EF4BDH
CAN_TBSLOT      EQU     07EF4BEH
CAN_TTCFG       EQU     07EF4BFH
CAN_REF_MSG0    EQU     07EF4C0H
CAN_REF_MSG1    EQU     07EF4C1H
CAN_REF_MSG2    EQU     07EF4C2H
CAN_REF_MSG3    EQU     07EF4C3H
CAN_TRIG_CFG0   EQU     07EF4C4H
CAN_TRIG_CFG1   EQU     07EF4C5H
CAN_TT_CFG0     EQU     07EF4C6H
CAN_TT_CFG1     EQU     07EF4C7H
CAN_TT_WTRIG0   EQU     07EF4C8H
CAN_TT_WTRIG1   EQU     07EF4C9H

P0IM2           EQU     07EF4E0H
P1IM2           EQU     07EF4E1H
P2IM2           EQU     07EF4E2H
P3IM2           EQU     07EF4E3H
P4IM2           EQU     07EF4E4H
P5IM2           EQU     07EF4E5H
P6IM2           EQU     07EF4E6H
P7IM2           EQU     07EF4E7H
P8IM2           EQU     07EF4E8H
P9IM2           EQU     07EF4E9H
PAIM2           EQU     07EF4EAH
PBIM2           EQU     07EF4EBH
PCIM2           EQU     07EF4ECH
PDIM2           EQU     07EF4EDH
PEIM2           EQU     07EF4EEH
PFIM2           EQU     07EF4EFH

CPU_CRR_CFG     EQU     07EF4F0H
CPU_CRR_KEY0    EQU     07EF4F1H
CPU_CRR_KEY1    EQU     07EF4F2H
CPU_CRR_KEY2    EQU     07EF4F3H
CRR_READ_SELH   EQU     07EF4F4H
CRR_READ_SELL   EQU     07EF4F5H
CRR_READ_DATA   EQU     07EF4F6H

IO_WUP_PRD      EQU     07EF4F8H
CPU_WUP_PRD     EQU     07EF4F9H
CPU_STOP_CNTH   EQU     07EF4FAH
CPU_STOP_CNTL   EQU     07EF4FBH

CAN2_RBUF       EQU     07EF300H
CAN2_TBUF       EQU     07EF350H
CAN2_TTS        EQU     07EF398H
CAN2_CFG_STAT   EQU     07EF3A0H
CAN2_TCMD       EQU     07EF3A1H
CAN2_TCTRL      EQU     07EF3A2H
CAN2_RCTRL      EQU     07EF3A3H
CAN2_TIE        EQU     07EF3A4H
CAN2_RTIF       EQU     07EF3A5H
CAN2_ERRINT     EQU     07EF3A6H
CAN2_LIMIT      EQU     07EF3A7H
CAN2_S_SEG1     EQU     07EF3A8H
CAN2_S_SEG2     EQU     07EF3A9H
CAN2_S_SJW      EQU     07EF3AAH
CAN2_S_PRESC    EQU     07EF3ABH
CAN2_F_SEG1     EQU     07EF3ACH
CAN2_F_SEG2     EQU     07EF3ADH
CAN2_F_SJW      EQU     07EF3AEH
CAN2_F_PRESC    EQU     07EF3AFH
CAN2_EALCAP     EQU     07EF3B0H
CAN2_TDC        EQU     07EF3B1H
CAN2_RECNT      EQU     07EF3B2H
CAN2_TECNT      EQU     07EF3B3H
CAN2_ACFCTRL    EQU     07EF3B4H
CAN2_TIMECFG    EQU     07EF3B5H
CAN2_ACF_EN0    EQU     07EF3B6H
CAN2_ACF_EN1    EQU     07EF3B7H
CAN2_ACF0       EQU     07EF3B8H
CAN2_ACF1       EQU     07EF3B9H
CAN2_ACF2       EQU     07EF3BAH
CAN2_ACF3       EQU     07EF3BBH
CAN2_VER0       EQU     07EF3BCH
CAN2_VER1       EQU     07EF3BDH
CAN2_TBSLOT     EQU     07EF3BEH
CAN2_TTCFG      EQU     07EF3BFH
CAN2_REF_MSG0   EQU     07EF3C0H
CAN2_REF_MSG1   EQU     07EF3C1H
CAN2_REF_MSG2   EQU     07EF3C2H
CAN2_REF_MSG3   EQU     07EF3C3H
CAN2_TRIG_CFG0  EQU     07EF3C4H
CAN2_TRIG_CFG1  EQU     07EF3C5H
CAN2_TT_CFG0    EQU     07EF3C6H
CAN2_TT_CFG1    EQU     07EF3C7H
CAN2_TT_WTRIG0  EQU     07EF3C8H
CAN2_TT_WTRIG1  EQU     07EF3C9H

;USB Control Regiter

FADDR           EQU     0
POWER           EQU     1
INTRIN1         EQU     2
INTRIN2         EQU     3
INTROUT1        EQU     4
INTROUT2        EQU     5
INTRUSB         EQU     6
INTRIN1E        EQU     7
INTRIN2E        EQU     8
INTROUT1E       EQU     9
INTROUT2E       EQU     10
INTRUSBE        EQU     11
FRAME1          EQU     12
FRAME2          EQU     13
INDEX           EQU     14
INMAXP          EQU     16
CSR0            EQU     17
INCSR1          EQU     17
INCSR2          EQU     18
OUTMAXP         EQU     19
OUTCSR1         EQU     20
OUTCSR2         EQU     21
COUNT0          EQU     22
OUTCOUNT1       EQU     22
OUTCOUNT2       EQU     23
FIFO0           EQU     32
FIFO1           EQU     33
FIFO2           EQU     34
FIFO3           EQU     35
FIFO4           EQU     36
FIFO5           EQU     37
FIFO6           EQU     38
FIFO7           EQU     39
FIFO8           EQU     40
FIFO9           EQU     41
FIFO10          EQU     42
FIFO11          EQU     43
FIFO12          EQU     44
FIFO13          EQU     45
FIFO14          EQU     46
FIFO15          EQU     47
UTRKCTL         EQU     48
UTRKSTS         EQU     49

/////////////////////////////////////////////////

$RESTORE

