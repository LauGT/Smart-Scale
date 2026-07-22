/******************************************************************************
  * @功能描述：		W25Qxx的使能、失能、读写擦
  * @配置说明：	  硬件SPI+软件CS
  * @注意事项：	  Sector-4KB,Page-32KB,Block-64KB
******************************************************************************/
#include "Bsp_w25q64.h"
#include "spi.h"
uint8_t SPI1_ReadwriteByte(uint8_t txd)
{
	while(__HAL_SPI_GET_FLAG(&hspi1, SPI_FLAG_TXE) != 1){}
	uint8_t rxd;
	HAL_SPI_TransmitReceive(&hspi1, &txd, &rxd, sizeof(txd), HAL_MAX_DELAY);
	return rxd;
}
void SPI1_Write(uint8_t *wdata, uint32_t datalen)
{
	for(uint32_t i = 0; i < datalen; i++)
	{
		SPI1_ReadwriteByte(wdata[i]);
	}
}
void SPI1_Read(uint8_t *rdata, uint32_t datalen)
{
	for(uint32_t i = 0; i < datalen; i++)
	{
		rdata[i] = SPI1_ReadwriteByte(0xff);
	}
}
/* W25Qxx初始化:片选失能 */
void W25Qxx_Init(void)
{
	W25Qxx_CS_DISABLE;
}
/* 等待W25Qxx忙碌 */
void W25Qxx_WaitBusy(void)
{
	uint8_t res;
	do
	{
		W25Qxx_CS_ENABLE;
		SPI1_ReadwriteByte(0x05);
		res = SPI1_ReadwriteByte(0xff);
		W25Qxx_CS_DISABLE;
	}while((res&0x01) == 0x01);
}
/* W25Qxx写使能(和CS不一样) */
void W25Qxx_WriteEnable(void)
{
	W25Qxx_WaitBusy();
	W25Qxx_CS_ENABLE;
	SPI1_ReadwriteByte(0x06);
	W25Qxx_CS_DISABLE;
}
/* W25Qxx块擦除(64KB) */
void W25Qxx_Erase64k(uint8_t blockNB)
{
	uint8_t wdata[4];
	wdata[0] = 0xD8;
	wdata[1] = (blockNB * 64 * 1024) >> 16;
	wdata[2] = (blockNB * 64 * 1024) >> 8;
	wdata[3] = (blockNB * 64 * 1024) >> 0;
	W25Qxx_WaitBusy();
	W25Qxx_WriteEnable();
	W25Qxx_CS_ENABLE;
	SPI1_Write(wdata, sizeof(wdata));
	W25Qxx_CS_DISABLE;
	W25Qxx_WaitBusy();	// 等待擦除完成
}
/* W25Qxx页编程(256B),必须凑满256B */
void W25Qxx_PageWrite(uint8_t *wbuff, uint16_t pageNB)
{
	uint8_t wdata[4];
	wdata[0] = 0x02;
	wdata[1] = (pageNB * 256) >> 16;
	wdata[2] = (pageNB * 256) >> 8;
	wdata[3] = (pageNB * 256) >> 0;
	W25Qxx_WaitBusy();
	W25Qxx_WriteEnable();
	W25Qxx_CS_ENABLE;
	SPI1_Write(wdata, sizeof(wdata));
	SPI1_Write(wbuff, 256);
	W25Qxx_CS_DISABLE;
}
/* 读W25Qxx指定地址 */
void W25Qxx_Read(uint8_t *rbuff, uint32_t addr, uint32_t datalen)
{
	uint8_t wdata[4];
	wdata[0] = 0x03;
	wdata[1] = addr >> 16;
	wdata[2] = addr >> 8;
	wdata[3] = addr >> 0;
	W25Qxx_WaitBusy();
	W25Qxx_CS_ENABLE;
	SPI1_Write(wdata, sizeof(wdata));
	SPI1_Read(rbuff, datalen);
	W25Qxx_CS_DISABLE;
}

