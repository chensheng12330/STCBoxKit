#ifndef _DISKIO_W25QXX_H
#define _DISKIO_W25QXX_H

#include "ff.h"
#include "diskio.h"
DSTATUS W25QXX_disk_status();
DSTATUS W25QXX_disk_initialize();
DSTATUS W25QXX_disk_read(BYTE*buff,LBA_t sector,UINT count);
DSTATUS W25QXX_disk_write(const BYTE*buff,LBA_t sector,UINT count);
DSTATUS W25QXX_disk_ioctl(BYTE cmd,void *buff);

#endif