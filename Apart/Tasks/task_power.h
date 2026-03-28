/**
  * @file   task_power.h
  * @brief  Процесс управления питанием устройства
  *
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __TASK_POWER_H_
#define __TASK_POWER_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>


/* Defines -------------------------------------------------------------------*/

class TASK_POWER{

public:

	/**
	  * Состояния процесса
	  */
	typedef enum{
		IDLE,
		START,
		SLEEP,
		PROCEED,
		STOP = 255
	}state_t;

	uint8_t get_state(void) { return state; }
	void set_state(state_t st)	{ state = st; }

	void start(void) { state = START; };						/*	Запуск процесса					*/
	void stop(void) { state = STOP; };							/*	Остановка процесса				*/
	uint8_t is_stopped(void) { return (state == IDLE); };		/*	Остановлен ли процесс?			*/
	uint8_t is_running(void) { return (state != IDLE); };		/*	Запущен ли процесс				*/

	void loop(void);
	void sleep(void);

	TASK_POWER() : state(IDLE), timer(0)
		{}

private:

	state_t state;				/*!<	Состояние процесса		*/
	
	uint16_t temp;
	uint32_t timer;				/*!<	Вспомогательный таймер						*/
	uint8_t point_state;		/*!<	Состояние десятичной точки на индикаторе	*/
};

#endif /* __TASK_POWER_H_ */

