/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/* --- BBS: www.STCAIMCU.com  -----------------------------------------*/
/*---------------------------------------------------------------------*/

#ifndef _TIMER_H
#define _TIMER_H

#include "..\..\comm\STC32G144K246.h"

typedef 	unsigned char	u8;
typedef 	unsigned int	u16;
typedef 	unsigned long	u32;

/******************************************************************************/

#define MAIN_Fosc        48000000UL

/*******************************************************************************
 * Global variable definitions ('extern')
 ******************************************************************************/


/*******************************************************************************
  Global function prototypes (definition in C source)
 ******************************************************************************/

void Timer0_init(void);
void Timer1_init(void);
void Timer2_init(void);
void Timer3_init(void);
void Timer4_init(void);
void Timer5_init(void);
void Timer6_init(void);
void Timer7_init(void);
void Timer8_init(void);
void Timer9_init(void);
void Timer10_init(void);
void Timer11_init(void);
void Timer17_init(void);
void Timer18_init(void);

#endif