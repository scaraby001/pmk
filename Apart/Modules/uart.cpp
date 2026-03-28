/**
  * @file   uart.cpp
  * @brief  Модуль передачи данных в UART-USB
  */

/* Includes ------------------------------------------------------------------*/
#include "uart.h"

/* Defines -------------------------------------------------------------------*/
#define __CUBEIDE__
#define UART_SEND_MESSAGE_DELAY	5000

/* Variables -----------------------------------------------------------------*/
/**
  * @brief Здесть назначается порт UART
  */
extern UART_HandleTypeDef	huart2;
#define MESSAGES_UART		&huart2

/* Functions -----------------------------------------------------------------*/
extern "C" {

    /**
      * @brief  Перенаправление printf() в UART
      */
    #ifdef __CUBEIDE__

    #define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
	PUTCHAR_PROTOTYPE
	{
	  HAL_UART_Transmit(MESSAGES_UART, (uint8_t *)&ch, 1, UART_SEND_MESSAGE_DELAY);
	  return ch;
	}

	#else

	#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
	/**
	 * @brief Retargets the C library printf function to the UART.
	 * @param ch Character to output
	 * @param f File pointer (ignored)
	 * @retval Character written
	 */
	int fputc(int ch, FILE *f) {
		// Transmit the character via UART. The timeout (e.g., 100ms) can be adjusted.
		HAL_UART_Transmit(MESSAGES_UART, (uint8_t *)&ch, 1, 100);
		return ch;
	}

    #endif
}

/**
	* @btief Вывод массива в UART. Sector используется для расчёта отображаемого адреса (LBA = 512 байт)
	* @param sector адрес сектора в формате LBA 512 байт
	* @param data_array массив, в котором хранятся выводимые данные
	*/
void MODULE_UART::send_sector(uint32_t sector, uint8_t * data_array)
{
	uint32_t addr = sector * 512;									// Адрес

	printf("\n\r");

	for(uint8_t i=0; i<32; i++)
	{
		// Вывод значения адреса
		printf("%04X%04X: ", static_cast<uint16_t>(addr>>16), static_cast<uint16_t>(addr & 0xFFFFU));
		addr += 16;
		
		// Вывод значений байт в 16-ричном виде
		for(uint8_t j=0; j<16; j++)
		{
			printf("%02X", *(data_array + i*16 + j));
			if(j==7) printf(" | ");
			else printf(" ");
		}
		printf("| ");

		// Вывод символов ASCII
		for(uint8_t j=0; j<16; j++)
		{
			if (*(data_array + i*16 + j) < 0x20) printf(".");
			else printf("%c", (char) *(data_array + i*16 + j));
		}
		
		printf("\n\r");
	}
}
