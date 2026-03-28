/**
  * @file	pmk.h
  * @brief	главный супервизор устройства включает в себя периферийные устройства
  * 		и процессы
  */
	
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PMK_H_
#define __PMK_H_


/* Includes ------------------------------------------------------------------*/

#include "main_cpp.h"		/*	Мост С - С++	*/

// Модули
#include "adc.h"
#include "ds3231m.h"
#include "indicator.h"
#include "ir_receiver.h"
#include "keyboard.h"
#include "leds.h"
#include "ms_time.h"
#include "sound.h"
#include "uart.h"

// Процессы
#include "task_clock.h"
#include "task_keyboard.h"
#include "task_power.h"



/* Defines -------------------------------------------------------------------*/

class PMK{

public:

	MODULE_ADC			adc;
	MODULE_INDICATOR	indicator;
	MODULE_IR_RECEIVER	remote;
	MODULE_KEYBOARD		keyboard;
	MODULE_LEDS			leds;
	MODULE_MS_TIME		ms_time;
	MODULE_DS3231M		rtc;
	MODULE_SOUND		sound;
	MODULE_UART			uart;


	struct{
		TASK_CLOCK		clock;
		TASK_POWER		power;
		TASK_KEYBOARD	keyboard;
	}tasks;
};

/* Variables -----------------------------------------------------------------*/

extern PMK pmk;


/* Functions ------------------------------------------------------------------*/


#endif /* __TASKS_H_ */
