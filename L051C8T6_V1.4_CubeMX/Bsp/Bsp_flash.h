#ifndef _BSP_FLASH_H
#define _BSP_FLASH_H
#include "main.h"
#include "Bsp_mqtt.h"
#define CHIP_FLASH_PAGE_SIZE	(128u)	//一页大小（Bytes）
// ==========================================================
// STM32L051C8T6 (64KB Flash) 分区宏定义
// 程序区 (APP) 			占用 0x08000000 - 0x0800EBFF (59KB)
// 联网数据区 (INFO) 占用 0x0800EC00 - 0x0800FFFF (5KB)
// ==========================================================
#define INFO_FLASH_START    ((uint32_t)0x0800EC00)    // 5KB 区域的起始地址
#define INFO_FLASH_END      ((uint32_t)0x0800FFFF)    // 64KB Flash 的结束地址
#define APP_FLASH_START     ((uint32_t)0x08000000)    // 64KB Flash 的起始地址
#define APP_FLASH_END       ((uint32_t)0x0800EBFF)    // APP 区的结束地址 (INFO 区的前一个字节)

void Chip_Flash_Erase(uint32_t start_page_num, uint16_t all_page_num);
void Chip_Flash_Programme(uint32_t start_addr, uint32_t *wdata, uint32_t wnum);
void Info_SaveChipFLASH(const InfoCB info);
InfoCB Info_ReadChipFLASH(void);
#endif
