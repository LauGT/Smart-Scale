/******************************************************************************
  * @����������	1.����������Ϣȫ�ֱ���
								2.����JSON����
								3.����JSON����
  * @����˵����	����jansson�⣬�Ѻ�ջҪ�����
								Heap:0x400,Stack:0x800
******************************************************************************/
#include "Bsp_mqtt.h"
#include "Bsp_usart1.h"

#include "Bsp_4g.h"
#include "jansson.h" 
#include <stdio.h>  
#include <string.h>
InfoCB Info;	//������Ϣȫ�ֱ���
char JSON_global_buffer[JSON_BUFFER_SIZE];  // ����JSONȫ�ֱ���  
/*JSON��ʽ�ο���
 ��Ƭ�����Ͳ�������Ѷ�ƣ�
"{		
		"method":"control",
		"clientToken":"YOUR_CLIENT_ID",
		"params":
		{
			"time":"2025-11-23 16:46:29",
			"queuenumber":0,
			"WeightValue":"25.0",
			"PriceValue":"4.0",
			"SumValue":"102.0",
			"KeyValue":101,
			"openstatus":1,
			"device_id":2025000004
		}
	}"
	�ͷ��Ʒ���������Ϣ����Ƭ��
	{
		"broker_address": "YOUR_PRODUCT_ID.iotcloud.tencentdevices.com",
		"broker_port": 1883,
		"client_id": "YOUR_CLIENT_ID",
		"username": "YOUR_CLIENT_ID;YOUR_SDK_APPID;RANDOM;TIMESTAMP",
		"password": "YOUR_HMAC_PASSWORD;hmacsha256"  
	}
*/
/**
  * @Brief	��������JSON������
  * @Param1	None
  * @Retval	mqtt_info:4G�����Ĳ�������MQTT_Config����
  * @Note		jsonString��Ҫ�ٴӴ���2������������
**/
uint8_t Parse_ConnectJson(const char *jsonString, MQTT_Config *mqtt_info)
{
	// ����JSON�ַ���  
	json_t *root;  
	json_error_t error;  
	root = json_loads(jsonString, 0, &error);  
	if (!root) {  
			fprintf(stderr, "Error parsing JSON: %s\r\n", error.text);  
			return 1;  
	}  
	// ���JSON�����Ƿ�Ϊ��Ч����  
	if (!json_is_object(root)) {  
			fprintf(stderr, "Error: JSON is not an object\r\n");  
			json_decref(root);  
			return 1;  
	}  
	// broker_address  
	json_t *broker_address_value = json_object_get(root, "broker_address");  
	if (json_is_string(broker_address_value)) {  
	strcpy(mqtt_info->broker_address, json_string_value(broker_address_value));
	} else {  
			printf("broker_address field is not a string\r\n");  
	}  
	// ��ȡ����ӡbroker_port�ֶ�  
	json_t *broker_port_value = json_object_get(root, "broker_port");  
	if (json_is_integer(broker_port_value)) {  
	mqtt_info->broker_port = json_integer_value(broker_port_value);
	} else {  
			printf("broker_port field is not an integer\r\n");  
	}  
	// ��ȡ����ӡclient_id�ֶ�  
	json_t *client_id_value = json_object_get(root, "client_id");  
	if (json_is_string(client_id_value)) {  
	strcpy(mqtt_info->client_id, json_string_value(client_id_value)); 
	} else {  
			printf("client_id field is not a string\r\n");  
	}  
	// ��ȡ����ӡusername�ֶ�  
	json_t *username_value = json_object_get(root, "username");  
	if (json_is_string(username_value)) {  
	strcpy(mqtt_info->username, json_string_value(username_value)); 
	} else {  
			printf("username field is not a string\r\n");  
	}  
	// ��ȡ����ӡpassword�ֶ�  
	json_t *password_value = json_object_get(root, "password");  
	if (json_is_string(password_value)) {  
	strcpy(mqtt_info->password, json_string_value(password_value)); 
	} else {  
			printf("password field is not a string\r\n");  
	}  
	// �ͷ�JSON����  
	json_decref(root);  
	return 0;  
}
/**
  * @Brief	��������JSON������
  * @Param1	None
  * @Retval	data:��������Control_Params����
						JSON_global_buffer:����JSONȫ�ֱ���
  * @Note		
**/
uint16_t  create_json_string(char *time, uint8_t queuenumber, char *WeightValue,
														char *PriceValue, char * SumValue, uint8_t KeyValue, uint8_t openstatus) 
{  
	memset(JSON_global_buffer, 0, sizeof(JSON_global_buffer));
  char product_id[32] = {0};
  char device_name[32] = {0};
  split_device_id(Info.MQTT_Info.client_id, product_id, device_name, 10); // ���� split_device_id ����
  uint16_t len = snprintf(JSON_global_buffer, JSON_BUFFER_SIZE,
      "{\r\n"
      "\t""\"method\":\"control\",\r\n"
      "\t""\"clientToken\":\"%s\",\r\n"
      "\t""\"params\":\r\n"
      "\t{\r\n"
      "\t\t\"time\":\"%s\",\r\n"
      "\t\t\"queuenumber\":%u,\r\n" // <--- �����ֶ�
      "\t\t\"WeightValue\":\"%s\",\r\n"
      "\t\t\"PriceValue\":\"%s\",\r\n"
      "\t\t\"SumValue\":\"%s\",\r\n"
      "\t\t\"KeyValue\":%u,\r\n"
      "\t\t\"openstatus\":%u,\r\n"
      "\t\t\"device_id\":%s\r\n"
      "\t}\r\n"
      "}", 
      Info.MQTT_Info.client_id, 
      time, 
      queuenumber, // <--- ������������
      WeightValue, 
      PriceValue, 
      SumValue, 
      KeyValue, 
      openstatus, 
      device_name);
  return len;
}
