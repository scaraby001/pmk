/**
  * @file   task_power.сpp
  * @brief  Процесс управления питанием устройства
  *
  */

/* Includes ------------------------------------------------------------------*/
#include "pmk.h"


/* Defines -------------------------------------------------------------------*/

#define POWER_OFF_SENSITIVITY	1000U		/*!<	Чувствительность к нажатию кнопки вкл	*/


/* Functions ------------------------------------------------------------------*/
/**
 * 	@brief	Функция выполонения процесса
 */
void TASK_POWER::loop(void)
{
	switch(state)
	{
		case IDLE:
			break;

			
		case START:
		
			pmk.ms_time.start();			// Включение пользовательских прерываний 1 мс
			
			printf("\n\r\n\rSoftware and methodological complex started\n\r");

			pmk.indicator.brightness_set(100);

			pmk.indicator.send_text("slip");

			pmk.remote.timer_start();

//			arm.indicator->sign.put_sign(1, '2');
//			arm.indicator->sign.point_enable(1, true);

//			pmk.leds.set_mode(MODULE_LEDS::GREEN1, MODULE_LEDS::LED_2X_BLINK);
//			pmk.leds.set_mode(MODULE_LEDS::GREEN2, MODULE_LEDS::LED_BLINK);
//			pmk.leds.set_mode(MODULE_LEDS::YELLOW1, MODULE_LEDS::LED_ON);
//			pmk.leds.set_mode(MODULE_LEDS::YELLOW2, MODULE_LEDS::LED_OFF);
//			pmk.leds.set_mode(MODULE_LEDS::RED1, MODULE_LEDS::LED_BLINK);
//			pmk.leds.set_mode(MODULE_LEDS::RED2, MODULE_LEDS::LED_2X_BLINK);

//			printf("IIC RTC register = 0x%x\n\r", ds3231_read_register(0x0E));
//			arm.rtc->isr_set(true);
//			arm.rtc->time_set.seconds(15);
//			arm.rtc->time_set.minutes(22);
//			arm.rtc->time_set.hours(14);
//			arm.rtc->time_set.day(1);
//			arm.rtc->time_set.date(22);
//			arm.rtc->time_set.month(9);
//			arm.rtc->time_set.year(2025);

//			arm.sound->volume.set(SOUND_LEVEL_HIGH);
//			arm.sound->play(SOUND_CASA_INTRO_1);
//			arm.sound->play(SOUND_CASA_INTRO_1);
//			arm.sound->play(SOUND_CASA_INTRO_2);

//			temp = pmk.adc.median(HADC_1, ADC_CHANNEL_TEMP_1, 1);
//
//			pmk.indicator.put_sign(0, temp % 10 + 0x30);
//			temp /= 10;
//			pmk.indicator.put_sign(1, temp % 10 + 0x30);
//			temp /= 10;
//			pmk.indicator.put_sign(2, temp % 10 + 0x30);
//			temp /= 10;
//			pmk.indicator.put_sign(3, temp % 10 + 0x30);
			
//			task->timer = HAL_GetTick() + 500;
//			task->point_state = 0;

			state = SLEEP;
			break;


		case SLEEP:

			if(pmk.keyboard.get_is_pressed() || pmk.keyboard.get_is_holded()  ||
					pmk.remote.is_press)
			{
				if(HAL_GetTick() > timer)
				{
					if( (pmk.keyboard.get_code() == MODULE_KEYBOARD::KEY_B1_STAR ) ||
							pmk.remote.get_key(pmk.remote.batch) == MODULE_IR_RECEIVER::KEY_CODE_PLAY_PAUSE)
					{
						pmk.sound.play(MODULE_SOUND::POWER_ON);
						pmk.indicator.send_text("  on");

						pmk.tasks.keyboard.start();

						if(pmk.rtc.get_is_rtc_ok()) pmk.tasks.clock.start();	/* Запуск только в случае, если часы есть на плате	*/

						pmk.keyboard.clear_is_pressed();
						pmk.keyboard.clear_is_holded();

						timer = HAL_GetTick() + POWER_OFF_SENSITIVITY;		/*	Пауза обработки выключения, так как пульт шлёт много-много нажатий подряд	*/

						state = PROCEED;
					}
				}

				pmk.remote.is_press = false;
			}
			break;

		case PROCEED:
		
			if(pmk.remote.is_press)
			{
				if(HAL_GetTick() > timer)
				{
					if(pmk.remote.get_key(pmk.remote.batch) == MODULE_IR_RECEIVER::KEY_CODE_PLAY_PAUSE)
					{
						sleep();
					}
					else
					{
						pmk.sound.play(MODULE_SOUND::BEEP);
					}
				}

				pmk.remote.is_press = false;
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

/**
 * 	@brief	Функция перевода устройства в спящий режим
 */
void TASK_POWER::sleep(void)
{
	pmk.sound.play(MODULE_SOUND::POWER_OFF);
	pmk.indicator.point_enable(2, false);
	pmk.indicator.send_text("slip");

	tasks_stop();

	timer = HAL_GetTick() + POWER_OFF_SENSITIVITY;		/*	Пауза обработки выключения, так как пульт шлёт много-много нажатий подряд	*/
	pmk.tasks.power.set_state(SLEEP);
}
