/**
  * @file   interrupt.с
  * @brief  Модуль настройки обработчиков прерываний
  * 		Не нужно вносить изменения в файл stm32f4xx_it.c!
  * 		Все необходимые __weak функции находятся в этом файле
  */

/* Includes ------------------------------------------------------------------*/
#include "pmk.h"


/* Functions -----------------------------------------------------------------*/

/**
  * @brief  PWM Pulse finished callback in non-blocking mode
  * @param  htim TIM handle
  * @retval None
  */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
	if(htim == pmk.indicator.htim)
	{
		pmk.indicator.isr_pulse();
	}
}


/**
  * @brief  Period elapsed callback in non-blocking mode
  * @param  htim TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim == pmk.ms_time.htim)
	{
		pmk.leds.isr();
		pmk.keyboard.isr();
		pmk.sound.isr();
	}

	if(htim == pmk.indicator.htim)
	{
		pmk.indicator.isr_period();
	}

	if(htim == pmk.remote.htim)
	{
		pmk.remote.isr_period();
	}
}

/**
  * @brief  EXTI line detection callbacks.
  * @param  GPIO_Pin Specifies the pins connected EXTI line
  * @retval None
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == SQW_Pin)
	{
		pmk.rtc.isr();
	}

	if(GPIO_Pin == IR_IN_Pin)
	{
		pmk.remote.isr_ir_in();
	}
}
