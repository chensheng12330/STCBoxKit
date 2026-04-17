#include "flash_spi.h"

BOOL flash_is_busy()
{
    BYTE dat;

    S1SS = 0;

    flash_spi_shift(0x05);    // 发送读取状态寄存器命令
    dat = flash_spi_rcv(); // 读取状态寄存器

    S1SS = 1;

    return (dat & 0x01); // 检测FLASH的忙标志
}

/**
 * @brief 读取Flash状态寄存器1
 * @param none
 * @return BYTE 状态寄存器1的值
 * @note 状态寄存器1包含BUSY、WEL、BP等位
 */
BYTE flash_read_status1()
{
    BYTE status;

    S1SS = 0;
    flash_spi_shift(0x05);    // 发送读取状态寄存器1命令
    status = flash_spi_rcv(); // 读取状态寄存器1
    S1SS = 1;

    return status;
}

/**
 * @brief 读取Flash状态寄存器2
 * @param none
 * @return BYTE 状态寄存器2的值
 * @note 状态寄存器2包含SUS、CMP、LB等位
 */
BYTE flash_read_status2()
{
    BYTE status;

    S1SS = 0;
    flash_spi_shift(0x35);    // 发送读取状态寄存器2命令
    status = flash_spi_rcv(); // 读取状态寄存器2
    S1SS = 1;

    return status;
}

/**
 * @brief 读取Flash状态寄存器3
 * @param none
 * @return BYTE 状态寄存器3的值
 * @note 状态寄存器3包含HOLD/RST、DRV、WPS等位
 */
BYTE flash_read_status3()
{
    BYTE status;

    S1SS = 0;
    flash_spi_shift(0x15);    // 发送读取状态寄存器3命令
    status = flash_spi_rcv(); // 读取状态寄存器3
    S1SS = 1;

    return status;
}

/**
 * @brief 读取并打印所有Flash状态寄存器
 * @param none
 * @return none
 * @note 同时读取三个状态寄存器并打印其值
 */
void flash_read_all_status()
{
    BYTE status1, status2, status3;
    
    status1 = flash_read_status1();
    delay_ms(1);
    status2 = flash_read_status2();
    delay_ms(1);
    status3 = flash_read_status3();
    delay_ms(1);
    
    printf("Flash Status Registers:\r\n");
    printf("Status1: 0x%02X (BUSY:%d, WEL:%d, BP:%d)\r\n", 
           status1, 
           (status1 & 0x01) ? 1 : 0,    // BUSY位
           (status1 & 0x02) ? 1 : 0,    // WEL位
           (status1 & 0x1C) >> 2);      // BP位
    printf("Status2: 0x%02X (SUS:%d, CMP:%d, LB:%d)\r\n", 
           status2,
           (status2 & 0x80) ? 1 : 0,    // SUS位
           (status2 & 0x40) ? 1 : 0,    // CMP位
           (status2 & 0x07));           // LB位
    printf("Status3: 0x%02X (HOLD/RST:%d, DRV:%d, WPS:%d)\r\n", 
           status3,
           (status3 & 0x80) ? 1 : 0,    // HOLD/RST位
           (status3 & 0x60) >> 5,       // DRV位
           (status3 & 0x80) ? 1 : 0);   // WPS位

    S1SS = 0;
    flash_spi_shift(0x7A);
    S1SS = 1;
}

/**
 * @brief 重置Flash状态寄存器
 * @param none
 * @return none
 * @note 通过写状态寄存器命令将状态寄存器重置为默认值
 */
void flash_reset_status()
{
    printf("Resetting Flash Status Registers...\r\n");
    
    // 等待Flash不忙
    // while (flash_is_busy()) {
    //     printf("Flash is busy, waiting...\r\n");
    //     delay_ms(100);
    // }
    //RST Pin P53
    S1SS = 0;
    P53 = 0;
    delay_ms(1);
    P53 = 1;
    delay_ms(1);
    S1SS = 1;
    P52 = 1;
    P41 = 1;
    P42 = 1;
    P43 = 1;
    P53 = 1;
    // 发送写使能命令
    flash_write_enable();
    delay_ms(1);
    S1SS = 0;
    flash_spi_shift(0x50);
    S1SS = 1;
    delay_ms(1);
    // WP Timing
    // WP/IO2引脚
    P52 = 0;
    S1SS = 1;
    delay_ms(1);
    P52 = 1;
    delay_ms(2);
    S1SS = 0;
    delay_ms(1);
    flash_spi_shift(0x01);    // 发送写状态寄存器命令
    flash_spi_shift(0x00); // 写入状态寄存器1

    delay_ms(1);
    flash_spi_shift(0x31);    // 发送写状态寄存器命令
    flash_spi_shift(0x00); // 写入状态寄存器2
    
    delay_ms(1);
    flash_spi_shift(0x11);    // 发送写状态寄存器命令
    flash_spi_shift(0x60);   // 写入状态寄存器2
    
    S1SS = 1;
    delay_ms(3);
    P52 = 0;
    
    
    // 等待操作完成
    while (flash_is_busy()) {
        printf("Status write in progress...\r\n");
        delay_ms(100);
    }
    printf("Flash Status Registers reset completed!\r\n");
    
    // 读取并显示重置后的状态
    flash_read_all_status();
}

/**
 * @brief Flash软复位函数
 * @param none
 * @return none
 * @note 发送软复位命令(0x66)和使能软复位命令(0x99)来复位Flash芯片
 */
void flash_reset()
{
    S1SS = 0;
    
    flash_spi_shift(0x66);    // 发送软复位命令
    S1SS = 1;
    
    delay_ms(1);               // 短暂延时
    
    S1SS = 0;
    flash_spi_shift(0x99);    // 发送使能软复位命令
    S1SS = 1;
    
    delay_ms(10);              // 等待复位完成
}

BOOL flash_read_id()
{
    BYTE id[3];

    flash_reset();             // 执行软复位

    S1SS = 0;

    flash_spi_shift(0x9f);      // 发送读取FLASH ID命令
    id[0] = flash_spi_rcv(); // 读取ID1
    id[1] = flash_spi_rcv(); // 读取ID2
    id[2] = flash_spi_rcv(); // 读取ID3

    S1SS = 1;

    printf("ReadID : ");
    printf("%02bx", id[0]);
    printf("%02bx", id[1]);
    printf("%02bx\r\n", id[2]);
    return id[0] == 0xEF && id[1] == 0x40; //W25Qxx
}


void flash_read_data(DWORD addr, WORD size, BYTE xdata *pdat)
{
    WORD sz;
    BYTE *ptr;

    while (flash_is_busy())
        ;

    S1SS = 0;

    flash_spi_shift(0x03); // 发送读取FLASH数据命令
    flash_spi_shift((BYTE)(addr >> 16));
    flash_spi_shift((BYTE)(addr >> 8));
    flash_spi_shift((BYTE)(addr)); // 设置目标地址

     sz = size;
     ptr = pdat;
     while (sz--)
         *ptr++ = flash_spi_rcv();   //寄存器方式读数据

    //usart1_rx_dma(size, pdat); // DMA方式读数据

    S1SS = 1;

    //    printf("ReadData : ");
    //    sz = size;
    //    ptr = pdat;
    //    for (sz=0; sz<size; sz++)
    //    {
    //        printf("%02bx ", *ptr++);        //将读到的数据发送到串口,调试使用
    //        if ((sz % 16) == 15)
    //        {
    //            printf("\r\n           ");
    //        }
    //    }
    //    printf("\r\n");
}


void flash_read_data_dma(DWORD addr, WORD size, BYTE xdata *pdat)
{
    while (flash_is_busy())
        ;

    S1SS = 0;

    flash_spi_shift(0x03); // 发送读取FLASH数据命令
    flash_spi_shift((BYTE)(addr >> 16));
    flash_spi_shift((BYTE)(addr >> 8));
    flash_spi_shift((BYTE)(addr)); // 设置目标地址

    // sz = size;
    // ptr = pdat;
    //  while (sz--)
    //      *ptr++ = flash_spi_rcv();   //寄存器方式读数据

    usart1_rx_dma(size, pdat); // DMA方式读数据

    S1SS = 1;

}

void flash_write_enable()
{
    while (flash_is_busy())
        ;

    S1SS = 0;

    flash_spi_shift(0x06); // 发送写使能命令

    S1SS = 1;
}

void flash_write_data(DWORD addr, WORD size, BYTE xdata *pdat)
{
    WORD sz;

    sz = size;
    while (sz)
    {
        flash_write_enable();

        S1SS = 0;

        flash_spi_shift(0x02); // 发送写数据命令
        flash_spi_shift((BYTE)(addr >> 16));
        flash_spi_shift((BYTE)(addr >> 8));
        flash_spi_shift((BYTE)(addr));

        //      do
        //      {
        //          flash_spi_shift(*pdat++);  //寄存器方式写数据
        //          addr++;
        //
        //          if ((BYTE)(addr) == 0x00)
        //              break;
        //      } while (--sz);

        usart1_tx_dma(sz, pdat); // DMA方式写数据(注意:数据必须在一个page之内)
        sz = 0;

        S1SS = 1;
    }

    printf("Program !\r\n");
}

void flash_erase_sector(DWORD addr)
{
    flash_write_enable();

    S1SS = 0;
    flash_spi_shift(0x20); // 发送擦除命令
    flash_spi_shift((BYTE)(addr >> 16));
    flash_spi_shift((BYTE)(addr >> 8));
    flash_spi_shift((BYTE)(addr));
    S1SS = 1;

    printf("Erase Sector !\r\n");
}


void usart1_tx_dma(WORD size, BYTE xdata *pdat)
{
    size--; // DMA传输字节数比实际少1

    DMA_UR1T_CFG = 0x00; // 关闭DMA中断
    DMA_UR1T_STA = 0x00; // 清除DMA状态
    DMA_UR1T_AMT = size; // 设置DMA传输字节数
    DMA_UR1T_AMTH = size >> 8;
    DMA_UR1T_TXAL = (BYTE)pdat; // 设置缓冲区地址(注意:缓冲区必须是xdata类型)
    DMA_UR1T_TXAH = (WORD)pdat >> 8;
    DMA_UR1T_CR = 0xc0; // 使能DMA,触发串口1发送数据

    while (!(DMA_UR1T_STA & 0x01))
        ;                // 等待DMA数据传输完成
    DMA_UR1T_STA = 0x00; // 清除DMA状态
    DMA_UR1T_CR = 0x00;  // 关闭DMA
}

void usart1_rx_dma(WORD size, BYTE xdata *pdat)
{
    size--; // DMA传输字节数比实际少1

    DMA_UR1R_CFG = 0x00; // 关闭DMA中断
    DMA_UR1R_STA = 0x00; // 清除DMA状态
    DMA_UR1R_AMT = size; // 设置DMA传输字节数
    DMA_UR1R_AMTH = size >> 8;
    DMA_UR1R_RXAL = (BYTE)pdat; // 设置缓冲区地址(注意:缓冲区必须是xdata类型)
    DMA_UR1R_RXAH = (WORD)pdat >> 8;
    DMA_UR1R_CR = 0xa1; // 使能DMA,清空接收FIFO,触发串口1接收数据

    //!!!!!!!!!!!!!
    usart1_tx_dma(size + 1, pdat); // 注意:接收数据时必须同时启动发送DMA
                                   //!!!!!!!!!!!!!

    while (!(DMA_UR1R_STA & 0x01))
        ;                // 等待DMA数据传输完成
    DMA_UR1R_STA = 0x00; // 清除DMA状态
    DMA_UR1R_CR = 0x00;  // 关闭DMA
}
