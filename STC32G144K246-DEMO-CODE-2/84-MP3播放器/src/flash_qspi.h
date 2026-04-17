#ifndef __FLASH_SPI_H__
#define __FLASH_SPI_H__

#include "config.h"

BOOL flash_is_busy();
BYTE flash_read_status1();
BYTE flash_read_status2();
BYTE flash_read_status3();
void flash_read_all_status();
void flash_write_status(BYTE status1, BYTE status2);
void flash_reset_status();
void flash_reset();
BOOL flash_read_id();
void flash_read_data(DWORD addr, WORD size, BYTE xdata *pdat);
void flash_read_data_dma(DWORD addr, WORD size, BYTE xdata *pdat);
void flash_write_enable();
void flash_write_data(DWORD addr, WORD size, BYTE xdata *pdat);
void flash_erase_sector(DWORD addr);
void flash_read_2_spi(DWORD addr, WORD len);

BYTE flash_spi_shift(BYTE dat);
BYTE flash_spi_rcv();

void usart1_tx_dma(WORD size, BYTE xdata *pdat);
void usart1_rx_dma(WORD size, BYTE xdata *pdat);

#endif