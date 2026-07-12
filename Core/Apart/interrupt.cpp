/**
  * @file   interrupt.сpp
  * @brief  Модуль настройки обработчиков прерываний
  * 		Не нужно вносить изменения в файл stm32f4xx_it.c!
  * 		Все необходимые __weak функции находятся в этом файле
  */

/* Includes ------------------------------------------------------------------*/
#include <device.hpp>


/* Functions -----------------------------------------------------------------*/

/**
  * @brief  PWM Pulse finished callback in non-blocking mode
  * @param  htim TIM handle
  * @retval None
  */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
	if(htim == arm.indicator.config.htim)
	{
		arm.indicator.isr_pulse();
	}
}


/**
  * @brief  Period elapsed callback in non-blocking mode
  * @param  htim TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim == arm.ms_time.htim)
	{
		arm.leds.isr();
		arm.keyboard.isr();
		arm.sound.isr();
	}

	if(htim == arm.indicator.config.htim)
	{
		arm.indicator.isr_period();
	}

	if(htim == arm.remote.htim)
	{
		arm.remote.isr_period();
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
		arm.rtc.isr();
	}

	if(GPIO_Pin == IR_IN_Pin)
	{
		arm.remote.isr_ir_in();
	}
}
