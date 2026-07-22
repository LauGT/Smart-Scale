/******************************************************************************
  * @功能描述：	1.片内flash存储联网信息
								2.片内flash分区
								3.读取片内flash的联网信息
******************************************************************************/











//InfoCB Info_ReadChipFLASH(void)
//{	
//	InfoCB Info_tmp;
//	// 从Flash直接读
//// 读取MQTT_Info_Available标志
//	uint8_t *mqtt_avail_ptr = (uint8_t *)(INFO_FLASH_START + 48 + 32); // version偏移48，长度32
//	Info_tmp.MQTT_Info_Available = *(__IO uint32_t *)mqtt_avail_ptr;
//	printf("MQTT_Info_Available=%d\r\n", Info_tmp.MQTT_Info_Available);
//	// 如果MQTT信息可用，则读取MQTT配置
//	if(Info_tmp.MQTT_Info_Available)
//	{
//			// 计算MQTT_Info的起始地址
//			uint8_t *mqtt_info_ptr = (uint8_t *)(INFO_FLASH_START + 48 + 32 + 4); // 跳过version和MQTT_Info_Available
//			
//			// 读取broker
//			memcpy(Info_tmp.MQTT_Info.broker, mqtt_info_ptr, sizeof(Info_tmp.MQTT_Info.broker));
//			Info_tmp.MQTT_Info.broker[sizeof(Info_tmp.MQTT_Info.broker)-1] = '\0';
//			mqtt_info_ptr += sizeof(Info_tmp.MQTT_Info.broker);
//			
//			// 读取port (注意对齐问题)
//			Info_tmp.MQTT_Info.port = *(__IO uint16_t *)mqtt_info_ptr;
//			mqtt_info_ptr += 2;
//			
//			// 读取client_id
//			memcpy(Info_tmp.MQTT_Info.client_id, mqtt_info_ptr, sizeof(Info_tmp.MQTT_Info.client_id));
//			Info_tmp.MQTT_Info.client_id[sizeof(Info_tmp.MQTT_Info.client_id)-1] = '\0';
//			mqtt_info_ptr += sizeof(Info_tmp.MQTT_Info.client_id);
//			
//			// 读取username
//			memcpy(Info_tmp.MQTT_Info.username, mqtt_info_ptr, sizeof(Info_tmp.MQTT_Info.username));
//			Info_tmp.MQTT_Info.username[sizeof(Info_tmp.MQTT_Info.username)-1] = '\0';
//			mqtt_info_ptr += sizeof(Info_tmp.MQTT_Info.username);
//			
//			// 读取password
//			memcpy(Info_tmp.MQTT_Info.password, mqtt_info_ptr, sizeof(Info_tmp.MQTT_Info.password));
//			Info_tmp.MQTT_Info.password[sizeof(Info_tmp.MQTT_Info.password)-1] = '\0';
//			
//			printf("Broker: %s:%d\n", Info_tmp.MQTT_Info.broker, Info_tmp.MQTT_Info.port);
//			printf("Client ID: %s\n", Info_tmp.MQTT_Info.client_id);
//			printf("Username: %s\n", Info_tmp.MQTT_Info.username);
//			printf("Password: %s\n", Info_tmp.MQTT_Info.password);
//	}
//	else
//	{
//			printf("腾讯云信息未更新\r\n");
//	}
//}

