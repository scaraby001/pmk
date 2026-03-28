/**
  * @file   task_keyboard.h
  * @brief  Процесс обработки нажатий на кнопки
  *
  */

/* Includes ------------------------------------------------------------------*/
#include "pmk.h"


/* Defines -------------------------------------------------------------------*/

#define USER_INACTIVITY_TIME	60000				/*!< Время бездействия пользователя, мс			*/


/**
 * 	@brief	Функция выполонения процесса
 * 			Для процессов функции унифицированы.
 * 			Каждый процесс содержит переменную state, которая рекурсивно обновляется при каждом выполнении
 * 			в зависимости от изменения состояния процесса
 * 			При входе в процесс, определяется адрес, по которому расположены параметры процесса
 * 			Благодаря тому, что каждый процесс имеет свой тип, обращение к локальным переменным или функциям
 * 			доступно через одинаковое имя указателя task->
 */
void TASK_KEYBOARD::loop(void)
{
	switch(state)
	{
		case IDLE:
			break;

			
		case START:

			user_inactivity_timing = HAL_GetTick() + USER_INACTIVITY_TIME;
		
			state = PROCEED;
			break;


		case PROCEED:
		
			if(pmk.keyboard.get_is_pressed() || pmk.keyboard.get_is_holded())
			{
				pmk.sound.play(MODULE_SOUND::BEEP);
				user_inactivity_timing = HAL_GetTick() + USER_INACTIVITY_TIME;

				switch(pmk.keyboard.get_code())
				{
					case MODULE_KEYBOARD::KEY_S0_0:
						pmk.indicator.shift();
						pmk.indicator.put_sign(0,'0');
						break;

					case MODULE_KEYBOARD::KEY_S7_1:
						pmk.indicator.shift();
						pmk.indicator.put_sign(0,'1');
						break;

					case MODULE_KEYBOARD::KEY_S8_2:
						pmk.indicator.shift();
						pmk.indicator.put_sign(0,'2');
						break;

					case MODULE_KEYBOARD::KEY_S9_3:
						pmk.indicator.shift();
						pmk.indicator.put_sign(0,'3');
						break;

					case MODULE_KEYBOARD::KEY_S4_4:
						pmk.indicator.shift();
						pmk.indicator.put_sign(0,'4');
						break;
						
					case MODULE_KEYBOARD::KEY_S5_5:
						pmk.indicator.put_sign(0,'5');
						break;

					case MODULE_KEYBOARD::KEY_S6_6:
						pmk.indicator.shift();
						pmk.indicator.put_sign(0,'6');
						break;

					case MODULE_KEYBOARD::KEY_S1_7:
						pmk.indicator.shift();
						pmk.indicator.put_sign(0,'7');
						break;

					case MODULE_KEYBOARD::KEY_S2_8:
						pmk.indicator.shift();
						pmk.indicator.put_sign(0,'8');
						break;

					case MODULE_KEYBOARD::KEY_S3_9:
						pmk.indicator.shift();
						pmk.indicator.put_sign(0,'9');
						break;
		
					case MODULE_KEYBOARD::KEY_S12_HASH:
					
						pmk.indicator.put_sign(0,' ');
						pmk.indicator.put_sign(1,' ');
						pmk.indicator.put_sign(2,' ');
						pmk.indicator.put_sign(3,' ');
						break;

					case MODULE_KEYBOARD::KEY_B1_STAR:

						pmk.tasks.power.sleep();
						break;

					default:
						break;
				}

				pmk.keyboard.clear_is_pressed();
				pmk.keyboard.clear_is_holded();
			}

			if(HAL_GetTick() > user_inactivity_timing)
			{
				pmk.tasks.power.sleep();
			}
			break;
			

		case STOP:
			state = IDLE;
			break;
	
		default:
			state = IDLE;
			break;
	}
}
