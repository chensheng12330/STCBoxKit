#ifndef __EEPROM_H
#define __EEPROM_H

#include "stc.h"

void IapIdle();
char IapRead(unsigned long addr); 
void IapProgram(unsigned long addr, char dat);
void IapErase(unsigned long addr);


#endif

