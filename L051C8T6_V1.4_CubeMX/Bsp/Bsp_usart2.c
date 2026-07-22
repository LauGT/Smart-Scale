/******************************************************************************
  * @文件名称：	串口2-对应4G模块
  * @功能描述：	1.空闲中断初始化
								2.串口2格式化输出
								3.
  * @配置说明：	115200 A.2-TX A.3-RX-DMA1_CH5 空闲中断 
******************************************************************************/
#include "Bsp_usart2.h"
#include "Bsp_usart1.h"
#include "usart.h"

#include <stdio.h>
#include <string.h>
#include <stdarg.h>
/**
 * @brief USART DMA控制结构体
 * @note 使用双缓冲机制，通过DMA_USE_BUFFER切换当前缓冲区
 */
USART2_DMA_CTRL_t USART2_DMA_CTRL = 
{
    .DMA_USE_BUFFER = 0,      // 默认使用缓冲区0
    .Rx_Buffer = {{0},{0}}        // 双缓冲初始化清零
};
/**
 * @brief USART环形缓冲区
 * @note 用于存储从DMA缓冲区转移过来的数据，实现数据缓冲
 */
USART2_ring_buffer_t USART2_ring_buffer = 
{
    .buffer = {0},            // 缓冲区初始化清零
    .RecvPos = 0,             // 接收指针初始位置
    .SendPos = 0,             // 发送指针初始位置
    .RemainCount = 0          // 初始无数据
};

/**
  * @Brief	串口2空闲中断初始化
  * @Param1	None
  * @Retval	None
  * @Note		None
**/
void Bsp_USART2_Init(void)
{
	HAL_UARTEx_ReceiveToIdle_DMA(&huart2, USART2_DMA_CTRL.Rx_Buffer[USART2_DMA_CTRL.DMA_USE_BUFFER],
															USART2_RING_BUFFER_LEN+1);
	__HAL_DMA_DISABLE_IT(&hdma_usart2_rx, DMA_IT_HT);
}
 /**
  * @Brief	串口2的格式化输出
  * @Param1	None
  * @Retval	None
  * @Note		None
**/
void USART2_Printf(char *fmt, ...)
{
    va_list ap;
    uint16_t len;
    va_start(ap, fmt);
		uint8_t USART2_Tx_Buffer[USART2_TX_BUFFER_SIZE] = {0};
    vsprintf((char *)USART2_Tx_Buffer, fmt, ap);
    va_end(ap);
    len = strlen((const char *)USART2_Tx_Buffer);
		HAL_UART_Transmit(&huart2, USART2_Tx_Buffer, len, HAL_MAX_DELAY);
}

/**
*   @brief: 把buffer(DMA接收数据)转移到指定暂存区(ring_buff)
*   @Inval: 1.ring_buff:环形缓冲区
            2.buffer:要压入的数据首地址,串口对应为USARTx_DMA_CTRL_t.Rx_Buffer[index]
            3.len:数据长度,单位Bytes
*   @Reval: None
*   @Note : 在串口空闲中断和DMA中断中调用
*/
void USART2_ring_buffer_push_huge(USART2_ring_buffer_t *ring_buff, const uint8_t *buffer, uint16_t len){
    const uint16_t bufferRemainCount = USART2_RING_BUFFER_LEN - ring_buff->RemainCount;    //取得暂存区剩余空间大小
    if (bufferRemainCount < len)        //如果空间不够，则只能暂存空余空间大小的数据
        len = bufferRemainCount;
    const uint16_t bufferSize = USART2_RING_BUFFER_LEN - ring_buff->RecvPos;   //暂存区剩余空间中处于暂存区尾部的空间大小
    if (bufferSize >= len){//如果尾部的空闲区大小>当前接收数据长度，则直接拷贝即可
        memcpy(&(ring_buff->buffer[ring_buff->RecvPos]), buffer, len);
        ring_buff->RecvPos += len;
    }else{    //如果尾部的空闲区大小<当前接收数据长度，则部分先拷贝到尾部，剩余部分拷贝到头部
    
        uint16_t otherSize = len - bufferSize;
        memcpy(&(ring_buff->buffer[ring_buff->RecvPos]), buffer, bufferSize);
        memcpy(ring_buff->buffer, &(buffer[bufferSize]), otherSize);
        ring_buff->RecvPos = otherSize;
    }
    ring_buff->RemainCount += len;
}
/**
*   @brief: 从环形暂存区读一个字节数据，同时修改对应参数，环形操作
*   @Inval: 1.ring_buff:环形缓冲区
*   @Reval: 1.data:弹出的数据
*/
uint8_t USART2_ring_buffer_pop(USART2_ring_buffer_t *ring_buff){
    uint8_t data = ring_buff->buffer[ring_buff->SendPos];
    ring_buff->SendPos++;
    if (ring_buff->SendPos >= USART2_RING_BUFFER_LEN)
        ring_buff->SendPos = 0;
    ring_buff->RemainCount--;
    return data;
}
/**
*   @brief: 日志输出串口2接收到的数据（阻塞式打印）
*/
void USART2_Log_Printf(void)
{
	while(USART2_ring_buffer.RemainCount > 0)
	{
		printf("------<<<usart2 log : reveived %dBytes>>>------\r\n", USART2_ring_buffer.RemainCount);
		char string[USART2_RX_BUFFER_SIZE]; 
		uint16_t index = 0;
		memset(string, 0, sizeof(string));
		uint32_t len = USART2_ring_buffer.RemainCount;
		while(USART2_ring_buffer.RemainCount > 0)
		{
			string[index] = USART2_ring_buffer_pop(&USART2_ring_buffer);
			index++;
		}
		string[index] = '\0';
		printf("%s\r\n", string);
		printf("------<<<usart2 log end>>>------\r\n");
	}
}
char* USART2_Log_Get(void)
{
	while(USART2_ring_buffer.RemainCount > 0)
	{
		static char string[USART2_RX_BUFFER_SIZE]; 
		uint16_t index = 0;
		memset(string, 0, sizeof(string));
		uint32_t len = USART2_ring_buffer.RemainCount;
		while(USART2_ring_buffer.RemainCount > 0)
		{
			string[index] = USART2_ring_buffer_pop(&USART2_ring_buffer);
			index++;
		}
		string[index] = '\0';
		return string;
	}
	return NULL;
}



