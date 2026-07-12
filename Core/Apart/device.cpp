/**
  * @file	device.cpp
  * @brief	Главный супервизор устройства включает в себя периферийные модули и процессы
  * 		В этом же файле находятся определения функций для *.c файлов
  */


/* Includes ------------------------------------------------------------------*/
#include <device.hpp>

/* Defines -------------------------------------------------------------------*/


/* Variables -----------------------------------------------------------------*/

Peripheral_Armament arm;
Task_Supervisor_Manager tsm;

/* Functions ------------------------------------------------------------------*/


/**
  * @brief Выполняется в main() один раз
  */
void tasks_start(void)
{
	arm.indicator.init();
	arm.keyboard.init();
	arm.rtc.init();

	tsm.power.start();			/*	Запуск процесса управления питанием					*/
}

/**
  * @brief Выполняется в while(1) циклически
  */
void tasks_loop(void)
{
	tsm.clock.loop();
	tsm.keyboard.loop();
	tsm.power.loop();
}

/**
  * @brief Остановка необходимых процессов
  */
void tasks_stop(void)
{
	tsm.keyboard.stop();
	tsm.clock.stop();
}
