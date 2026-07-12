/**
  * @file   74ac138d.hpp
  * @brief  Управление микросхемой дешифратора
  *
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#pragma once


/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* Defines -------------------------------------------------------------------*/

/**
 * @brief 	Класс содержит тип данных, используемых для управления микросхемой
 * 			Методы получают указатель на конкретные имена портов, хранящиеся в ПЗУ
 */
class Ms_74ac138d{

public:

	/**
	 * Параметры аппаратных ресурсов, применяемых в классе
	 */
	struct config_t {
	    GPIO_TypeDef* const adr_0_port;
	    const uint16_t      adr_0_pin;
	    GPIO_TypeDef* const adr_1_port;
	    const uint16_t      adr_1_pin;
	    GPIO_TypeDef* const cs_port;
	    const uint16_t      cs_pin;
	};

	const config_t* config;

	static void cs_enable (uint8_t enable, const config_t* config);		/*	Управление CS							*/
	static void select (uint8_t row, const config_t* config);			/*	Назначение активного вывода (адрес)		*/

};

/* Variables -----------------------------------------------------------------*/


/* Functions -----------------------------------------------------------------*/

/**
 * @brief	Управление выводом CS
 * @param	enable	состояние входа микросхемы true/false
 * @param	config	указатель на параметры портов, покдлюченных к входам микросхемы
 */
inline void Ms_74ac138d::cs_enable(uint8_t enable, const config_t* config)
{
	if(enable)
	{
		HAL_GPIO_WritePin(config->cs_port, config->cs_pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(config->cs_port, config->cs_pin, GPIO_PIN_RESET);
	}
}

/**
 * Управление адресными входами
 * @param	row		номер выхода микросхемы дешифратора
 * @param	config	указатель на параметры портов, покдлюченных к входам микросхемы
 */
inline void Ms_74ac138d::select(uint8_t row, const config_t* config)
{
	row &= 0x03;				// Старшие разряды обнуляются

	switch(row)
	{
		case 0:
			HAL_GPIO_WritePin(config->adr_0_port, config->adr_0_pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(config->adr_1_port, config->adr_1_pin, GPIO_PIN_RESET);
			break;

		case 1:
			HAL_GPIO_WritePin(config->adr_0_port, config->adr_0_pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(config->adr_1_port, config->adr_1_pin, GPIO_PIN_RESET);
			break;

		case 2:
			HAL_GPIO_WritePin(config->adr_0_port, config->adr_0_pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(config->adr_1_port, config->adr_1_pin, GPIO_PIN_SET);
			break;

		case 3:
			HAL_GPIO_WritePin(config->adr_0_port, config->adr_0_pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(config->adr_1_port, config->adr_1_pin, GPIO_PIN_SET);
			break;
	}
}

