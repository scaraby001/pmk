/**
  * @file   task_keyboard.cpp
  * @brief  Процесс обработки нажатий на кнопки
  *
  */

/* Includes ------------------------------------------------------------------*/
#include <device.hpp>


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
void Task_Keyboard::loop(void)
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
		
			if(arm.keyboard.get_is_pressed() || arm.keyboard.get_is_holded())
			{
				arm.sound.play(Drv_Sound::BEEP);
				user_inactivity_timing = HAL_GetTick() + USER_INACTIVITY_TIME;

				switch(arm.keyboard.get_code())
				{
					case Drv_Keyboard::KEY_S0_0:
						arm.indicator.shift();
						arm.indicator.put_sign(0,'0');
						break;

					case Drv_Keyboard::KEY_S7_1:
						arm.indicator.shift();
						arm.indicator.put_sign(0,'1');
						break;

					case Drv_Keyboard::KEY_S8_2:
						arm.indicator.shift();
						arm.indicator.put_sign(0,'2');
						break;

					case Drv_Keyboard::KEY_S9_3:
						arm.indicator.shift();
						arm.indicator.put_sign(0,'3');
						break;

					case Drv_Keyboard::KEY_S4_4:
						arm.indicator.shift();
						arm.indicator.put_sign(0,'4');
						break;
						
					case Drv_Keyboard::KEY_S5_5:
						arm.indicator.put_sign(0,'5');
						break;

					case Drv_Keyboard::KEY_S6_6:
						arm.indicator.shift();
						arm.indicator.put_sign(0,'6');
						break;

					case Drv_Keyboard::KEY_S1_7:
						arm.indicator.shift();
						arm.indicator.put_sign(0,'7');
						break;

					case Drv_Keyboard::KEY_S2_8:
						arm.indicator.shift();
						arm.indicator.put_sign(0,'8');
						break;

					case Drv_Keyboard::KEY_S3_9:
						arm.indicator.shift();
						arm.indicator.put_sign(0,'9');
						break;
		
					case Drv_Keyboard::KEY_S12_HASH:
					
						arm.indicator.put_sign(0,' ');
						arm.indicator.put_sign(1,' ');
						arm.indicator.put_sign(2,' ');
						arm.indicator.put_sign(3,' ');
						break;

					case Drv_Keyboard::KEY_B1_STAR:

						tsm.power.sleep();
						break;

					default:
						break;
				}

				arm.keyboard.clear_is_pressed();
				arm.keyboard.clear_is_holded();
			}

			if(HAL_GetTick() > user_inactivity_timing)
			{
				tsm.power.sleep();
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
