#ifndef _BSP_RTC_H
#define _BSP_RTC_H
#include "main.h"
#include "rtc.h"

extern RTC_TimeTypeDef Now_Time;
extern RTC_DateTypeDef Now_Date;


void RTC_GetSysTime(void);
void RTC_SetTime(RTC_TimeTypeDef Time, RTC_DateTypeDef Date);
#endif
