#ifndef _DISKIO_SD_H
#define _DISKIO_SD_H

#include "ff.h"
#include "diskio.h"
DSTATUS SD_disk_status();
DSTATUS SD_disk_initialize();
DSTATUS SD_disk_read(BYTE*buff,LBA_t sector,UINT count);
DSTATUS SD_disk_write(const BYTE*buff,LBA_t sector,UINT count);
DSTATUS SD_disk_ioctl(BYTE cmd,void *buff);

#endif