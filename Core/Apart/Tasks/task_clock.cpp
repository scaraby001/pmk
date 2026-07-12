/**
  * @file   task_clock.cpp
  * @brief  Процесс отображения часов и календаря
  *
  */

/* Includes ------------------------------------------------------------------*/

#include <device.hpp>


/* Defines -------------------------------------------------------------------*/

#define HOURS_AND_MINUTES_TIME		5000
#define DATE_TIME					5000
#define DAY_OF_WEEK_TIME			5000
#define YEAR_TIME					5000

#define SECONDS_ERROR_STATE			0xFF


/* Variables -----------------------------------------------------------------*/



/* Functions -----------------------------------------------------------------*/

/**
 * 	@brief	Функция выполонения процесса
 */
void Task_Clock::loop(void)
{
	switch(state)
	{
		case IDLE:
			break;

			
		case START:

			timer = HAL_GetTick() + HOURS_AND_MINUTES_TIME;
			timer_point = HAL_GetTick();
			visible_seconds = SECONDS_ERROR_STATE;						// Для синхронизации отображения информации на дисплее в соответстии режиму

			state = HOURS;
			break;


		case HOURS:

			if(visible_seconds != arm.rtc.time.seconds)
			{
				visible_seconds = arm.rtc.time.seconds;

				sprintf(buffer, "%02d%02d", arm.rtc.time.hours, arm.rtc.time.minutes);
				arm.indicator.send_text(buffer);
			}

			if(HAL_GetTick() > timer_point)
			{
				point_state ^= 0x01;
				timer_point = HAL_GetTick() + 500;
				arm.indicator.point_enable(2, point_state);
			}

			if(HAL_GetTick() > timer)
			{
				timer = HAL_GetTick() + DATE_TIME;
				arm.indicator.point_enable(2, false);
				visible_seconds = SECONDS_ERROR_STATE;
				state = DATE;
			}
			break;

			
		case DATE:

			if(visible_seconds != arm.rtc.time.seconds)
			{
				visible_seconds = arm.rtc.time.seconds;

				sprintf(buffer, "%02d%02d", arm.rtc.time.date, arm.rtc.time.month);
				arm.indicator.send_text(buffer);
			}


			if(HAL_GetTick() > timer)
			{
				timer = HAL_GetTick() + DAY_OF_WEEK_TIME;
				visible_seconds = SECONDS_ERROR_STATE;
				state = DAY;
			}
			break;


		case DAY:

			if(visible_seconds != arm.rtc.time.seconds)
			{
				visible_seconds = arm.rtc.time.seconds;

				sprintf(buffer, "  %02d", arm.rtc.time.day);
				arm.indicator.send_text(arm.rtc.time.day_name);
			}


			if(HAL_GetTick() > timer)
			{
				timer = HAL_GetTick() + YEAR_TIME;
				visible_seconds = SECONDS_ERROR_STATE;
				state = YEAR;
			}
			break;


		case YEAR:

			if(visible_seconds != arm.rtc.time.seconds)
			{
				visible_seconds = arm.rtc.time.seconds;

				sprintf(buffer, "%04d", arm.rtc.time.year);
				arm.indicator.send_text(buffer);
			}


			if(HAL_GetTick() > timer)
			{
				state = START;
			}
			break;

		case STOP:
			state = IDLE;
			break;
	
		default:
			state = IDLE;
			break;
	}
}
