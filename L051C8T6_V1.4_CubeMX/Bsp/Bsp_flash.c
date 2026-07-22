/******************************************************************************
  * @功能描述：	1.擦除片上flash
								2.写片上flash
								3.片内flash存储联网信息
								4.片内flash分区
								5.读取片内flash的联网信息
								
  * @注意事项：	一页大小128字节
******************************************************************************/
#include "Bsp_flash.h"
#include "Bsp_usart1.h"
#include <stdio.h>
#include <string.h>

/****************************************************
*   @brief: 擦除片上flash
*   @Inval: 1.start_page_num:要擦除的page起始编号
            2.all_page_num:要擦除的页数
***************************/
void Chip_Flash_Erase(uint32_t start_page_num, uint16_t all_page_num)
{
	HAL_FLASH_Unlock();
	uint32_t SECTORError = 0;
	FLASH_EraseInitTypeDef EraseInitStruct;
	EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGES;
	EraseInitStruct.NbPages = all_page_num;
	EraseInitStruct.PageAddress = (start_page_num-1) * CHIP_FLASH_PAGE_SIZE + 0x08000000 ;
	if (HAL_FLASHEx_Erase(&EraseInitStruct, &SECTORError) != HAL_OK) {
			/*擦除出错，返回，实际应用中可加入处理 */
			printf("\r\nError:片内FLASH擦除失败!!!\r\n");
	}
	HAL_FLASH_Lock();
}

/****************************************************
*   @brief: 写片上flash
*   @Inval: 1.start_addr:要写的flash起始地址
            2.wdata:要写的数据数组起始地址
            3.wnum :要写的数据长度,单位:Bytes
***************************/
void Chip_Flash_Programme(uint32_t start_addr, uint32_t *wdata, uint32_t wnum)
{
	HAL_FLASH_Unlock();
	uint32_t cnt = 0;
	uint32_t Address = start_addr;
  while (cnt < wnum) {
		if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, Address, wdata[cnt])== HAL_OK) {
				Address = Address + 4;
				cnt++;
		} else {
				/*写入出错，返回，实际应用中可加入处理*/
				printf("\r\nError:片内FLASH编程失败!!!\r\n");
		}
  }
	HAL_FLASH_Lock();
}

/**
 * @Brief	把联网Info存在片内FLASH
 * @Param1	info: 待保存的联网信息结构体
 * @Retval	None
 * @Note	先擦除整个 INFO 区域，再将 info 结构体内容写入
**/
void Info_SaveChipFLASH(const InfoCB info)
{
    // 1. 计算擦除参数 
    // 计算 INFO 区域在整个 Flash 中的起始页码 
    // STM32L0x 的 Flash 起始地址是 0x08000000
    uint32_t start_page_num;
    start_page_num = (INFO_FLASH_START - APP_FLASH_START) / CHIP_FLASH_PAGE_SIZE ;
    // 2. 擦除整个 INFO 区域 (5KB, 共 40 页)
		uint32_t info_flash_page_cnt = 5 * 1024 / CHIP_FLASH_PAGE_SIZE;
    // 确保在写入前，整个区域都被擦除
    Chip_Flash_Erase(start_page_num, info_flash_page_cnt);
    // 3. 准备写入参数 
    uint32_t *wptr = (uint32_t *)&info;
    // 4. 编程写入数据 
    Chip_Flash_Programme(INFO_FLASH_START, wptr, INFOCB_SIZE);
    printf("Info信息已保存\r\n");
}

/**
 * @Brief	从片内FLASH读取Info信息
 * @Retval	Info_tmp：读到的联网信息
 * @Note	Flash可以直接通过地址访问。该函数将 INFO_FLASH_START 处的内存内容
          复制到局部变量 Info_tmp 中，并返回。
**/
InfoCB Info_ReadChipFLASH(void)
{	
	// 1. 定义临时结构体变量用于接收数据
	InfoCB Info_tmp;
	
	// 2. 将 Flash 存储区的起始地址强制类型转换为 InfoCB* 指针
	const InfoCB *flash_info_ptr = (const InfoCB *)INFO_FLASH_START;
	// 3. 将 Flash 地址上的数据通过 memcpy 复制到 RAM 中的临时变量 Info_tmp
	// INFOCB_SIZE 已定义为 sizeof(InfoCB) 的字节数
	#if defined(INFOCB_SIZE)
			size_t read_size = INFOCB_SIZE;
	#else
			// INFOCB_SIZE 未定义，使用 sizeof 运算符
			size_t read_size = sizeof(InfoCB);
	#endif
	
	memcpy(&Info_tmp, flash_info_ptr, read_size);
	// 4. 日志输出相关信息打印输出
	if(Info_tmp.MQTT_Info_Available)
	{
		printf("\r\n-------联网信息-------\r\n");
		printf("Broker: %s:%d\n", Info_tmp.MQTT_Info.broker_address, Info_tmp.MQTT_Info.broker_port);
		printf("Client ID: %s\n", Info_tmp.MQTT_Info.client_id);
		printf("Username: %s\n", Info_tmp.MQTT_Info.username);
		printf("Password: %s\n", Info_tmp.MQTT_Info.password);
		printf("\r\n---------------------\r\n");
	}
	else
	{
		printf("腾讯云信息未更新\r\n");
	}
	// 5. 返回读取到的结构体
	return Info_tmp;
}
