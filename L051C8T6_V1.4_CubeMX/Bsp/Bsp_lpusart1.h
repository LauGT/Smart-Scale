#ifndef _BSP_LPUSART1_H
#define _BSP_LPUSART1_H
#include "main.h"
#define LPUSART1_RX_BUFFER_SIZE (64u)	// 低功耗串口1格式化接收缓冲区大小
#define LPUSART1_RING_BUFFER_LEN     (LPUSART1_RX_BUFFER_SIZE) // LPUSART1接收数据暂存区的大小,供接收数据处理时使用

typedef struct 
{
    volatile uint8_t DMA_USE_BUFFER;            // 当前使用的缓冲区索引(0或1),volatile防止编译器优化
    uint8_t Rx_Buffer[2][LPUSART1_RX_BUFFER_SIZE]; // 双缓冲数组,[0]和[1]两个缓冲区
} LPUSART1_DMA_CTRL_t;                             // USART DMA控制结构体类型定义,用于管理USART的DMA双缓冲机制

typedef struct 
{
    uint8_t buffer[LPUSART1_RING_BUFFER_LEN];      // 缓冲区数组
    volatile uint16_t RecvPos;                  // 接收位置指针(写指针),volatile保证多线程/中断安全
    volatile uint16_t SendPos;                  // 发送位置指针(读指针),volatile保证多线程/中断安全
    volatile uint16_t RemainCount;              // 缓冲区中未处理数据量,volatile保证实时性
} LPUSART1_ring_buffer_t;                                // 环形缓冲区结构体类型定义,实现高效的数据FIFO存储机制

extern  LPUSART1_DMA_CTRL_t    LPUSART1_DMA_CTRL;
extern  LPUSART1_ring_buffer_t       LPUSART1_ring_buffer; 


void Bsp_LPUSART1_Init(void);
void LPUSART1_ring_buffer_push_huge(LPUSART1_ring_buffer_t *ring_buff, const uint8_t *buffer, uint16_t len);
uint8_t LPUSART1_ring_buffer_pop(LPUSART1_ring_buffer_t *ring_buff);
void LPUSART1_Log_Printf(void);
char* LPUSART1_Log_Get(void);
#endif
