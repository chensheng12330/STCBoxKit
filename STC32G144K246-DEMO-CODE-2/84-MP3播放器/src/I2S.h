#ifndef __I2S_H__
#define __I2S_H__

#include "config.h"
void I2S_Init(void);

void send_pcm_data(u16* buffer,u16 len);

void I2S_Run();
void	SetHeadPhoneVolume(u16 vol);
#endif
