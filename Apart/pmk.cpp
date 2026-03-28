/**
  * @file	pmk.cpp
  * @brief	Главный супервизор устройства включает в себя периферийные модули и процессы
  * 		В этом же файле находятся определения функций для *.c файлов
  */


/* Includes ------------------------------------------------------------------*/
#include "pmk.h"

/* Defines -------------------------------------------------------------------*/


/* Variables -----------------------------------------------------------------*/

PMK pmk;

/* Functions ------------------------------------------------------------------*/


/**
  * @brief Выполняется в main() один раз
  */
void tasks_start(void)
{
	pmk.indicator.init();
	pmk.keyboard.init();
	pmk.rtc.init();

	pmk.tasks.power.start();			/*	Запуск процесса управления питанием					*/
}

/**
  * @brief Выполняется в while(1) циклически
  */
void tasks_loop(void)
{
	pmk.tasks.clock.loop();
	pmk.tasks.keyboard.loop();
	pmk.tasks.power.loop();
}

/**
  * @brief Остановка необходимых процессов
  */
void tasks_stop(void)
{
	pmk.tasks.keyboard.stop();
	pmk.tasks.clock.stop();
}
