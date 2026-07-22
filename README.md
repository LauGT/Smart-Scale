# Smart-Scale 智能电子秤

基于 STM32L051C8T6 的联网智能电子秤，通过 4G 模组接入云平台，支持称重数据上云、点阵按键交互、本地记录存储与网络校时。

## 硬件组成

- **MCU**：STM32L051C8T6
- **4G 模组**：E27-A（移远），AT 指令控制，MQTT 通信
- **SPI Flash**：W25Q64，存储称重记录
- **电子秤副机**：通过 LPUSART1 连接，4×6 点阵按键，自定义帧协议
- **RTC**：网络校时（AT+QLTS）

## 功能

- 称重数据（重量、单价、总价、按键、开关状态）采集与解析
- MQTT 双平台上云：腾讯云 IoT Explorer（物模型 property）+ 巴法云
- W25Q64 历史记录存储
- 4G 网络校时，RTC 同步

## 目录结构

```
Smart-Scale/
├── Docs/                       # 原理图及模组/芯片手册
└── L051C8T6_V1.4_CubeMX/       # STM32 CubeMX 工程
    ├── App/                    # 应用层（4G、Flash、串口协议、W25Q64）
    ├── Bsp/                    # 板级驱动（4G、MQTT、Flash、RTC、USART、W25Q64）
    ├── Core/                   # CubeMX 生成的核心代码
    ├── Drivers/                # STM32L0xx HAL / CMSIS
    └── MDK-ARM/                # Keil 工程
```

## 编译

使用 Keil MDK-ARM 打开 `L051C8T6_V1.4_CubeMX/MDK-ARM/L051C8T6_V1.4_CubeMX.uvprojx` 编译。依赖 jansson 库（JSON 解析，已在 RTE 中配置）。

## ⚠️ 云平台凭证配置

源码中的云平台连接凭证已脱敏为占位符，**请勿提交真实密钥**。运行时凭证由串口下发的 JSON 动态配置（见 `Bsp/Bsp_mqtt.c` 的 `Parse_ConnectJson`）。

需要修改默认值时，替换以下占位符：

| 位置 | 占位符 | 说明 |
|------|--------|------|
| `Bsp/Bsp_mqtt.c` 注释块 | `YOUR_PRODUCT_ID` | 腾讯云 ProductID |
| `Bsp/Bsp_mqtt.c` 注释块 | `YOUR_CLIENT_ID` | 腾讯云 ClientID / clientToken |
| `Bsp/Bsp_mqtt.c` 注释块 | `YOUR_SDK_APPID` 等 | 腾讯云 MQTT username 各字段 |
| `Bsp/Bsp_mqtt.c` 注释块 | `YOUR_HMAC_PASSWORD` | 腾讯云 HMAC-SHA256 签名密钥 |
| `Bsp/Bsp_4g.c` | `YOUR_BEMFA_PRIVATE_KEY` | 巴法云设备私钥 |

腾讯云 IoT MQTT 连接字段格式：

```json
{
  "broker_address": "PRODUCT_ID.iotcloud.tencentdevices.com",
  "broker_port": 1883,
  "client_id": "PRODUCT_ID + DeviceName",
  "username": "ClientID;SdkAppid;Random;Timestamp",
  "password": "HmacSHA256;hmacsha256"
}
```

## 备注

- 编译产物（hex/elf/o/map 等）及 Keil 用户级配置文件已通过 `.gitignore` 排除，clone 后需自行编译生成固件。
- 使用前请先用 `keilkill.bat` 清理旧的中间文件（需 Windows 环境）。
