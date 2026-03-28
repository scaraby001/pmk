/**
  * @file   leds.h
  * @brief  Модуль управления светодиодами
  * 		Имена светодиодов назначаются пользователем и прописываются в init-функции
  * 		Вектор прерываний модуля должен вызываться в прерывании 1 раз в 1 мс
  */


/* Includes ------------------------------------------------------------------*/
#include "leds.h"


/* Defines -------------------------------------------------------------------*/

/**
 * Управление временными характеристиками свечения светодиодов. Время инкрементирования 10 мс
 */
#define LED_PWM_PERIOD				80
#define LED_PWM_HALF_PERIOD			(LED_PWM_PERIOD / 2)
#define LED_BLINK_PWM				(LED_PWM_PERIOD / 2)
#define LED_2X_BLINK_PWM			(LED_PWM_PERIOD / 4)


/* Functions -----------------------------------------------------------------*/

/**
 * @brief	Параметры подключения светодиодов
 * 			Параметры подключения и первоначального состояния прописываются вручную из файла main.h
 */
void MODULE_LEDS::init(void)
{
	connected_leds[GREEN1]		= {	GREEN1_GPIO_Port,	GREEN1_Pin,		GPIO_PIN_SET,	LED_OFF	};
	connected_leds[GREEN2]		= {	GREEN2_GPIO_Port,	GREEN2_Pin,		GPIO_PIN_SET,	LED_OFF	};
	connected_leds[YELLOW1]		= {	YELLOW1_GPIO_Port,	YELLOW1_Pin,	GPIO_PIN_SET,	LED_OFF	};
	connected_leds[YELLOW2]		= {	YELLOW2_GPIO_Port,	YELLOW2_Pin,	GPIO_PIN_SET,	LED_OFF	};
	connected_leds[RED1]		= {	RED1_GPIO_Port,		RED1_Pin,		GPIO_PIN_SET,	LED_OFF	};
	connected_leds[RED2]		= {	RED2_GPIO_Port,		RED2_Pin,		GPIO_PIN_SET,	LED_OFF	};
};

/**
 * @brief	Обработчик прерывания (1 мс)
 *			Контроль состояния светодиодов выполняется каждые 10 мс
 *			В зависимости от режима свечения светодиода определяется его состояние
 *			и выполняется включение или выключение
 */
void MODULE_LEDS::isr(void)
{
	if(++divider < 10) return; else divider = 0;
	
	if(++pwm > 99) pwm = 0;

	led_port_t * cur = connected_leds;			/*!<	Указатель на параметры первого светодиода	*/

	for(uint8_t i = 0; i < LEDS_QTY; i++)
	{
			switch(cur->mode)
			{
				case LED_OFF:
					state = static_cast<GPIO_PinState>(cur->is_on ^ 1);
					break;
		
				case LED_ON:
					state = cur->is_on;
					break;

				case LED_BLINK:
					if(pwm < LED_BLINK_PWM)		state = cur->is_on;		else	state = static_cast<GPIO_PinState>(cur->is_on ^ 1);
					break;

				case LED_2X_BLINK:
					if			(pwm < LED_2X_BLINK_PWM)							state = cur->is_on;
					else if		(pwm < LED_PWM_HALF_PERIOD)							state = static_cast<GPIO_PinState>(cur->is_on ^ 1);
					else if		(pwm < (LED_PWM_HALF_PERIOD + LED_2X_BLINK_PWM) )	state = cur->is_on;
					else															state = static_cast<GPIO_PinState>(cur->is_on ^ 1);
					break;
					
				default:
					break;
			}
			
		HAL_GPIO_WritePin(cur->port, cur->pin, state);				/*	Изменение состояния вывода контроллера	*/

		cur++;														/*	Адрес следующего по списку светодиода	*/
	}
}
