/******************************************************************************
  * @�ļ����ƣ�	�͹��Ĵ���1-��Ӧ���ӳ�
  * @����������	1.�����жϳ�ʼ��
  * @����˵����	9600 B.10-TX B.11-RX-DMA1_CH3 �����ж� 
	���ӳ�ͨ�Ÿ�ʽ��
		֡ͷ(2�ֽ�)  S�ַ�������K�ַ�������C�ַ�������W�ַ�������P�ַ�������   ֡β(2�ֽ�)
		--֡ͷ��:"AT"   
		-�ܼ�S;��ֵK;����״̬C;����W;����P;
		--֡β��:0D 0A("\r\n")
		"ATS100.0K1C0W25.0P4.0\r\n"  :�ܼ�100Ԫ����ֵ1������״̬�رգ�����25.0KG������4.0Ԫ            
******************************************************************************/
#include "Bsp_lpusart1.h"
#include "usart.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>



/* ȫ�ֱ������� ------------------------------------------------------------*/
/**
 * @brief USART DMA���ƽṹ��
 * @note ʹ��˫������ƣ�ͨ��DMA_USE_BUFFER�л���ǰ������
 */
LPUSART1_DMA_CTRL_t LPUSART1_DMA_CTRL = 
{
    .DMA_USE_BUFFER = 0,      // Ĭ��ʹ�û�����0
    .Rx_Buffer = {{0},{0}}        // ˫�����ʼ������
};
/**
 * @brief USART���λ�����
 * @note ���ڴ洢��DMA������ת�ƹ��������ݣ�ʵ�����ݻ���
 */
LPUSART1_ring_buffer_t LPUSART1_ring_buffer = 
{
    .buffer = {0},            // ��������ʼ������
    .RecvPos = 0,             // ����ָ���ʼλ��
    .SendPos = 0,             // ����ָ���ʼλ��
    .RemainCount = 0          // ��ʼ������
};
/**
  * @Brief	�͹��Ĵ���1�����жϳ�ʼ��
  * @Param1	None
  * @Retval	None
  * @Note		None
**/
void Bsp_LPUSART1_Init(void)
{
	HAL_UARTEx_ReceiveToIdle_DMA(&hlpuart1, LPUSART1_DMA_CTRL.Rx_Buffer[LPUSART1_DMA_CTRL.DMA_USE_BUFFER],
															LPUSART1_RING_BUFFER_LEN+1);
	__HAL_DMA_DISABLE_IT(&hdma_lpuart1_rx, DMA_IT_HT);
}
/****************************************************
*   @brief: ��buffer(DMA��������)ת�Ƶ�ָ���ݴ���(ring_buff)
*   @Inval: 1.ring_buff:���λ�����
            2.buffer:Ҫѹ��������׵�ַ,���ڶ�ӦΪUSARTx_DMA_CTRL_t.Rx_Buffer[index]
            3.len:���ݳ���,��λBytes
*   @Author:
***************************/
void LPUSART1_ring_buffer_push_huge(LPUSART1_ring_buffer_t *ring_buff, const uint8_t *buffer, uint16_t len){
    const uint16_t bufferRemainCount = LPUSART1_RING_BUFFER_LEN - ring_buff->RemainCount;    //ȡ���ݴ���ʣ��ռ��С
    if (bufferRemainCount < len)        //����ռ䲻������ֻ���ݴ����ռ��С������
        len = bufferRemainCount;
    const uint16_t bufferSize = LPUSART1_RING_BUFFER_LEN - ring_buff->RecvPos;   //�ݴ���ʣ��ռ��д����ݴ���β���Ŀռ��С
    if (bufferSize >= len){//���β���Ŀ�������С>��ǰ�������ݳ��ȣ���ֱ�ӿ�������
        memcpy(&(ring_buff->buffer[ring_buff->RecvPos]), buffer, len);
        ring_buff->RecvPos += len;
    }else{    //���β���Ŀ�������С<��ǰ�������ݳ��ȣ��򲿷��ȿ�����β����ʣ�ಿ�ֿ�����ͷ��
    
        uint16_t otherSize = len - bufferSize;
        memcpy(&(ring_buff->buffer[ring_buff->RecvPos]), buffer, bufferSize);
        memcpy(ring_buff->buffer, &(buffer[bufferSize]), otherSize);
        ring_buff->RecvPos = otherSize;
    }
    ring_buff->RemainCount += len;
}
/****************************************************
*   @brief: �ӻ����ݴ�����һ���ֽ����ݣ�ͬʱ�޸Ķ�Ӧ���������β���
*   @Inval: 1.ring_buff:���λ�����
*   @Reval: 1.data:����������
***************************/
uint8_t LPUSART1_ring_buffer_pop(LPUSART1_ring_buffer_t *ring_buff){
    uint8_t data = ring_buff->buffer[ring_buff->SendPos];
    ring_buff->SendPos++;
    if (ring_buff->SendPos >= LPUSART1_RING_BUFFER_LEN)
        ring_buff->SendPos = 0;
    ring_buff->RemainCount--;
    return data;
}
/**
*   @brief: ��־����͹��Ĵ���1���յ������ݣ�����ʽ��ӡ��
*/
void LPUSART1_Log_Printf(void)
{
	while(LPUSART1_ring_buffer.RemainCount > 0)
	{
		printf("------<<<lpusart1 log : reveived %dBytes>>>------\r\n", LPUSART1_ring_buffer.RemainCount);
		char string[LPUSART1_RX_BUFFER_SIZE]; 
		uint16_t index = 0;
		memset(string, 0, sizeof(string));
		uint32_t len = LPUSART1_ring_buffer.RemainCount;
		while(LPUSART1_ring_buffer.RemainCount > 0)
		{
			string[index] = LPUSART1_ring_buffer_pop(&LPUSART1_ring_buffer);
			index++;
		}
		string[index] = '\0';
		printf("%s\r\n", string);
		printf("------<<<lpusart1 log end>>>------\r\n");
	}
}
char* LPUSART1_Log_Get(void)
{
	while(LPUSART1_ring_buffer.RemainCount > 0)
	{
		char static string[LPUSART1_RX_BUFFER_SIZE]; 
		uint16_t index = 0;
		memset(string, 0, sizeof(string));
		uint32_t len = LPUSART1_ring_buffer.RemainCount;
		while(LPUSART1_ring_buffer.RemainCount > 0)
		{
			string[index] = LPUSART1_ring_buffer_pop(&LPUSART1_ring_buffer);
			index++;
		}
		string[index] = '\0';
		return string;
	}
	return NULL;
}
