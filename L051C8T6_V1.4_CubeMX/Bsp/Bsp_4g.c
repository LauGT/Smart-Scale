/******************************************************************************
  * @����������	1.4Gָ���
								2.4G��־���
								3.4Gģ�鷢���ַ������ͷ���
								4.
								
								
  * @����˵����	9600 �͹��Ĵ���1       
******************************************************************************/
#include "Bsp_4g.h"
#include "Bsp_mqtt.h"
#include <stdio.h>
#include <string.h>
 _4G_AT_CB _4G_AT = 
{
	.SIM_Switch="AT+QDSIM=0\r\n",//�л�SIM��
	.Net_ON="AT+CFUN=1\r\n",     //����ע������
	.Net_OFF="AT+CFUN=0\r\n",		 //ע������
	.RESET="AT+CFUN=1,1\r\n",       	//������λ
	.ATE="ATE0\r\n" ,    		    		//�رջ���
	.SIM_Test="AT+QCCID\r\n" ,       		//����SIM��
	.CREG="AT+CREG=1\r\n",   		  	//ע������
	.URC="AT+CREG?\r\n",     				//��ѯ����ע��״̬
	.MQTT_OPEN="AT+QMTOPEN=0,\"bemfa.com\",9501\r\n",  //���İͷ���
	.MQTT_CONN="AT+QMTCONN=0,\"YOUR_BEMFA_PRIVATE_KEY\",\"DZCconnect\",\"\"\r\n", //���ӿͻ��˵� MQTT ������ 
	.MQTT_SUB="AT+QMTSUB=0,1,\"DZCconnect\",2\r\n"  ,   //MQTT�������� QOS=2
	.MQTT_PUB="AT+QMTPUBEX=0,2,1,0,\"DZCconnect\",",//MQTT����
	.MQTT_UNS="AT+QMTUNS=0,1,\"DZCconnect\",2\r\n",//�˶�
	.MQTT_TIME="AT+QLTS=2\r\n"//Уʱ:+QLTS: "2025/09/16,16:31:23+32,0"
};

/**
  * @Brief	��־���4Gģ�鴮����Ϣ
  * @Param1	None
  * @Retval	None
  * @Note		None
**/
void _4G_Log_Printf(void)
{
	USART2_Log_Printf();
}
/**
  * @Brief	4Gģ�鷢���ַ������ͷ���
  * @Param1	None
  * @Retval	None
  * @Note		None
**/

void _4G_Send_Sting_To_BemFa(char *string)
{
    char cmd_buf[256] = {0};
		uint16_t length = strlen(string);
    // 1. ���첢���� AT ����
    snprintf(cmd_buf, sizeof(cmd_buf),"AT+QMTPUBEX=0,2,1,0,\"DZCconnect\",%d\r\n" , length);
    _4G_Printf("%s", cmd_buf);
		// 2. �ȴ�4gģ��"<"
		HAL_Delay(1000);
		_4G_Printf("%s", string);
		_4G_Log_Printf();
}
/**
  * @Brief	4Gģ�鷢���ַ�������Ѷ��
  * @Param1	None
  * @Retval	None
  * @Note		None
**/

void _4G_Send_Sting_To_TenCent(char *string)
{
    char cmd_buf[256] = {0};
		uint16_t length = strlen(string);
    char product_id[16] = {0};
    char device_name[32] = {0};
    // 1. �� ClientID ��ȡ ProductID �� DeviceName
		if(Info.MQTT_Info_Available)
		{
			split_device_id(Info.MQTT_Info.client_id, product_id, device_name, 10);
		}
		else
		{
			while(1)
			{
				printf("\r\nError:4Gģ�鷢���ַ�������Ѷ�Ƴ�������Ѷ����Ϣδ����!!!\r\n");
				HAL_Delay(2000);
			}
		}
		// 2. ��̬���� topic
    char topic[50] = {0};
    snprintf(topic, sizeof(topic), "$thing/up/property/%s/%s", product_id, device_name);
		// 3. ���첢���� AT ����
		snprintf(cmd_buf, sizeof(cmd_buf), "AT+QMTPUBEX=0,2,1,0,\"%s\",%d\r\n", topic, length);
    _4G_Printf("%s", cmd_buf);
		// 2. �ȴ�4gģ��"<"
		HAL_Delay(300);
		USART2_Log_Get();
//		char *str = USART2_Log_Get();
//		printf("str:%s\r\n",str);
		_4G_Printf("%s", string);
		printf("\r\n�ѷ���param��4gģ��\r\n");
}
/**
 * @brief �� ClientID ����ȡ ProductID �� DeviceName
 * @param client_id ����� ClientID���� "WFNE1QFLWK2025000001"��
 * @param product_id ����� ProductID���� "WFNE1QFLWK"��
 * @param device_name ����� DeviceName���� "2025000001"��
 * @return 0 �ɹ���-1 ʧ�ܣ����ʽ����
 */
void split_device_id(const char *input, char *part1, char *part2, int len1) 
{
	strncpy(part1, input, len1);
	part1[len1] = '\0';          // ȷ����ֹ
	strcpy(part2, input + len1); // ʣ�ಿ��
}


/**
  * @Brief	4G����Ʒ�����ʱ����ʱ���ַ���
  * @Param1	None
  * @Retval	time:ʾ����Ӧ: "+QLTS: "2025/09/16,16:50:43+32,0"
  * @Note		None
**/
void _4G_GetTimeString(char *time_buffer)
{
	printf("\r\n...��ʼУʱ...\r\n");
	_4G_Printf(_4G_AT.MQTT_TIME);
	HAL_Delay(500);
	char *time;
	time = USART2_Log_Get();
	memcpy(time_buffer, time, strlen(time));
}





