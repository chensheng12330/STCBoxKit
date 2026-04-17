#ifndef __VIDEO_H__
#define __VIDEO_H__

#include "config.h"
#include "file_system.h"

struct Audio_Play_Info
{
    u16 audio_buffer[2][8064];
    u16 audio_buffer_len[2];
    DWORD audio_addr;
    DWORD audio_size;
    DWORD audio_index;
    DWORD audio_rate;
    u8 isPlay;
    u8 audio_buffer_index;
    u8 audio_cache_flag;
    char file_name[256];  // 当前播放的文件名
};
extern FIL xdata audio_file;
void audio_play_init();
void audio_play_run();
void Timer0_Init(void);
extern struct Audio_Play_Info xdata aInfo;
extern volatile u8 isMp3Play;
#endif
