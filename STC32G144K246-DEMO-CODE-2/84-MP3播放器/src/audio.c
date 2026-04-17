#include "audio.h"
#include "minimp3.h"
#include "I2S.h"
#include "file_system.h"
#include "string.h"
// 全局PCM文件
FIL xdata audio_file;
extern volatile u8 pcm_run_flag;

volatile u8 isMp3Play;
mp3dec_t far mp3d;
mp3dec_frame_info_t info;
#define MP3_DATA_LIMIT (300) //自定义解码所需数据最小长度
#define MP3_DATA_BUFFER_LEN (8*1024U)
#define MP3_DATA_BUFFER_SPLIT_LEN (1024)
u8 far mp3_data_buffer[MP3_DATA_BUFFER_LEN*2];

u16 mp3_data_offset;
u16 mp3_data_sum;

void printPcm(BYTE *buff,u16 len){
    u16 i;
    for(i=0;i<len;i++){
        printf("%02X ",buff[i]);
    }
    printf("\n");
}
struct Audio_Play_Info xdata aInfo __attribute__((aligned (4)));
u16 prepare_mp3_data(u16 len){
    FRESULT res;
    UINT bytes_read;
    bytes_read = 0;
    f_lseek(&audio_file, aInfo.audio_index);
    //printf("mp3_data_offset:%u\n",mp3_data_offset);
    memmove(mp3_data_buffer, mp3_data_buffer+mp3_data_offset, mp3_data_sum);
    mp3_data_offset = 0;
    res = f_read(&audio_file, mp3_data_buffer+mp3_data_sum, len, &bytes_read);
                
    if(res == FR_OK){
        mp3_data_sum += bytes_read;
        aInfo.audio_index += bytes_read;
        //printf("aInfo.audio_index:%lu\n",aInfo.audio_index);
    }else{
				printf("prepare_mp3_data fail!stop.");
				aInfo.isPlay = 0;
		}
    return bytes_read;
}
void prepare_pcm_data(){
    FRESULT res;
    UINT bytes_read;
    
   
    if(aInfo.audio_cache_flag){
        return;
    }
    //printf("prepare_pcm_data,%u\r\n",sectorSize);
    aInfo.audio_buffer_index = 1-aInfo.audio_buffer_index;
    
    
    if(isMp3Play){
				u8 i;
        u16 decodeSampleLen;
				u16 tempLen;
				decodeSampleLen = 0;
				//一次缓存16包，8064*2Bytes pcm
				for(i = 0;i<1;i++){
					if(mp3_data_sum < MP3_DATA_BUFFER_SPLIT_LEN){
							 if(prepare_mp3_data(MP3_DATA_BUFFER_SPLIT_LEN) == 0){
								return;
							 }
					}
					P22 = 1;
                     //EA=0;
					//576 sample   1152Bytes
					tempLen = mp3dec_decode_frame(&mp3d, mp3_data_buffer+mp3_data_offset, mp3_data_sum, 
							(int16_t*)&aInfo.audio_buffer[aInfo.audio_buffer_index][i*576], &info);
                            //EA=1;
                    printf("ret:%u,bytes:%d\n",tempLen,info.frame_bytes);
						P22 = 0;
					if(tempLen!=576){
								if(aInfo.audio_size - aInfo.audio_index < MP3_DATA_LIMIT){//结束
										return;
								}
                        printPcm(mp3_data_buffer+mp3_data_offset,16);
                        printf("mp3 : data not enough:%u.\n",tempLen);
                        printf("mp3_data_offset:%u,mp3_data_sum:%u\n",mp3_data_offset,mp3_data_sum);
                        printf("aInfo.audio_index:%lu,aInfo.size:%lu\n",aInfo.audio_index,aInfo.audio_size);
                        
				        aInfo.isPlay = 0;
						return;
					}
					mp3_data_sum -= info.frame_bytes;
					mp3_data_offset += info.frame_bytes;
					decodeSampleLen+=tempLen;
					//printf("i:%u,decodeSampleLen:%u\n",i,decodeSampleLen);
				}
				aInfo.audio_cache_flag = decodeSampleLen>0;
        aInfo.audio_buffer_len[aInfo.audio_buffer_index] = decodeSampleLen*2;
    }else{
        u16 sectorSize = (u16)sizeof(aInfo.audio_buffer[0]);
        // 从文件系统读取PCM数据
        // 设置文件指针位置
        f_lseek(&audio_file, aInfo.audio_index);
        // 读取PCM数据到缓冲区
        res = f_read(&audio_file, aInfo.audio_buffer[aInfo.audio_buffer_index], sectorSize, &bytes_read);
        aInfo.audio_buffer_len[aInfo.audio_buffer_index] = bytes_read;
        if(res == FR_OK){
            aInfo.audio_cache_flag = 1;
            aInfo.audio_index += bytes_read;
        }
    }
}


void audio_play(){
    
     if(aInfo.audio_index >= aInfo.audio_size || 
        (isMp3Play && aInfo.audio_index >= aInfo.audio_size - MP3_DATA_LIMIT)){
        aInfo.audio_index = 0;
        aInfo.isPlay = 0;
        f_close(&audio_file);
        printf("audio stop.\r\n");
        return;
    }
    prepare_pcm_data();
    if(pcm_run_flag){
        //printf("wait pcm_run_flag.\r\n");
        return;
    }
    
    if(aInfo.audio_cache_flag){
        //printf("send_pcm_data,%u\r\n",aInfo.audio_buffer_len[aInfo.audio_buffer_index]/2);
        send_pcm_data(aInfo.audio_buffer[aInfo.audio_buffer_index],
            aInfo.audio_buffer_len[aInfo.audio_buffer_index]/2);
        aInfo.audio_cache_flag = 0;
    }
}
void audio_play_run(){
    if(!aInfo.isPlay){
        return;
    }
    
    audio_play();
    
}
void Timer0_Isr(void) interrupt 1
{
}

void Timer0_Init(void)		//1毫秒@40.000MHz
{
	AUXR |= 0x80;			//定时器时钟1T模式
	TMOD &= 0xF0;			//设置定时器模式
	TL0 = 0xC0;				//设置定时初始值
	TH0 = 0x63;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
	ET0 = 1;				//使能定时器0中断
}


void audio_play_init(){
    printf("audio_play_init\r\n");
    isMp3Play = 0;
    // 初始化音频播放信息
    aInfo.audio_buffer_index = 0;
    aInfo.audio_cache_flag = 0;
    aInfo.audio_rate = 16000;
    //判断aInfo.file_name后缀是否为.mp3
    if(aInfo.file_name[strlen(aInfo.file_name)-1] == '3'){
        printf("mp3 file:%s\r\n",aInfo.file_name);
        isMp3Play = 1;
        mp3_data_offset = 0;
        mp3_data_sum = 0;
        mp3dec_init(&mp3d);
        if(prepare_mp3_data(MP3_DATA_BUFFER_LEN) == 0){
            printf("audio_play_init fail\r\n");
            aInfo.isPlay = 0;
            return;
        }
    }else{
        printf("pcm file:%s\r\n",aInfo.file_name);
        aInfo.audio_buffer_len[0] = (u16)sizeof(aInfo.audio_buffer[0]);
        aInfo.audio_buffer_len[1] = aInfo.audio_buffer_len[0];
    }
    // 准备第一帧数据
    prepare_pcm_data();
    
    printf("audio_play_init end\r\n");
}