/*---------------------------------------------------------
w25qxx.c 
----------------------------------------------------------*/

#include "w25qxx.h"
#include "string.h"
#include "config.h"
#include "spi.h"


   

static u32         Cache_addr;      //缓冲区数据对应的扇区地址
u8 xdata    CacheBufS[4096] __attribute__((aligned (4))); //缓存区
u8 xdata    CacheBufP[4096] __attribute__((aligned (4)));  //缓存区
static u8          Cache_Flag;      //1表示缓存内有未写入的数据


u8 CheckFlashBusy();
void SPI_DMA_Read2Buffer(u32 addr, u8 *buf, u16 size);
void SPI_DMA_Write_Sector(u32 addr,u8 *buf);

//========================================================================
//                               本地变量声明
//========================================================================

u8  B_FlashOK;              //Flash状态
u8  FLASH_ID, FLASH_ID1, FLASH_ID2;

extern bit SpiTxFlag;

void Delay100us(void)	//@40.000MHz
{
	unsigned char data i, j;

	i = 6;
	j = 47;
	do
	{
		while (--j);
	} while (--i);
}
void ReadReg01(){
    u8 r1,r2,r3;	
	SPI_CE  = 0;
    SPI_WriteByte(SFC_RDSR);
    SPI_WriteByte(0x00);
    r1 = SPI_ReadByte();     
	SPI_CE  = 1;
	Delay100us();
	SPI_CE  = 0;
    SPI_WriteByte(0x35);
    SPI_WriteByte(0x00);
    r2 = SPI_ReadByte();    
	SPI_CE  = 1;
	Delay100us();
	SPI_CE  = 0;
		SPI_WriteByte(0x15);
    SPI_WriteByte(0x00);
    r3 = SPI_ReadByte();    	
  SPI_CE  = 1;  

    printf("r=0x%02x,0x%02x,0x%02x\r\n",r1,r2,r3);
}

void FlashCheckID(void)
{
    ReadReg01();
	
    SPI_CE  = 0;
    SPI_WriteByte(SFC_RDID);        //发送读取ID命令
    SPI_WriteByte(0x00);            //空读3个字节
    SPI_WriteByte(0x00);
    SPI_WriteByte(0x00);
    FLASH_ID1 = SPI_ReadByte();     //读取制造商ID1
    FLASH_ID  = SPI_ReadByte();     //读取设备ID
    FLASH_ID2 = SPI_ReadByte();     //读取制造商ID2
    SPI_CE  = 1;

    printf("ID1=0x%02x,ID=0x%02x,ID2=0x%02x\r\n",FLASH_ID1,FLASH_ID,FLASH_ID2);

    if((FLASH_ID1 == 0x9d) && (FLASH_ID2 == 0x7f))  B_FlashOK = 1;  //检测是否为PM25LVxx系列的Flash
    else if(FLASH_ID == 0x12)  B_FlashOK = 2;                       //检测是否为W25X4x系列的Flash
    else if(FLASH_ID == 0x13)  B_FlashOK = 3;                       //检测是否为W25X8x系列的Flash
    else if(FLASH_ID == 0x17)  B_FlashOK = 4;                       //检测是否为W25X128系列的Flash
    else                                            B_FlashOK = 0;
}

// void SPI_DMA_Read_Nbytes(u32 addr, u16 size)
// {
//     if(size == 0)   return;
//     if(!B_FlashOK)  return;
//     while(SpiTxFlag);                     //DMA忙检测
//     while(CheckFlashBusy() > 0);        //Flash忙检测

//     SPI_CE  = 0;                        //enable device
//     SPI_WriteByte(SFC_READ);            //read command

//     SPI_WriteByte(((u8 *)&addr)[1]);    //设置起始地址
//     SPI_WriteByte(((u8 *)&addr)[2]);
//     SPI_WriteByte(((u8 *)&addr)[3]);
    
//     DMA_SPI1_SetRxAddress(DmaRxBuffer);
//     SpiTxFlag = 1;
//     DMA_SPI1_SetAmount(size-1);    //设置传输总字节数：n+1
//     DMA_SPI_MasterTrigger();           //开始SPI_DMA主模式操作
// }
void SPI_DMA_Read2Buffer(u32 addr, u8 *buf, u16 size){
    //printf("SPI_DMA_Read2Buffer:%lu,%lu,%u\n",addr,(u32)buf,size);	
    if(size == 0)   return;
    if(!B_FlashOK)  return;
    while(SpiTxFlag);                     //DMA忙检测
    while(CheckFlashBusy() > 0);        //Flash忙检测
	
    SPI_CE  = 0;                        //enable device
    SPI_WriteByte(SFC_READ);            //read command

    SPI_WriteByte(((u8 *)&addr)[1]);    //设置起始地址
    SPI_WriteByte(((u8 *)&addr)[2]);
    SPI_WriteByte(((u8 *)&addr)[3]);
	
    // DMA_SPI_RXAH = (u16)buf >> 8;   //SPI接收数据存储地址
    // DMA_SPI_RXAL = (u16)buf;
    DMA_SPI1_SetRxAddress(buf);
    SpiTxFlag = 1;
    DMA_SPI1_SetAmount((size-1));    //设置传输总字节数：n+1
    DMA_SPI1_MasterTrigger();           //开始SPI_DMA主模式操作
    while(SpiTxFlag);
    SPI_CE  = 1;
    //printBuffer(buf);
}


/************************************************
使能Flash写命令
入口参数: 无
出口参数: 无
//连发两次阻塞！！！
************************************************/
void FlashWriteEnable(void)
{
    while(CheckFlashBusy() > 0);    //Flash忙检测
    SPI_CE  = 0;
    SPI_WriteByte(SFC_WREN);        //发送写使能命令
    SPI_CE  = 1;
}


/************************************************
擦除扇区, 一个扇区4KB
入口参数: 无
出口参数: 无
************************************************/
void FlashSectorErase(u32 addr)
{
    if(B_FlashOK)
    {
        FlashWriteEnable();     //使能Flash写命令
      SPI_CE  = 0;
        if(B_FlashOK == 1)
        {
            SPI_WriteByte(SFC_SECTORER1);   //发送扇区擦除命令
        }
        else
        {
            SPI_WriteByte(SFC_SECTORER2);   //发送扇区擦除命令
        }
        SPI_WriteByte(((u8 *)&addr)[1]);    //设置起始地址
        SPI_WriteByte(((u8 *)&addr)[2]);
        SPI_WriteByte(((u8 *)&addr)[3]);
        SPI_CE  = 1;
    }
}

// void SPI_DMA_Write_Nbytes(u32 addr, u16 size)
// {
//     if(size == 0)   return;
//     if(!B_FlashOK)  return;
//     while(SpiTxFlag);                     //DMA忙检测
//     while(CheckFlashBusy() > 0);        //Flash忙检测

//     FlashWriteEnable();                 //使能Flash写命令

//     SPI_CE  = 0;                        //enable device
//     SPI_WriteByte(SFC_PAGEPROG);        // 发送页编程命令
//     SPI_WriteByte(((u8 *)&addr)[1]);    //设置起始地址
//     SPI_WriteByte(((u8 *)&addr)[2]);
//     SPI_WriteByte(((u8 *)&addr)[3]);
    
//     DMA_SPI_SetTxAddress(DmaTxBuffer);
//     SpiTxFlag = 1;
//     DMA_SPI1_SetAmount(size-1);    //设置传输总字节数：n+1
//     DMA_SPI_MasterTrigger();           //开始SPI_DMA主模式操作
// }
void SPI_DMA_Write_Sector(u32 addr,u8 *buf){
		u8 i;
		
    if(buf == NULL)   return;
    if(!B_FlashOK)  return;
    while(SpiTxFlag);                     //DMA忙检测
    while(CheckFlashBusy() > 0);        //Flash忙检测
	
		FlashSectorErase(addr);
		for(i=0;i<16;i++){
			FlashWriteEnable();
			SPI_CE  = 0;
			
			SPI_WriteByte(SFC_PAGEPROG);        // 发送页编程命令
			SPI_WriteByte(((u8 *)&addr)[1]);    //设置起始地址
			SPI_WriteByte(((u8 *)&addr)[2]);
			SPI_WriteByte(((u8 *)&addr)[3]);
			
			
			// DMA_SPI_TXAH = (u16)buf >> 8;   //SPI发送数据存储地址
			// DMA_SPI_TXAL = (u16)buf;
            DMA_SPI1_SetTxAddress(buf);
			SpiTxFlag = 1;
			DMA_SPI1_SetAmount(256-1);    //设置传输总字节数：n+1
			DMA_SPI1_MasterTrigger();           //开始SPI_DMA主模式操作
			while(SpiTxFlag);
			SPI_CE  = 1;
			buf+=256;
			addr+=256;
		}
}
/************************************************
检测Flash的忙状态
入口参数: 无
出口参数:
    0 : Flash处于空闲状态
    1 : Flash处于忙状态
************************************************/
u8 CheckFlashBusy(void)
{
    u8  dat;

    SPI_CE  = 0;
    SPI_WriteByte(SFC_RDSR);        //发送读取状态命令
    dat = SPI_ReadByte();           //读取状态
    SPI_CE  = 1;
    return (dat);                   //状态值的Bit0即为忙标志
}

u32 getFlashSize(u8 isPrint){
    u8 a,b,c;
    if(!B_FlashOK) {
        if(isPrint){
            printf("getFlashSize error.\n");
        }
        return 0;
    }	
    SPI_CE  = 0;
    SPI_WriteByte(SFC_RDJID);        //发送读取ID命令
    
    a = SPI_ReadByte();     //Manufacturer ID (EFh)
    b = SPI_ReadByte();     //Memory Type ID
    c = SPI_ReadByte();     //Capacity ID
    SPI_CE  = 1;
		if(isPrint){
			printf("getFlashSize=0x%02x,ID=0x%02x,ID2=0x%02x\r\n",a,b,c);
		}
		if(a == 0xef){
				return 1ul <<  c;
		}
    return 0;
}

/*---------------------------------------------------------
//忙检
----------------------------------------------------------*/
 void Busy_Wait(void)
{
	while(CheckFlashBusy() > 0);
}
/*---------------------------------------------------------
读Flash
----------------------------------------------------------*/
static void Read_Flash(u32 addr, u8 *buf, u16 Size)
{
	//printf("Read_Flash:%lu,%lu,%u\n",addr,(u32)buf,Size);	
   SPI_DMA_Read2Buffer(addr,buf,Size);
	 
}

static bit fFlashOK = 0;
u32 xdata MemorySize;


void w25qInit(){
    SPI_Init();

    CLR_REG_BIT(HSSPI_CFG2, HSSPICFG2_IOSW_MSK);
    SPI1_SwitchP4n();
    SPI_SCK = 0;    // set clock to low initial state
    SPI_SI = 1;

    FlashCheckID();
    FlashCheckID();
}

u32  W25QXX_INIT(void){
	
	if ( fFlashOK ) return MemorySize;
        
	w25qInit();
	MemorySize = getFlashSize(0);
	if( MemorySize ) {
		
		fFlashOK = 1;
		Cache_addr=0;                               //当前缓存对应的扇区
		Cache_Flag=0;                               //0表示缓存内没有未写入的数据
		//testReadNBytes(Cache_addr,12);
		Read_Flash(Cache_addr,CacheBufS,4096);      //填充缓存
	}
	return MemorySize;
};

u32     W25QXX_Get_MemorySize(void){
	return getFlashSize(0);
};
/*---------------------------------------------------------
写扇区
----------------------------------------------------------*/
void Write_Sector(u32 addr, u8 *buf)
{
    SPI_DMA_Write_Sector(addr,buf);
}
extern void printBuffer(BYTE*buff);
void    W25QXX_Read(u32 addr, u8 *buf, u32 Size){
    u32 sector,addr1;
    u16 number;
		u8 *srcBuf;
		srcBuf = buf;
		//printf("W25QXX_Read:%lu,%lu,%u\n",addr,(u32)buf,Size);	
    while(Size){
        sector = addr&~4095;    //扇区地址
        if(sector == Cache_addr){
            addr1 = addr&4095;          //扇区内偏移
            number = 4096-addr1;        //当前扇区剩余空间
            if(number>Size)number=Size; //实际操作数量
            memcpy(buf,&CacheBufS[addr1],number);
					//printf("W25QXX_Read:%d\n",__LINE__);
        }else{
            addr1 = addr&255;           //页内偏移
            number = 256-addr1;         //当前页剩余空间
            if(number>Size)number=Size; //实际操作数量
            Read_Flash(addr,CacheBufP,number);  //
            memcpy(buf,CacheBufP,number);
					//printf("W25QXX_Read:%d\n",__LINE__);
        }
        addr+=number;
        buf+=number;
        Size-=number;
    }
		//printBuffer(srcBuf);
};

void    W25QXX_Write(u32 addr, u8 *buf, u32 Size){
    u32 sector,addr1;
    u16 number;
    
    while(Size){
        sector = addr&~4095;        //扇区地址   
        if(sector != Cache_addr){
						//printf("W25QXX_Write:%lu,%lu,%u\n",addr,(u32)buf,Size);	
            if(Cache_Flag){
                Write_Sector(Cache_addr,CacheBufS); //缓存写入FLASH
                Cache_Flag=0;       //0表示缓存内没有未写入的数据
            }
            Read_Flash(sector,CacheBufS,4096);  //重载缓存
            Cache_addr = sector;
        }
        addr1 = addr&4095;          //扇区内偏移
        number = 4096-addr1;        //当前扇区剩余空间
        if(number>Size)number=Size; //实际操作数量
        memcpy(&CacheBufS[addr1],buf,number);
        addr+=number;
        buf+=number;
        Size-=number;
        Cache_Flag=1;               //1表示缓存内有未写入的数据
    }
};

void    W25QXX_WriteCache(void){
    if(Cache_Flag){
        Write_Sector(Cache_addr,CacheBufS); //缓存写入FLASH
        Cache_Flag=0;           //0表示缓存内没有未写入的数据
    }
};

