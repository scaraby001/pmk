/**
  * @file   uart.h
  * @brief  Модуль передачи данных в UART-USB
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __UART_H_
#define __UART_H_


/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include "main.h"


/* Variables -----------------------------------------------------------------*/


/* Defines -------------------------------------------------------------------*/

/**
  * @brief Модуль передачи данных в UART-USB
  */
class MODULE_UART{
	
public:

	void send_sector(uint32_t sector, uint8_t * data_array);
		
private:

};

#endif /* __UART_H_ */
