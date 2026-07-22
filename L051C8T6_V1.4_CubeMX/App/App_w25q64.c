#include "Bsp_w25q64.h"
#include "Bsp_rtc.h"
#include "Bsp_usart1.h"
#include "App_w25q64.h"
#include <stdio.h>
#include <string.h>
StorageManager storage;
// 新增：用于队列编号的静态变量
static uint8_t last_second = 0xFF; // 初始化为不可能的秒值，确保第一次保存时重置为 0
static uint8_t current_queue_number = 0;
// App_w25q64.c - 修正后的 Storage_Init

void Storage_Init(void) {
    // 1. 初始化指针和计数
    // 最老数据（oldest_addr）默认为 Flash 的起始可用地址。
    storage.oldest_addr = FIRST_USABLE_ADDR; 
    storage.write_addr = FIRST_USABLE_ADDR; 
    storage.record_count = 0;
    
    // 2. 遍历 Flash 寻找已存储的记录
    ScaleRecord record;
    uint32_t addr = FIRST_USABLE_ADDR;

    while (addr < W25Q64_SIZE) 
    {
        W25Qxx_Read((uint8_t*)&record, addr, sizeof(record));
        
        // 检查是否全FF（未写入区域）
        uint8_t is_empty = 1;
        for (uint16_t i = 0; i < sizeof(record); i++) {
            // 检查整个记录是否都是 0xFF
            if (((uint8_t*)&record)[i] != 0xFF) {
                is_empty = 0;
                break; // 发现非 0xFF，说明已写入数据
            }
        }
        
        if (is_empty) 
        {
            // 找到第一个空闲区域，这是下一个写入地址
            storage.write_addr = addr; 
            break; // 停止扫描
        }
        
        // 3. 校验并计数有效记录
        if (calculate_checksum(&record) == record.checksum) {
            storage.record_count++;
            // 记录有效，继续扫描下一条
        }
        else {
            // 记录损坏，不计入总数。
            // 仅打印错误信息，继续扫描下一个地址，不影响计数。
            printf("Error: 记录损坏 0x%08X, 跳过计数.\r\n", addr);
        }
        
        addr += sizeof(record); // 无论是否损坏，都移到下一条记录的地址
    }
    // 4. 最终状态输出和校验
    
    // 如果整个 Flash 被写满，write_addr 将等于 W25Q64_SIZE
    if (addr >= W25Q64_SIZE) {
        storage.write_addr = W25Q64_SIZE;
        printf("警告：Flash 存储已满！请尽快上传并擦除。\n");
    }
    storage.initialized = 1;  // 必须显式设置初始化标志！
    printf("存储初始化完成：\n");
    printf("  已存记录数：%d 条\n", storage.record_count);
    printf("  最早记录地址：0x%08X\n", storage.oldest_addr); // 始终是起始块
    printf("  下一个写入地址：0x%08X\n", storage.write_addr);
}
// 计算存储的数据校验和以此来判断数据是个否损坏（排除checksum自身）
uint8_t calculate_checksum(const ScaleRecord *record) {
    uint8_t *p = (uint8_t*)record;
    uint8_t sum = 0;
    for (size_t i = 0; i < sizeof(*record) - 1 - RESERVED_SIZE; i++) {
        sum ^= p[i];
    }
    return sum;
}
// 格式化整个存储区
void format_storage(void) {
    for (uint8_t i = FIRST_USABLE_ADDR / W25Q64_BLOCK_SIZE; i < W25Q64_SIZE / W25Q64_BLOCK_SIZE; i++) {
        W25Qxx_Erase64k(i);
    }
    storage.write_addr = FIRST_USABLE_ADDR;
    storage.record_count = 0;
    printf("存储区已格式化\n");
}



/**
 * @brief 保存记录到W25Q64闪存
 * @param SumValue 总价字符串
 * @param key_code 按键
 * @param openstatus 开关状态
 * @param WeightValue 重量值
 * @param PriceValue 单价
 */
void Save_Record(const char *SumValue, uint16_t key_code, 
                uint8_t openstatus, const char *WeightValue, 
                const char *PriceValue, uint8_t flag) //flag用来判断是否有组合键（0）
{
    // === 1. 检查初始化状态 ===
    if (!storage.initialized) {
        printf("存储未初始化\n");
        return;
    }
		ScaleRecord record;
			memset(&record, 0xFF, sizeof(record));  // 重要！所有未使用区域填0xFF
    // === 2. 检查存储空间 ===
    if (storage.write_addr + sizeof(ScaleRecord) > W25Q64_SIZE) {
        printf("存储空间已满，当前地址: 0x%08X\n", storage.write_addr);
        return;
    }
    // === 3. 填充记录数据 ===
		if(!flag)//无组合键
		{
			// 获取当前时间（需实现RTC_GetTime）
			RTC_GetSysTime();
			// *** 核心逻辑：计算 queuenumber ***
			if (Now_Time.Seconds == last_second) {
					// 同一秒内，增加序号
					current_queue_number++;
					if (current_queue_number >= 255) {
							 // 防止溢出，虽然在同一秒内不太可能超过 255 次
							 current_queue_number = 255;
					}
			} else {
					// 新的一秒，重置序号并更新秒值
					last_second = Now_Time.Seconds;
					current_queue_number = 0;
			}
			
			// 写入 queuenumber
			record.queuenumber = current_queue_number;
		}
    else
		{
			record.queuenumber = 0;
		}
    // *****************************
		RTC_GetSysTime();
    snprintf(record.timestamp, sizeof(record.timestamp),
            "%04d-%02d-%02d %02d:%02d:%02d",
            Now_Date.Year + 2000, Now_Date.Month, Now_Date.Date,
            Now_Time.Hours, Now_Time.Minutes, Now_Time.Seconds);

    strncpy(record.SumValue, SumValue, sizeof(record.SumValue) - 1);
    record.key_code = key_code;
    record.openstatus = openstatus;
    strncpy(record.WeightValue, WeightValue, sizeof(record.WeightValue) - 1);
    strncpy(record.PriceValue, PriceValue, sizeof(record.PriceValue) - 1);
    record.checksum = calculate_checksum(&record);

    // === 4. 计算页号 ===
    uint16_t page_num = storage.write_addr / W25Q64_PAGE_SIZE;
    // === 5. 写入闪存 ===
    W25Qxx_PageWrite((uint8_t*)&record, page_num);
    
    // === 6. 更新状态 ===
    storage.write_addr += sizeof(record);
    storage.record_count++;
    
    printf("记录保存成功 @ 页%d (地址 0x%08X)\n", 
          page_num, storage.write_addr - sizeof(record));
}

