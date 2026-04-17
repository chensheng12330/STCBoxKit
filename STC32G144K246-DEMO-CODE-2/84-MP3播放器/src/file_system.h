#ifndef _H_FILE_SYSTEM
#define _H_FILE_SYSTEM

#include "config.h"
#include "SD.h"
#include "spi.h"
#include "stdio.h"
#include "ff.h"


//#define USB_SD_TEST 1
#define FILE_LIST_MAX_COUNT 10
#define FATFS_SD_PATH "SD:"

// 文件信息结构体
typedef struct {
    char name[256];      // 文件名
    DWORD size;          // 文件大小
    BYTE attrib;         // 文件属性
} FileInfo;

// 全局文件列表
extern FileInfo xdata file_list[FILE_LIST_MAX_COUNT];
extern u16 xdata file_list_count;
extern bit fsInitFlag;

char * str_concat(const char *dest, const char *src);

u8 file_sys_init(const char *rootPath);
void fatFsTest(const char *rootPath);
void GetDiskInfo(const char *rootPath);
u8 is_file(const char *path);
u8 list_files(const char *rootPath);
u8 get_file_by_index(u16 index, char *file_path);

#endif
