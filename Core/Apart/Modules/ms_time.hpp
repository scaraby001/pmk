/**
  * @file   ms_time.hpp
  * @brief  Модуль генерации пользовательских прерываний 1 мс.
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#pragma once

/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* Variables -----------------------------------------------------------------*/
/**
  * @brief Здесь назначается таймер, ответственный за прерывания 1 мс
  */
extern TIM_HandleTypeDef 	htim11;
#define MS_TIMER			&htim11

/* Defines -------------------------------------------------------------------*/
/**
  * @brief Модуль миллисекундных прерываний
  */
class Drv_Ms_Time{
	
public:

	TIM_HandleTypeDef * htim;									/*!<  TIM Time Base Handle Structure pointer		*/	
	void start(void);											/*!<	Включение прерываний таймера				*/

	Drv_Ms_Time() : htim(MS_TIMER)
		{}

};
