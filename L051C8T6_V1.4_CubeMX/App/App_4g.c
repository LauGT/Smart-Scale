/******************************************************************************
  * @功能描述：	1.4G模块配置
								2.单片机联网由巴法云转腾讯云
								3.设置系统时间
******************************************************************************/
#include "Bsp_4g.h"
#include "Bsp_mqtt.h"
#include "Bsp_usart1.h"
#include "Bsp_flash.h"
#include "Bsp_rtc.h"
#include "Bsp_w25q64.h"
#include "App_4g.h"
#include "App_w25q64.h"
#include <stdio.h>
#include <string.h>
/**
  * @Brief	4G模块配置
  * @Param1	None
  * @Retval	None
  * @Note		先检查标志位，如果为0，说明直连巴法云，
						如果为1，说明之前连过巴法云并且已将联网信息存在片内，转到腾讯云
**/
void _4G_Config(void)
{
	printf("\r\n----开始配置4G模块----\r\n");
	printf("\r\n...注销网络...\r\n");
	_4G_Printf(_4G_AT.Net_OFF);
	HAL_Delay(4000);
	_4G_Log_Printf();
	printf("\r\n...切换SIM卡...\r\n");
	_4G_Printf(_4G_AT.SIM_Switch);
	HAL_Delay(4000);
	_4G_Log_Printf();
	printf("\r\n...重新注册网络...\r\n");
	_4G_Printf(_4G_AT.Net_ON);
	HAL_Delay(4000);	
	_4G_Log_Printf();
	printf("\r\n...软件复位...\r\n");
	_4G_Printf(_4G_AT.RESET);
	HAL_Delay(4000);
	_4G_Log_Printf();
	printf("\r\n...测试SIM卡...\r\n");
	_4G_Printf(_4G_AT.SIM_Test);
	HAL_Delay(4000);
	_4G_Log_Printf();
	printf("\r\n...注册网络...\r\n");
	_4G_Printf(_4G_AT.CREG);
	HAL_Delay(4000);
	_4G_Log_Printf();
	printf("\r\n...查询网络注册状态...\r\n");
	_4G_Printf(_4G_AT.URC);
	HAL_Delay(4000);//订阅云需要适当增加延时
	_4G_Log_Printf();
	//检查标志位
	if(Info.MQTT_Info_Available)
	{
		printf("\r\n...开始连接腾讯云...\r\n");
		memset(_4G_AT.MQTT_OPEN, 0 , sizeof(_4G_AT.MQTT_OPEN));
		memset(_4G_AT.MQTT_CONN, 0 , sizeof(_4G_AT.MQTT_OPEN));
		memset(_4G_AT.MQTT_SUB, 0, sizeof(_4G_AT.MQTT_SUB));
		memset(_4G_AT.MQTT_PUB, 0, sizeof(_4G_AT.MQTT_PUB));
		char product_id[32] = {0};
    char device_name[32] = {0};
		snprintf(_4G_AT.MQTT_OPEN, sizeof(_4G_AT.MQTT_OPEN), "AT+QMTOPEN=0,\"%s\",%d\r\n", Info.MQTT_Info.broker_address, Info.MQTT_Info.broker_port);  //订阅云
		snprintf(_4G_AT.MQTT_CONN, sizeof(_4G_AT.MQTT_CONN), "AT+QMTCONN=0,\"%s\",\"%s\",\"%s\"\r\n", Info.MQTT_Info.client_id, Info.MQTT_Info.username, Info.MQTT_Info.password);  //订阅云
		split_device_id(Info.MQTT_Info.client_id, product_id, device_name, 10) ;
    printf("\r\n...ProductID: %s...\r\n", product_id);  // WFNE1QFLWK
    printf("\r\n...DeviceName: %s...\r\n", device_name); // 2025000001
		snprintf(_4G_AT.MQTT_SUB, sizeof(_4G_AT.MQTT_SUB), "AT+QMTSUB=0,1,\"$thing/down/property/%s/%s\",0\r\n", product_id, device_name);
		snprintf(_4G_AT.MQTT_UNS, sizeof(_4G_AT.MQTT_UNS), "AT+QMTSUB=0,1,\"$thing/down/property/%s/%s\",0\r\n", product_id, device_name);
	}
	else
	{
		printf("\r\n...开始连接巴法云...\r\n");
	}
	printf("\r\n...退订主题...\r\n");
	_4G_Printf(_4G_AT.MQTT_UNS);
	HAL_Delay(4000);
	_4G_Log_Printf();
	printf("\r\n...订阅云...\r\n");
	_4G_Printf(_4G_AT.MQTT_OPEN);
	HAL_Delay(4000);
	_4G_Log_Printf();
	printf("\r\n...连接客户端到 MQTT 服务器...\r\n");
	_4G_Printf(_4G_AT.MQTT_CONN);
	HAL_Delay(4000);
	_4G_Log_Printf();
	printf("\r\n...MQTT订阅主题...\r\n");
	_4G_Printf(_4G_AT.MQTT_SUB);
	HAL_Delay(4000);
	_4G_Log_Printf();
	printf("4G模块配置完成\r\n");
}
/**
  * @Brief	由巴法云转腾讯云
  * @Param1	string：串口从4g接收到的字符串
  * @Retval	None
  * @Note		
**/
// 定义 QMTRECV 响应的关键字
#define QMTRECV_KEYWORD "QMTRECV" 
void _4g_change_Cloud(char *string)
{
    // --- 临时变量声明 ---
	MQTT_Config mqtt_info;
	memset(&mqtt_info, 0, sizeof(mqtt_info));
    
   char *json_start = NULL;
   char *json_end = NULL;
   char json_buffer[JSON_BUFFER_SIZE] = {0}; // 临时缓冲区，用于存储提取出的纯 JSON 
   
   // 标记是否成功完成提取和解析
   uint8_t parse_successful = 0; 
   
   // --- 1. 查找并验证 QMTRECV 响应 ---
   if (strstr(string, QMTRECV_KEYWORD) == NULL) 
   {
     printf("\r\nError: 未找到 QMTRECV 响应关键字!\r\n");
   }
   else 
   {
     // --- 2. 提取纯 JSON 字符串 ---
     // 查找 JSON 开始的{ 
     // 字符串格式: +QMTRECV: 0,0,"DZCconnect","{...}"
     json_start = strrchr(string, '{'); 
     if (json_start != NULL) 
     {
      // 查找 JSON 结束的} (注意：原始字符串末尾的 "})
			json_end = strrchr(json_start, '}'); 
			if (json_end != NULL && json_end > json_start) 
			{
					// 计算纯 JSON 字符串的长度
			    size_t json_len = json_end - json_start + 1;
					// --- 3. 安全复制和解析 ---
					if (json_len > 0 && json_len < JSON_BUFFER_SIZE) 
					{
							memcpy(json_buffer, json_start, json_len);
							json_buffer[json_len] = '\0'; // 确保终止
							// 调用 Parse_ConnectJson 解析纯 JSON 字符串
							if(Parse_ConnectJson(json_buffer, &mqtt_info) == 0) // 0 表示成功
							{
									parse_successful = 1; // 标记解析成功
							} 
							else 
							{
									printf("\r\nError: JSON 解析函数返回错误代码。\r\n");
							}
					} 
					else 
					{
							printf("\r\nError: 提取的 JSON 长度不合理 (len=%d)!\r\n", (int)json_len);
					}
			} 
			else 
			{
					printf("\r\nError: 无法找到 JSON 数据的结束\"}\"!\r\n");
			}
     } 
     else 
     {
         printf("\r\nError: 无法找到 JSON 数据的起始\"{\"!\r\n");
     }
   }
   
   // --- 4. 根据标记执行最终逻辑 ---
	if (parse_successful)
	{	
		//1.解析JSON并保存在全局变量Info
		memcpy(&Info.MQTT_Info, &mqtt_info, sizeof(mqtt_info));
		printf("\r\n联网JSON解析成功，结果如下：\r\n");
		printf("Broker: %s:%d\n", Info.MQTT_Info.broker_address, Info.MQTT_Info.broker_port);
		printf("Client ID: %s\n", Info.MQTT_Info.client_id);
		printf("Username: %s\n", Info.MQTT_Info.username);
		printf("Password: %s\n", Info.MQTT_Info.password);
		//2.更新标志位
		Info.MQTT_Info_Available = 1;
		//3.将联网信息存储在片内FLASH
		Info_SaveChipFLASH(Info);
		//4.转腾讯云
		printf("\r\n!!!----即将连接腾讯云----!!!\r\n");
		_4G_ON();
		HAL_Delay(500);
		_4G_Config();
		RTC_SetSysTime();
		RTC_GetSysTime();
		_4G_OFF();
	}
	else
	{
		// 统一的错误处理流程
		printf("\r\nError:联网JSON解析或提取错误!!!\r\n");
		printf("接收到的原始字符串:\r\n%s\r\n", string);
        
		while(1)
		{
			printf("\r\nError:联网JSON解析错误!!!\r\n");
			HAL_Delay(2000);
		}
	}
}

/**
 * @Brief	设置系统时间
 * @Param1	None
 * @Retval	None
 * @Note	从 4G 模块获取时间字符串并解析，然后设置 RTC。
**/
void RTC_SetSysTime(void)
{
	// 假设时间字符串最大长度为 64 字节
	char time_buffer[64] = {0}; 
	char *start_ptr;
	// 1. 从 4G 模块获取时间字符串
	_4G_GetTimeString(time_buffer);
	// 2. 检查返回的字符串是否包含正确的格式关键字 "QLTS"
	while (strstr(time_buffer, "QLTS") == NULL)
	{
		printf("\r\nError: 4G time string 未找到QLTS字样\r\n");
		printf("Received: %s\r\n", time_buffer);
		return;
	}
	// 3. 查找时间字符串的起始位置 "2025/09/16,16:50:43"
	// 时间数据在双引号之后开始。
	start_ptr = strstr(time_buffer, "\"");
	if (!start_ptr) {
			printf("\r\nError: Time string format error (missing initial quote).\r\n");
			return;
	}
	start_ptr++; // 跳过第一个双引号
	// 3. 定义 RTC 结构体变量
	RTC_TimeTypeDef NewTime = {0};
	RTC_DateTypeDef NewDate = {0};
	// 定义用于解析的临时变量
	int year, month, day, hour, minute, second;
	// 4. 解析时间字符串
	int count = sscanf(start_ptr, "%d/%d/%d,%d:%d:%d", 
										&year, &month, &day, 
										&hour, &minute, &second);
	if (count != 6) {
			printf("\r\nError: 解析时间字符串失败！！！\r\n");
			return;
	}
	// 5. 格式转换和校验
	// 日期 
	NewDate.Year  = (uint8_t)year;   
	NewDate.Month = (uint8_t)month;
	NewDate.Date  = (uint8_t)day;
	// 星期几通常不重要，给一个默认值
	NewDate.WeekDay = 0; // 0 表示不设置或使用默认值
	// 时间 
	NewTime.Hours   = (uint8_t)hour;
	NewTime.Minutes = (uint8_t)minute;
	NewTime.Seconds = (uint8_t)second;
	// 6. 调用底层设置函数
	RTC_SetTime(NewTime, NewDate);
	RTC_GetSysTime();
	printf("系统时间设置为: %04d-%02d-%02d %02d:%02d:%02d\r\n", Now_Date.Year+2000, Now_Date.Month, Now_Date.Date, Now_Time.Hours, Now_Time.Minutes, Now_Time.Seconds);
}

/**
 * @Brief	4G模块上传记录
 * @Param1	None
 * @Retval	None
 * @Note	None
**/

// 上传所有记录
void Upload_All_Records(void) {
    // === 1. 检查记录数 ===
    if (storage.record_count == 0) {
        printf("无记录需要上传\n");
        return;
    }
    ScaleRecord record;
    uint32_t addr = storage.oldest_addr;
    uint16_t success_count = 0;
    uint16_t failed_count = 0;
    printf("开始上传，总记录数：%d\n", storage.record_count);
    // === 2. 遍历所有记录 ===
    while (addr < storage.write_addr) {
        // 读取记录
        W25Qxx_Read((uint8_t*)&record, addr, sizeof(record));
        // === 3. 校验数据 ===
        if (calculate_checksum(&record) != record.checksum) {
            printf("记录损坏 @ 0x%08X，跳过\n", addr);
            addr += sizeof(record);
            failed_count++;
            continue;
        }
        // === 4. 调用4G发送 ===
				uint16_t len =  create_json_string(
						record.timestamp,
						record.queuenumber,
						record.WeightValue,
						record.PriceValue,
						record.SumValue,
						record.key_code,
						record.openstatus);  
				_4G_Send_Sting_To_TenCent(JSON_global_buffer); 
        success_count++; 
        addr += sizeof(record);
        HAL_Delay(300);  // 防止发送过快
    }

    // === 5. 上传后擦除 ===
    if (success_count > 0) {
        uint32_t first_block = storage.oldest_addr / W25Q64_BLOCK_SIZE;
        uint32_t last_block = (storage.write_addr - 1) / W25Q64_BLOCK_SIZE;
        
        printf("正在擦除块 %d-%d...\n", first_block, last_block);
        for (uint32_t i = first_block; i <= last_block; i++) {
            W25Qxx_Erase64k(i);
        }

        // === 6. 重置存储状态 ===
        storage.write_addr = first_block * W25Q64_BLOCK_SIZE;
        storage.oldest_addr = storage.write_addr;
        storage.record_count = 0;
    }
    printf("上传完成：成功 %d 条，失败 %d 条\n", success_count, failed_count);
		
}
