#ifndef _BSP_MQTT_H
#define _BSP_MQTT_H
#include "main.h"
#include "Bsp_usart2.h"

typedef struct {
    char broker_address[64];    // 服务器地址
    uint16_t broker_port;      // 端口号
    char client_id[32]; // 客户端ID
    char username[64];  // 用户名
    char password[96];  // 密码
} MQTT_Config;					/* 4G联网JSON */
typedef struct 
{
	uint32_t MQTT_Info_Available; //=1表示腾讯云连接信息可用
	MQTT_Config MQTT_Info; 				//存储云连接信息
	
}InfoCB;												/* 4G联网信息，存储在片内FLASH */
typedef struct 
{
	// time: 时间戳,字符串
	char time[20];
	//	queuenumber
	uint8_t queuenumber;
	// WeightValue: JSON 中是字符串，需要使用字符数组存储
	char WeightValue[16]; 
	// PriceValue: JSON 中是字符串
	char PriceValue[16];
	// SumValue: JSON 中是字符串
	char SumValue[16];
	// KeyValue: 整数
	uint8_t KeyValue;
	// openstatus: 整数
	uint8_t openstatus;
} Control_Params;// 定义匹配 JSON "params" 部分的结构体



#define INFOCB_SIZE	sizeof(InfoCB)
#define JSON_BUFFER_SIZE USART2_RX_BUFFER_SIZE
extern InfoCB Info;	//联网信息全局变量
extern char JSON_global_buffer[JSON_BUFFER_SIZE];  // 参数JSON全局变量  
uint8_t Parse_ConnectJson(const char *jsonString, MQTT_Config *mqtt_info);
uint16_t  create_json_string(char *time, uint8_t queuenumber, char *WeightValue,
														char *PriceValue, char * SumValue, uint8_t KeyValue, uint8_t openstatus) ;
#endif
