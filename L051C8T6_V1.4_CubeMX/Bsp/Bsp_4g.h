#ifndef _BSP_4G_H
#define _BSP_4G_H
#include "main.h"
#include "Bsp_usart2.h"
#define _4G_USARTx USART2					// 对应串口
#define _4G_USARTx_ring_buffer 	    USART2_ring_buffer			// 对应串口环形队列
#define _4G_USARTx_RING_BUFFER_LEN	USART2_RING_BUFFER_LEN	
#define _4G_Printf USART2_Printf	// 对应串口格式化输出
#define _4G_UART_RX_BUF_SIZE    USART_RX_BUFFER_LEN
#define _4G_OFF() HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,GPIO_PIN_RESET)
#define _4G_ON()  HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,GPIO_PIN_SET)
typedef struct 
{
	char SIM_Switch[14];//切换SIM卡
	char Net_ON[12];//重新注册网络
	char Net_OFF[12];//注销网络
	char RESET[15];//软件复位   
	char ATE[7];//关闭回显	
	char SIM_Test[12];//测试SIM卡
	char CREG[13];//注册网络
	char URC[12];//查询网络注册状态
	char MQTT_OPEN[170];//订阅云
	char MQTT_CONN[200];//连接客户端到 MQTT 服务器
	char MQTT_SUB[70];//MQTT订阅主题
	char MQTT_PUB[70];//MQTT发布主题
	char MQTT_UNS[70];//MQTT退订
	char MQTT_TIME[50];//校时
}_4G_AT_CB;

extern  _4G_AT_CB _4G_AT;

void 	_4G_Log_Printf(void)	;
void	_4G_Config		(void)	;	// 4G模块配置
void split_device_id(const char *input, char *part1, char *part2, int len1);
void _4G_Send_Sting_To_BemFa(char *string);
void _4G_Send_Sting_To_TenCent(char *string);
void _4G_GetTimeString(char *time_buffer);

#endif
