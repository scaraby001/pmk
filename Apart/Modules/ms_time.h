/**
  * @file   ms_time.h
  * @brief  Модуль генерации пользовательских прерываний 1 мс.
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MS_TIME_H_
#define __MS_TIME_H_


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
class MODULE_MS_TIME{
	
public:

	TIM_HandleTypeDef * htim;									/*!<  TIM Time Base Handle Structure pointer		*/	
	void start(void);											/*!<	Включение прерываний таймера				*/

	MODULE_MS_TIME() : htim(MS_TIMER)
		{}

};

#endif /* __MS_TIME_H_ */
