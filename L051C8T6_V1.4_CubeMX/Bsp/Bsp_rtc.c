#include "Bsp_rtc.h"

RTC_TimeTypeDef Now_Time;//定义时间全局变量
RTC_DateTypeDef Now_Date;//定义日期全局变量

/**
  * @Brief	获取系统时间
  * @Param1	None
  * @Retval	None
  * @Note		获得系统时间需要调用此函数，然后取全局变量Now_Time，Now_Date
**/
void RTC_GetSysTime(void)
{
	HAL_RTC_GetTime(&hrtc,&Now_Time,RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc,&Now_Date,RTC_FORMAT_BIN);
	
}
/**
  * @Brief	设置RTC时间
  * @Param1	Time：时间
						Date：日期
  * @Retval	None
  * @Note		此函数只是底层调用，调制系统时间在App_4g.c中
**/
void RTC_SetTime(RTC_TimeTypeDef Time, RTC_DateTypeDef Date)
{
	// 设置 RTC 时间
  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef sDate = {0};
  // 配置时间
  sTime.Hours = Time.Hours;
  sTime.Minutes = Time.Minutes;
  sTime.Seconds = Time.Seconds;
  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
	HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
  // 配置日期
  sDate.Year = Date.Year - 2000;  // RTC 年份是 2000 为基础的偏移
  sDate.Month = Date.Month;
  sDate.Date = Date.Date;
  sDate.WeekDay = RTC_WEEKDAY_MONDAY;  // 可忽略或计算实际星期
	HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
}
