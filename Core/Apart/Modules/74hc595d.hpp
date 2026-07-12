/**
  * @file   74hc595d.hpp
  * @brief  Управление микросхемой сдвигового регистра
  *
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#pragma once


/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* Defines -------------------------------------------------------------------*/

class Ms_74hc595d{

public:

	/**
	 * Параметры аппаратных ресурсов, применяемых в классе
	 */
	struct config_t {

		GPIO_TypeDef *	const data_port;					/*	Порт A,B,C...	*/
		const uint16_t		data_pin;						/*	Номер порта		*/
		GPIO_TypeDef *	const clk_port;
		const uint16_t		clk_pin;
		GPIO_TypeDef *	const update_port;
		const uint16_t		update_pin;

	};

	const config_t* config;

	static void send_byte(uint8_t byte, const config_t* config);
};

/* Variables -----------------------------------------------------------------*/


/* Functions -----------------------------------------------------------------*/
/**
 * @brief	Управление выводом CS
 * @param	byte	данные, записываемые в регистр
 * @param	config	указатель на параметры портов, покдлюченных к входам микросхемы
 */
inline void Ms_74hc595d::send_byte(uint8_t byte, const config_t* config)
{
	GPIO_PinState state;			// Временная переменная для формирования состояния входа данных микросхемы

	// Запись байта в регистр
	for(uint32_t i=0; i<8; i++)
	{
		// Формирование сигнала на входе данных микросхемы, в зависимости от значения в передаваемом байте данных
		state = (GPIO_PinState)(byte & 0x01);
		HAL_GPIO_WritePin(config->data_port, config->data_pin, state);

		// Формирование сигнала на входе CLOCK микросхемы
		HAL_GPIO_WritePin(config->clk_port, config->clk_pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(config->clk_port, config->clk_pin, GPIO_PIN_RESET);

		byte = byte>>1;		// Следующий бит в передаваемом байте данных
	}

	// Выдача содержимого регистра на шину данных индикатора
	HAL_GPIO_WritePin(config->update_port, config->update_pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(config->update_port, config->update_pin, GPIO_PIN_RESET);
}
