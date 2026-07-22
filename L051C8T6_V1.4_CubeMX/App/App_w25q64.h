#ifndef _APP_W25Q64_H
#define _APP_W25Q64_H
#include "main.h"
/* 存储管理参数 */
#define FIRST_USABLE_BLOCK   0               // 从第0块开始使用
#define FIRST_USABLE_ADDR    (FIRST_USABLE_BLOCK * W25Q64_BLOCK_SIZE) // 0x0
#define RECORDS_PER_BLOCK  (W25Q64_BLOCK_SIZE / RECORD_SIZE)  // 每块存储的记录数
#define MAX_RECORDS        ((TOTAL_BLOCKS - OTA_RESERVED_BLOCKS) * RECORDS_PER_BLOCK)  // 最大记录数
#define TIMESTAMP_SIZE		20
#define SUNVALUE_SIZE			16
#define WEIGHTVALUE_SIZE	16
#define PRICEVALUE_SIZE		16
#define QUEUENUMBER_SIZE	1
// RESERVED_SIZE 的计算:(一条记录凑成256Byets)
// 256 - (TIMESTAMP_SIZE + SUNVALUE_SIZE + WEIGHTVALUE_SIZE + PRICEVALUE_SIZE + 
//         sizeof(uint16_t key_code) + sizeof(uint8_t openstatus) + 
//         QUEUE_NUMBER_SIZE + sizeof(uint8_t checksum))
// 256 - (20 + 16 + 16 + 16 + 2 + 1 + 1 + 1) = 183
#define RESERVED_SIZE 	(256 - TIMESTAMP_SIZE - SUNVALUE_SIZE -WEIGHTVALUE_SIZE- PRICEVALUE_SIZE - 5) 
typedef struct __attribute__((packed)) {
    char timestamp[TIMESTAMP_SIZE];      // "YYYY-MM-DD HH:MM:SS"
    char SumValue[SUNVALUE_SIZE];
    uint16_t key_code;
    uint8_t openstatus;
    char WeightValue[WEIGHTVALUE_SIZE];
    char PriceValue[PRICEVALUE_SIZE];
		uint8_t queuenumber;              // <--- 新增：同一秒内上传数据的序号 (0-255)
    uint8_t checksum;
    uint8_t reserved[RESERVED_SIZE]; // 填充至256字节
} ScaleRecord;  // 强制sizeof(ScaleRecord)=256
// 存储管理状态
typedef struct {
    uint32_t write_addr;     // 下次写入地址
    uint32_t oldest_addr;    // 最旧记录地址
    uint16_t record_count;   // 当前记录数
    uint8_t initialized;
} StorageManager;
#define RECORD_SIZE        sizeof(ScaleRecord)  // 自动计算记录大小
extern StorageManager storage;
uint8_t calculate_checksum(const ScaleRecord *record);
void Storage_Init(void);
void format_storage(void) ;
void Save_Record(const char *SumValue, uint16_t key_code, 
                uint8_t openstatus, const char *WeightValue, 
                const char *PriceValue, uint8_t flag) ;


#endif
