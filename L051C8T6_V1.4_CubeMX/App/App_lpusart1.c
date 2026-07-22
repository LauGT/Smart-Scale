/******************************************************************************
  * @功能描述：	解析电子秤发过来的字符串
  * @注意事项：	电子秤通信格式：
		帧头(2字节)  S字符串数据K字符串数据C字符串数据W字符串数据P字符串数据   帧尾(2字节)
		--帧头码:"AT"   
		-总价S;键值K;开关状态C;重量W;单价P;
		--帧尾码:0D 0A("\r\n")
		"ATS100.0K1C0W25.0P4.0\r\n"  :总价100元，键值1，开关状态关闭，重量25.0KG，单价4.0元  
******************************************************************************/
#include "Bsp_usart1.h"
#include "Bsp_lpusart1.h"
#include "Bsp_mqtt.h"
#include "Bsp_rtc.h"
#include "App_4g.h"
#include "App_lpusart1.h"
#include "App_w25q64.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
// 键值映射表（4行x6列键盘）
typedef struct {
    uint32_t mask;
    uint16_t key_code;  // 整型键值（如101=第1行第1列）（000表示无按键按下）
} KeyMap;

// 键值映射表
static const KeyMap key_map[] = {
    {0x000001, 101}, {0x000002, 102}, {0x000004, 103},
    {0x000008, 104}, {0x000010, 105}, {0x000020, 106},
    {0x000040, 201}, {0x000080, 202}, {0x000100, 203},
    {0x000200, 204}, {0x000400, 205}, {0x000800, 206},
    {0x001000, 301}, {0x002000, 302}, {0x004000, 303},
    {0x008000, 304}, {0x010000, 305}, {0x020000, 306},
    {0x040000, 401}, {0x080000, 402}, {0x100000, 403},
    {0x200000, 404}, {0x400000, 405}, {0x800000, 406}
};
// 将十六进制键值转换为按键名称（返回键值数组和数量）
void hex_to_keynames(const char* hex, uint16_t *key_codes, uint8_t *key_count) 
{
	uint32_t mask = strtoul(hex, NULL, 16);
	*key_count = 0;
	for (size_t i = 0; i < sizeof(key_map)/sizeof(key_map[0]); i++) {
			if (mask & key_map[i].mask) {
					key_codes[(*key_count)++] = key_map[i].key_code;
			}
	}
	if (*key_count == 0) {
			key_codes[(*key_count)++] = 0;  // 无按键时返回0
	}
}
/**
  * @Brief	解析电子秤发送过来的字符串并在最后存储
  * @Param1	received_str：电子秤发送过来的字符串
  * @Retval	param:存储解析完成后的参数
  * @Note		有几个按键拆分成几条记录
**/
void Parse_DZCstring(const char *received_str) 
{
	if (strstr(received_str, "ATS") != NULL) 
	{
		char SumValue[SUNVALUE_SIZE] = {0};
		char KeyHex[7] = {0};
		uint8_t openstatus = 0;
		char WeightValue[WEIGHTVALUE_SIZE] = {0};
		char PriceValue[PRICEVALUE_SIZE] = {0};
		uint16_t key_codes[6];  // 最多支持6个按键组合
		uint8_t key_count = 0;
		// 检查输入有效性
		if (!received_str) {
				printf("Error: Received string is NULL\n");
				return;
		}
		const char *ptr = received_str;
		// 解析 SumValue (S100.0)
		ptr = strchr(ptr, 'S');
		if (ptr) {
			const char *end = strpbrk(ptr + 1, "KCWP\r\n");
			if (end) {
					strncpy(SumValue, ptr + 1, end - (ptr + 1));
					SumValue[end - (ptr + 1)] = '\0';
			} else {
					strncpy(SumValue, ptr + 1, sizeof(SumValue) - 1);
			}
		}
		
		// 解析 KeyHex (K000001)
		ptr = strchr(ptr, 'K');
		if (ptr) {
				const char *end = strpbrk(ptr + 1, "CWP\r\n");
				if (end) {
						strncpy(KeyHex, ptr + 1, end - (ptr + 1));
						KeyHex[end - (ptr + 1)] = '\0';
				} else {
						strncpy(KeyHex, ptr + 1, sizeof(KeyHex) - 1);
				}
				// 转换为键值数组
				hex_to_keynames(KeyHex, key_codes, &key_count);
		}
		
		// 解析其他字段
		ptr = strchr(ptr, 'C');
		if (ptr) openstatus = atoi(ptr + 1);
		
		ptr = strchr(ptr, 'W');
		if (ptr) {
				const char *end = strpbrk(ptr + 1, "P\r\n");
				if (end) strncpy(WeightValue, ptr + 1, end - (ptr + 1));
		}
		
		ptr = strchr(ptr, 'P');
		if (ptr) {
				const char *end = strpbrk(ptr + 1, "\r\n");
				if (end) strncpy(PriceValue, ptr + 1, end - (ptr + 1));
		}
		// 打印解析结果
		printf("\r\n----按键解析结果----\r\n");
		RTC_GetSysTime();
		printf("此时系统时间: %04d-%02d-%02d %02d:%02d:%02d\r\n",
						Now_Date.Year+2000, Now_Date.Month, Now_Date.Date, 
						Now_Time.Hours, Now_Time.Minutes, Now_Time.Seconds);
		printf("Parsed values:\n");
		printf("SumValue: %s\n", SumValue);
//		printf("KeyHex: %s\n", KeyHex);
		printf("KeyCodes: ");
		for (int i = 0; i < key_count; i++) {
				printf("%d ", key_codes[i]);
		}
		printf("\r\nopenstatus: %d\n", openstatus);
		printf("WeightValue: %s\n", WeightValue);
		printf("PriceValue: %s\n", PriceValue);
		uint8_t flag = 0;//判断是否有组合键
		if (key_count > 1) flag = 1;
		// 为每个按键单独存储记录
		for (int i = 0; i < key_count; i++) {
				Save_Record(SumValue, key_codes[i], openstatus, WeightValue, PriceValue, flag);
		}
	}
}
