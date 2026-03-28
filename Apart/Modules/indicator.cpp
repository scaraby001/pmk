/**
  * @file   indicator.h
  * @brief  Четырёхразрядный семисегментный индикатор
  */

/* Includes ------------------------------------------------------------------*/
#include "indicator.h"
#include "74ac138d.h"
#include "74hc595d.h"
#include <stdbool.h>


/* Defines -------------------------------------------------------------------*/

#define BRIGHTNESS_VALUE_MAX	99


/* Variables -----------------------------------------------------------------*/


/* Functions -----------------------------------------------------------------*/
/**
 * @brief	Инициализация портов, подключенных к ножкам микросхем
 */
void MODULE_INDICATOR::init(void)
{
	decoder.ports.adr_0_port	= IC1_A_GPIO_Port;
	decoder.ports.adr_0_pin		= IC1_A_Pin;
	decoder.ports.adr_1_port	= IC1_B_GPIO_Port;
	decoder.ports.adr_1_pin		= IC1_B_Pin;
	decoder.ports.cs_port		= IC1_ENABLE_GPIO_Port;
	decoder.ports.cs_pin		= IC1_ENABLE_Pin;

	reg.ports.data_port			= IC2_DATA_GPIO_Port;
	reg.ports.data_pin			= IC2_DATA_Pin;
	reg.ports.clk_port			= IC2_CLK_GPIO_Port;
	reg.ports.clk_pin			= IC2_CLK_Pin;
	reg.ports.update_port		= IC2_UPDATE_GPIO_Port;
	reg.ports.update_pin		= IC2_UPDATE_Pin;

	// Инициализация буферов индикатора
	for(uint8_t i = DIGIT_0; i < DIGITS_QTY; i++)
	{
		buffer_char[i]		= ' ';
		buffer_points[i]	= false;
	}

	// Запуск ШИМ и прерываний таймера динамической индикации
	HAL_TIM_Base_Start_IT(INDICATOR_TIMER);
	HAL_TIM_PWM_Start_IT(INDICATOR_TIMER, INDICATOR_PWM_CHANNEL);
}

/**
 * @brief Обработка прерывания по окончанию импульса ШИМ таймера динамической индикации
 */
void MODULE_INDICATOR::isr_pulse(void)
{
	decoder.cs_enable(false, &decoder.ports);
}

/**
 * @brief Обработка прерывания по окончанию периода ШИМ таймера динамической индикации
 */
void MODULE_INDICATOR::isr_period(void)
{
	uint8_t byte;

	//  Глифы берутся либо из массива символов, либо непосредственно из буфера сегментов
	if(mode == ASCII_MODE)
	{
		byte = ~charToSegmDictionary[buffer_char[position]];	/*	Извлечение глифа из словаря ASCII кодов		*/
		
		// Десятичные точки
		byte ^=  buffer_points[position];						/*	Наложение десятичных точек на глифы			*/
	}
	else
	{
		byte = static_cast<uint8_t>(graphic_buffer>>(position * 8));	/* Извлечение 8 бит для соответствующего разряда индикатора		*/
	}


	reg.send_byte(byte, &reg.ports);			/*	Запись глифа или растра в регистр-защёлку	*/

	decoder.select(position, &decoder.ports);	/*	Выбор очередного разряда индиктора			*/
	decoder.cs_enable(true, &decoder.ports);	/*	Чип-селект дешифратора = активнен			*/

	if(++position == MODULE_INDICATOR::DIGITS_QTY) position = MODULE_INDICATOR::DIGIT_0;

}

/**
 * @brief Значение яркости свечения индикаторов
 * @param value яркость 0-99%
 */
void MODULE_INDICATOR::brightness_set(uint8_t value)
{
	if(value > BRIGHTNESS_VALUE_MAX) value = BRIGHTNESS_VALUE_MAX;
	__HAL_TIM_SET_COMPARE(INDICATOR_TIMER, INDICATOR_PWM_CHANNEL, value);
}

/**
 * @brief Запись кода символа ASCII в буфер индикатора
 * @param position разряд 0-3
 * @param code код символа ASCII
 */
void MODULE_INDICATOR::put_sign(uint8_t position, uint8_t code)
{
	if(position < MODULE_INDICATOR::DIGITS_QTY)
	{
		buffer_char[position] = code;
	}
}

/**
 * @brief Вкл./выкл. десятичной точки в выбранном разряде индикатора
 * @param position разряд 0-3
 * @param enable признак свечения true/false
 */
void MODULE_INDICATOR::point_enable(uint8_t position, uint8_t enable)
{
	if(position < MODULE_INDICATOR::DIGITS_QTY)
	{
		buffer_points[position] = enable ? true : false;
	}	
}

/**
 * @brief Сдвиг содержимого буфера кодов символов ASCII влево на один разряд
 */
void MODULE_INDICATOR::shift(void)
{
	for(uint8_t i = MODULE_INDICATOR::DIGITS_QTY - 1; i; i--)
	{
		buffer_char[i] = buffer_char[i - 1];
	}
	buffer_char[0] = ' ';
}

/**
 * @brief Отправка текстовой строки в кодировке ASCII на индикатор
 * @param указатель на текстовую строку
 */
void MODULE_INDICATOR::send_text(const char * text)
{
	while(*text)
	{
		// Сдвиг индикатора на 1 символ влево
		for(uint8_t i = MODULE_INDICATOR::DIGITS_QTY-1; i; i--)
		{
			buffer_char[i] = buffer_char[i - 1];
		}
		buffer_char[0] = ' ';

		buffer_char[0] = static_cast<uint8_t>(*text);

		text++;
	}
}
