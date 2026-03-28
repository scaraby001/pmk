/**
  * @file   task_keyboard.h
  * @brief  Процесс обработки нажатий на кнопки
  *
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __TASK_KEYBOARD_H_
#define __TASK_KEYBOARD_H_


/* Includes ------------------------------------------------------------------*/
#include <stdint.h>


/* Defines -------------------------------------------------------------------*/

class TASK_KEYBOARD{

public:

	/**
	  * Состояния процесса
	  */
	typedef enum{
		IDLE,
		START,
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

	TASK_KEYBOARD() : state(IDLE)
		{}

private:

	state_t state;						/*!<	Состояние процесса		*/

	uint32_t user_inactivity_timing;	/*!< Временная метка начала бейздействия пользователя			*/
};

#endif /* __TASK_KEYBOARD_H_ */
