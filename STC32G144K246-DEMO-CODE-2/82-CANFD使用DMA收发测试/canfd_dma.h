/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/* --- BBS: www.STCAIMCU.com  -----------------------------------------*/
/*---------------------------------------------------------------------*/

#ifndef _CAN_FD_DMA_H
#define _CAN_FD_DMA_H

#include "def.h"

#define TX_ADDR_ALIGN    1
#define RX_ADDR_ALIGN    1

#define DMA_CAN1T_Trig()  DMA_CAN1T_CR |= 0x40
#define DMA_CAN1R_Trig()  DMA_CAN1R_CR |= 0x40
#define DMA_CAN2T_Trig()  DMA_CAN2T_CR |= 0x40
#define DMA_CAN2R_Trig()  DMA_CAN2R_CR |= 0x40

/*******************************************************************************
 * Global variable definitions ('extern')
 ******************************************************************************/

extern bit Can1DmaTxFlag;
extern bit Can1DmaRxFlag;
extern bit Can2DmaTxFlag;
extern bit Can2DmaRxFlag;

extern uint8_t xdata DmaTxBuffer[256];
extern uint8_t xdata DmaRxBuffer[256];

/*******************************************************************************
  Global function prototypes (definition in C source)
 ******************************************************************************/

void Can1_DMA_Config(void);
void Can2_DMA_Config(void);
void CANFD_DMA_LoadData(void);

#endif