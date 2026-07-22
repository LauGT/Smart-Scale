#ifndef _BSP_W25Q64_H
#define _BSP_W25Q64_H
#include "main.h"

/* W25Q64 参数 */
#define W25Q64_SIZE        (8 * 1024 * 1024)  // 8MB
#define W25Q64_BLOCK_SIZE  (64 * 1024)        // 64KB/块
#define TOTAL_BLOCKS       (W25Q64_SIZE / BLOCK_SIZE)  // 128块
#define W25Q64_PAGE_SIZE   256                // 页大小
#define W25Qxx_CS_ENABLE		HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_RESET)	// W25Qxx的SPI片选使能
#define W25Qxx_CS_DISABLE 	HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_SET)	  // W25Qxx的SPI片选失能

void W25Qxx_Init				(void);	// W25Qxx初始化
void W25Qxx_WaitBusy		(void); // 等待W25Qxx忙碌
void W25Qxx_WriteEnable	(void);	// W25Qxx写使能
void W25Qxx_Erase64k		(uint8_t blockNB);	// W25Qxx块擦除(64KB)
void W25Qxx_PageWrite		(uint8_t *wbuff, uint16_t pageNB);	// W25Qxx页编程(256B),必须凑满256B
void W25Qxx_Read				(uint8_t *rbuff, uint32_t addr, uint32_t datalen);	// 读W25Qxx指定地址
#endif
