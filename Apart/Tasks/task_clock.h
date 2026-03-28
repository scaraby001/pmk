/**
  * @file   task_clock.h
  * @brief  Процесс отображения часов и календаря
  *
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __TASK_CLOCK_H_
#define __TASK_CLOCK_H_


/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

class TASK_CLOCK{

public:

	/**
	  * Состояния процесса
	  */
	typedef enum{
		IDLE,
		START,

		HOURS,
		DATE,
		DAY,
		YEAR,

		STOP = 255
	}state_t;

	uint8_t get_state(void) { return state; }
	void set_state(state_t st)	{ state = st; }

	void start(void) { state = START; };						/*	Запуск процесса					*/
	void stop(void) { state = STOP; };							/*	Остановка процесса				*/
	uint8_t is_stopped(void) { return (state == IDLE); };		/*	Остановлен ли процесс?			*/
	uint8_t is_running(void) { return (state != IDLE); };		/*	Запущен ли процесс				*/

	void loop(void);

	TASK_CLOCK() : state(IDLE)
		{}

private:

	state_t state;						/*!<	Состояние процесса		*/

	uint32_t timer;						/*!< Универсальный общий таймер пребывания процесса в состоянии		*/
	uint32_t timer_point;				/*!< Таймер для отображения мигающих секунд на часах				*/
	uint8_t point_state;				/*!< Состояние точки отображения секунд (светится/не светится)		*/
	uint8_t visible_seconds;			/*!< Секунды на индикаторе. Признак необходимости обновления		*/
	char buffer[8];						/*!< Буфер изображения на индикаторе (ASCII)						*/
};

#endif /* __TASK_CLOCK_H_ */
