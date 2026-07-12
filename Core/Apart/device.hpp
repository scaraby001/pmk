/**
  * @file	device.hpp
  * @brief	главный супервизор устройства включает в себя периферийные устройства
  * 		и процессы
  */
	
/* Define to prevent recursive inclusion -------------------------------------*/
#pragma once


/* Includes ------------------------------------------------------------------*/
#include <adc.hpp>
#include <ds3231m.hpp>
#include <indicator.hpp>
#include <ir_receiver.hpp>
#include <keyboard.hpp>
#include <leds.hpp>
#include <ms_time.hpp>
#include <sound.hpp>
#include <task_clock.hpp>
#include <task_keyboard.hpp>
#include <task_power.hpp>
#include <uart.hpp>
#include "main_cpp.h"		/*	Мост С - С++	*/


/* Defines -------------------------------------------------------------------*/


/**
 * @brief	Периферия контроллера собирается в форме полей класса
 */
class Peripheral_Armament {

public:

	Peripheral_Armament() =  default;		/* Конструктор	*/

	Drv_Adc			adc;
	Drv_Indicator	indicator;
	Drv_Ir_Receiver	remote;
	Drv_Keyboard	keyboard;
	Drv_Leds		leds;
	Drv_Ms_Time		ms_time;
	Drv_Ds3231m		rtc;
	Drv_Sound		sound;
	Drv_Uart		uart;

};

extern Peripheral_Armament arm;

/**
 * @brief	Потоки собираются в форме полей класса. Имеют одинаковый приоритет
 */
class Task_Supervisor_Manager {

public:

	Task_Supervisor_Manager() = default;	/* Конструктор	*/

	Task_Clock		clock;
	Task_Power		power;
	Task_Keyboard	keyboard;

};

extern Task_Supervisor_Manager tsm;


/* Variables -----------------------------------------------------------------*/


/* Functions ------------------------------------------------------------------*/

