/**
  * @file   leds.h
  * @brief  Модуль управления светодиодами
  * 		Имена светодиодов назначаются пользователем и прописываются
  * 		в функции инициализации
  * 		Вектор прерываний модуля должен вызываться в прерывании 1 раз в 1 мс
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __LEDS_H_
#define __LEDS_H_


/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* Defines -------------------------------------------------------------------*/

class MODULE_LEDS{

public:

	/**
	  * @brief Состояния светодиода (mode)
	  */
	typedef enum{
		LED_OFF,
		LED_ON,
		LED_BLINK,
		LED_2X_BLINK,
	}led_mode_t;

	/**
	  * @brief Порт, к которому подключен светодиод
	  */
	typedef struct{

		GPIO_TypeDef * port;			/*!<	Порт A,B,C...																	*/
		uint16_t pin;					/*!<	Номер порта																		*/
		GPIO_PinState is_on;			/*!<	Состояние порта, при котором светодиод светится (GPIO_PIN_SET / GPIO_PIN_RESET)	*/
		led_mode_t mode;				/*!<	Светится/не светится/мигает/мигает быстро										*/

	}led_port_t;

	/**
	  * @brief	Перечисление всех подключенных светодиодов.
	  * 		Параметры портов прописываются в init-функции
	  */
	typedef enum{
		GREEN1,
		GREEN2,
		YELLOW1,
		YELLOW2,
		RED1,
		RED2,

		LEDS_QTY,
	}connected_leds_t;
	
	led_port_t connected_leds[LEDS_QTY];

	void set_mode(connected_leds_t sel, led_mode_t md) { connected_leds[sel].mode = md; };			/*	Изменение состояния светодиода	*/

	void init(void);				/*!<	Инициализация портов, подключенных к светодиодам		*/
	void isr(void);					/*!<	Вектор обработки прерывания управления светодиодами		*/

	MODULE_LEDS() : divider(0), pwm(0), state(GPIO_PIN_RESET)
		{
			init();
		}

private:

	uint8_t divider;
	uint8_t pwm;
	GPIO_PinState state;
};


#endif /* __LEDS_H_ */
