/**
  * @file   uart.hpp
  * @brief  Модуль передачи данных в UART-USB
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#pragma once

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include "main.h"


/* Variables -----------------------------------------------------------------*/


/* Defines -------------------------------------------------------------------*/

/**
  * @brief Модуль передачи данных в UART-USB
  */
class Drv_Uart{
	
public:

	void send_sector(uint32_t sector, uint8_t * data_array);
		
private:

};
