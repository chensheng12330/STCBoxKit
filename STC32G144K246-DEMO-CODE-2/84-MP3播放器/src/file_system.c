#include "file_system.h"
#include "string.h"
FATFS xdata fs; // 磁盘工作区
FIL xdata file; // 文件工作区

bit fsInitFlag;
// 全局文件列表
FileInfo xdata file_list[FILE_LIST_MAX_COUNT];
u16 xdata file_list_count = 0;

// 字符串拼接函数
char *str_concat(const char *dest, const char *src)
{
  static char buffer[FF_MAX_LFN];
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, dest);
  strcat(buffer, src);
  return buffer;
}

/*---------------------------------------------------------
获取磁盘大小和使用量
----------------------------------------------------------*/
void GetDiskInfo(const char *rootPath)
{
  FATFS *pfs;
  u32 total, used, free;
  BYTE fs_type;
  const char *fs_type_str;

  f_getfree(rootPath, &free, &pfs);
  total = (pfs->n_fatent - 2) * pfs->csize; // 总扇区数
  free *= pfs->csize;                       // 空闲扇区数
  used = total - free;                      // 已使用扇区数

  // 使用量转换为百分比
  used = used * 100ul / total;

  // 单位转换为KB,先乘扇区大小,再除1024
  total = total * 512ul / 1024ul;

  // 获取文件系统类型
  fs_type = fs.fs_type;
  switch (fs_type)
  {
  case FS_FAT12:
    fs_type_str = "FAT12";
    break;
  case FS_FAT16:
    fs_type_str = "FAT16";
    break;
  case FS_FAT32:
    fs_type_str = "FAT32";
    break;
  default:
    fs_type_str = "Unknown";
    break;
  }

  // 打印文件系统信息
  printf("File System Information:\n");
  printf("File System Type: %s\n", fs_type_str);

  // 打印时以MB为单位,再次除1024分别计算整数和小数部分
  printf("容量: %lu.%.3lu MB  已使用: %lu%%\n\n", total / 1024ul, total % 1024ul * 1000ul / 1024ul, used);
}

/*---------------------------------------------------------
演示FATFS 基本操作
----------------------------------------------------------*/
// 判断指定路径是否为文件
u8 is_file(const char *path)
{
  FILINFO fno;
  FRESULT res;

  // 获取文件信息
  res = f_stat(path, &fno);
  if (res != FR_OK)
  {
    // 获取文件信息失败，可能文件不存在
    return 0;
  }

  // 检查属性是否为目录
  if (fno.fattrib & AM_DIR)
  {
    // 是目录，不是文件
    return 0;
  }

  // 不是目录，是文件
  return 1;
}
u8 file_sys_init(const char *rootPath)
{
  
  u8 retryTimes = 2;
  FRESULT res;
  // 默认格式化为FAT16
  // FAT32文件系统的最小分区容量为512MB。
  MKFS_PARM defopt = {FM_ANY, 0, 0, 0, 0};
  // 调试用, 如果每次上电都格式化, 则此句解除注销
  // res = f_mkfs(rootPath, &defopt, &file.buf[0], FF_MAX_SS );   //格式化,自动参数
  // printf("格式化:%u\n",res );
  if(fsInitFlag) return 1;
  while (1)
  { // 挂载磁盘
    res = f_mount(&fs, rootPath, 1);
    if (res)
    {
      printf("挂载磁盘失败，%u\n", res);
      // if (retryTimes)
      // {
      //   retryTimes--;
      //   printf("即将重新格式化!\n");
      //   res = f_mkfs(rootPath, &defopt, &file.buf[0], FF_MAX_SS); // 格式化,自动参数
      //   printf("格式化:%u\n", res);
      // }
      // else
      {
        printf("初始化失败.\n");
        return 0;
      }
    }
    else
    {
      printf("f_mount:%u\n", res);
      break;
    }
  }
  printf("已挂载磁盘\n");
  fsInitFlag = 1;
  return 1;
}

void fatFsTest(const char *rootPath)
{
  u16 br, bw;
  u8 text[33];


  text[32] = '\0';


  GetDiskInfo(rootPath); // 打印磁盘使用量;
  if (is_file(str_concat(rootPath, "/abc.txt")))
  {
    f_open(&file, str_concat(rootPath, "/abc.txt"), FA_READ);
    printf("重新打开文件并读取文件内容\n\n");
    f_read(&file, &text[0], 32, &br);
    printf("文件内容为: ");
    printf(text);
    printf("\n\n");
    f_close(&file);
  }

  if (f_open(&file, str_concat(rootPath, "/abc.txt"), FA_READ | FA_WRITE | FA_OPEN_ALWAYS))
  { // 打开一个文件,如果文件不存在则创建一个新的文件
    printf("文件操作失败!\n");
    while (1)
      ;
  }
  printf("创建文件abc.txt\n");

  f_lseek(&file, 0);
  f_truncate(&file);
  f_write(&file, "FATFS@AI8051U DEMO", sizeof("FATFS@AI8051U DEMO"), &bw); // 把字符串写入文件
  printf("write: \"FATFS@AI8051U DEMO\"\n");
  f_close(&file);

  f_open(&file, str_concat(rootPath, "/abc.txt"), FA_READ);
  printf("重新打开文件并读取文件内容\n\n");
  f_read(&file, &text[0], 32, &br);
  printf("文件内容为: ");
  printf(text);
  printf("\n\n");
  f_close(&file);

  f_mount(0, "", 0);
  printf("DEMO END");
}

u8 list_files(const char *rootPath)
{
  FRESULT res;
  DIR xdata dir;
  FILINFO xdata fno;
  u16 file_count = 0;
  
  // 清空文件列表
  memset(file_list, 0, sizeof(file_list));
  file_list_count = 0;
  
  // 打开目录
  res = f_opendir(&dir, rootPath);
  if (res != FR_OK) {
    printf("打开目录失败: %u\n", res);
    return 0;
  }
  
  printf("文件列表 (%s):\n", rootPath);
  // 读取目录项
  while (file_list_count < FILE_LIST_MAX_COUNT) {
    res = f_readdir(&dir, &fno);
    if (res != FR_OK || fno.fname[0] == 0) {
      break; // 读取失败或已读完所有项
    }
    
    // 跳过.和..目录
    if (strcmp(fno.fname, ".") == 0 || strcmp(fno.fname, "..") == 0) {
      continue;
    }
    
    // 只处理文件，忽略目录
    if (!(fno.fattrib & AM_DIR)) {
      // 存储文件信息到列表
      if (file_list_count < FILE_LIST_MAX_COUNT) {
        strcpy(file_list[file_list_count].name, fno.fname);
        file_list[file_list_count].size = fno.fsize;
        file_list[file_list_count].attrib = fno.fattrib;
        file_list_count++;
      }
      
      file_count++;
      
      // 打印文件信息
      printf("%2u: %s\n", file_count, fno.fname);
    }
  }
  
  // 关闭目录
  f_closedir(&dir);
  printf("共 %u 个文件\n\n", file_count);
  
  return 1;
}

u8 get_file_by_index(u16 index, char *file_path)
{
  if (index >= file_list_count || index < 0) {
    printf("文件索引超出范围\n");
    return 0;
  }
  
  // 拼接完整文件路径
  strcpy(file_path, FATFS_SD_PATH);
  strcat(file_path, "/");
  strcat(file_path, file_list[index].name);
  
  return 1;
}
