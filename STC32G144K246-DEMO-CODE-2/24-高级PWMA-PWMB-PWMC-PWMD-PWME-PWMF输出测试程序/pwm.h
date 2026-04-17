/*---------------------------------------------------------------------*/
/* --- Web: www.STCAI.com ---------------------------------------------*/
/* --- BBS: www.STCAIMCU.com  -----------------------------------------*/
/*---------------------------------------------------------------------*/

#ifndef _PWM_H
#define _PWM_H

#include "..\comm\STC32G144K246.h"

typedef 	unsigned char	u8;
typedef 	unsigned int	u16;
typedef 	unsigned long	u32;

/**************************************************************************/

#define MAIN_Fosc   48000000UL

/**************************************************************************/

#define PWMA1_1     0x00    //P:P1.0  N:P1.1
#define PWMA1_2     0x01    //P:P2.0  N:P2.1
#define PWMA1_3     0x02    //P:P6.0  N:P6.1

#define PWMA2_1     0x00    //P:P1.2/P5.4  N:P1.3
#define PWMA2_2     0x04    //P:P2.2  N:P2.3
#define PWMA2_3     0x08    //P:P6.2  N:P6.3

#define PWMA3_1     0x00    //P:P1.4  N:P1.5
#define PWMA3_2     0x10    //P:P2.4  N:P2.5
#define PWMA3_3     0x20    //P:P6.4  N:P6.5

#define PWMA4_1     0x00    //P:P1.6  N:P1.7
#define PWMA4_2     0x40    //P:P2.6  N:P2.7
#define PWMA4_3     0x80    //P:P6.6  N:P6.7
#define PWMA4_4     0xC0    //P:P3.4  N:P3.3

#define ENO1P       0x01
#define ENO1N       0x02
#define ENO2P       0x04
#define ENO2N       0x08
#define ENO3P       0x10
#define ENO3N       0x20
#define ENO4P       0x40
#define ENO4N       0x80

/**************************************************************************/

#define PWMB5_1     0x00	//P2.0
#define PWMB5_2     0x01	//P1.7
#define PWMB5_3     0x02	//P0.0
#define PWMB5_4     0x03	//P7.4

#define PWMB6_1     0x00	//P2.1
#define PWMB6_2     0x04	//P5.4
#define PWMB6_3     0x08	//P0.1
#define PWMB6_4     0x0C	//P7.5

#define PWMB7_1     0x00	//P2.2
#define PWMB7_2     0x10	//P3.3
#define PWMB7_3     0x20	//P0.2
#define PWMB7_4     0x30	//P7.6

#define PWMB8_1     0x00	//P2.3
#define PWMB8_2     0x40	//P3.4
#define PWMB8_3     0x80	//P0.3
#define PWMB8_4     0xC0	//P7.7

#define ENO5P       0x01
#define ENO6P       0x04
#define ENO7P       0x10
#define ENO8P       0x40

/**************************************************************************/

#define PWMC1_1     0x00    //P:P6.0  N:P6.1
#define PWMC1_2     0x01    //P:P8.0  N:P8.1
#define PWMC1_3     0x02    //P:P4.0  N:P4.1
#define PWMC1_4     0x03    //P:PB.0  N:PB.1

#define PWMC2_1     0x00    //P:P6.2  N:P6.3
#define PWMC2_2     0x04    //P:P8.2  N:P8.3
#define PWMC2_3     0x08    //P:P4.2  N:P4.3
#define PWMC2_4     0x0C    //P:PB.2  N:PB.3

#define PWMC3_1     0x00    //P:P6.4  N:P6.5
#define PWMC3_2     0x10    //P:P8.4  N:P8.5
#define PWMC3_3     0x20    //P:P4.4  N:P4.5
#define PWMC3_4     0x30    //P:PB.4  N:PB.5

#define PWMC4_1     0x00    //P:P6.6  N:P6.7
#define PWMC4_2     0x40    //P:P8.6  N:P8.7
#define PWMC4_3     0x80    //P:P4.6  N:P4.7
#define PWMC4_4     0xC0    //P:PB.6  N:PB.7

/**************************************************************************/

#define PWMD5_1     0x00	//P2.4
#define PWMD5_2     0x01	//P8.1
#define PWMD5_3     0x02	//P5.0
#define PWMD5_4     0x03	//PB.4

#define PWMD6_1     0x00	//P2.5
#define PWMD6_2     0x04	//P8.3
#define PWMD6_3     0x08	//P5.1
#define PWMD6_4     0x0C	//PB.5

#define PWMD7_1     0x00	//P2.6
#define PWMD7_2     0x10	//P8.5
#define PWMD7_3     0x20	//P5.2
#define PWMD7_4     0x30	//PB.6

#define PWMD8_1     0x00	//P2.7
#define PWMD8_2     0x40	//P8.7
#define PWMD8_3     0x80	//P5.3
#define PWMD8_4     0xC0	//PB.7

/**************************************************************************/

#define PWME1_1     0x00    //P:P7.0  N:P7.1
#define PWME1_2     0x01    //P:P9.0  N:P9.1
#define PWME1_3     0x02    //P:PA.0  N:PA.1

#define PWME2_1     0x00    //P:P7.2  N:P7.3
#define PWME2_2     0x04    //P:P9.2  N:P9.3
#define PWME2_3     0x08    //P:PA.2  N:PA.3

#define PWME3_1     0x00    //P:P7.4  N:P7.5
#define PWME3_2     0x10    //P:P9.4  N:P9.5
#define PWME3_3     0x20    //P:PA.4  N:PA.5

#define PWME4_1     0x00    //P:P7.6  N:P7.7
#define PWME4_2     0x40    //P:P9.6  N:P9.7
#define PWME4_3     0x80    //P:PA.6  N:PA.7

/**************************************************************************/

#define PWMF5_1     0x00	//P7.0
#define PWMF5_2     0x01	//PA.1
#define PWMF5_3     0x02	//P9.0

#define PWMF6_1     0x00	//P7.1
#define PWMF6_2     0x04	//PA.3
#define PWMF6_3     0x08	//P9.1

#define PWMF7_1     0x00	//P7.2
#define PWMF7_2     0x10	//PA.5
#define PWMF7_3     0x20	//P9.2

#define PWMF8_1     0x00	//P7.3
#define PWMF8_2     0x40	//PA.7
#define PWMF8_3     0x80	//P9.3

/*******************************************************************************
 * Global variable definitions ('extern')
 ******************************************************************************/



/*******************************************************************************
  Global function prototypes (definition in C source)
 ******************************************************************************/

void PWMA_Init(void);
void PWMB_Init(void);
void PWMC_Init(void);
void PWMD_Init(void);
void PWME_Init(void);
void PWMF_Init(void);

#endif