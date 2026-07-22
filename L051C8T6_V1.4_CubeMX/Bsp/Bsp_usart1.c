/******************************************************************************
  * @文件名称：		串口1 Bsp
  * @功能描述：	  重定向串口1的发送（勾选微库）
  * @配置说明：		TX-A.9 RX-A.10 BaudRate=115200
******************************************************************************/
#include "Bsp_usart1.h"
#include "usart.h"
#include "main.h"
#include <stdio.h>

int fputc(int ch, FILE *f) 
{
	HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 1000);
  return(ch);
}

