#include "flash_qspi.h"
#include "qspi.h"
#include "w25qxx.h"
BOOL flash_is_busy()
{
    return QSPI_CheckBusy();
}
void flash_read_data(DWORD addr, WORD size, BYTE xdata *pdat){
	W25Q_FastRead_6B(addr, pdat, size);
}
void flash_read_data_dma(DWORD addr, WORD size, BYTE xdata *pdat){
//	W25Q_FastRead_6B(addr, pdat, size);
//	QSPI_CR3 = 0x00;       // 关闭QSPI中断
//	DMA_QSPI_CFG &= ~0x80;// 关闭QSPI_DMA中断
	W25Q_DMA_FastRead_6B(addr, pdat, size);
	
}