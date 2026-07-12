/**
  * @file   indicator.h
  * @brief  Четырёхразрядный семисегментный индикатор
  *
  * 		Здесь назначается таймер динамической индикации
  * 		Частота таймера после предделителя 40 кГц
  * 		Период ШИМ (ARR) 0-99. Частота обновления всего индикатора - 100 Гц
  * 		Два вектора прерываний: окончание импульса - яркость свечения индикатора,
  * 		окончание периода - циклический выбор разряда индикатора
  */


/* Includes ------------------------------------------------------------------*/
#include <indicator.hpp>
#include <stdbool.h>


/* Defines -------------------------------------------------------------------*/

#define BRIGHTNESS_VALUE_MAX	99

/* Variables -----------------------------------------------------------------*/
/**
 * @brief Определение аппаратных ресурсов модуля индикации
 */
extern TIM_HandleTypeDef 		htim10;					/*!< Структура таймера динамической индикации					*/

const Drv_Indicator::config_t Drv_Indicator::config = {

	.decoder = {
        .adr_0_port = IC1_A_GPIO_Port,
        .adr_0_pin  = IC1_A_Pin,
        .adr_1_port = IC1_B_GPIO_Port,
        .adr_1_pin  = IC1_B_Pin,
        .cs_port    = IC1_ENABLE_GPIO_Port,
        .cs_pin     = IC1_ENABLE_Pin
	},

	.latch = {
        .data_port   = IC2_DATA_GPIO_Port,
        .data_pin    = IC2_DATA_Pin,
        .clk_port    = IC2_CLK_GPIO_Port,
        .clk_pin     = IC2_CLK_Pin,
        .update_port = IC2_UPDATE_GPIO_Port,
        .update_pin  = IC2_UPDATE_Pin
    },

	.htim    = &htim10,								/*	Переменная таймера HAL		*/
    .channel = TIM_CHANNEL_1						/*	Канал таймера				*/
};

/* Functions -----------------------------------------------------------------*/
/**
 * @brief	Инициализация портов, подключенных к ножкам микросхем
 */
void Drv_Indicator::init(void)
{
	// Инициализация буферов индикатора
	for(uint8_t i = Digits_t::Digit_0; i < Digits_t::Digits_Qty; i++)
	{
		buffer_char[i]		= ' ';
		buffer_points[i]	= false;
	}

	// Запуск ШИМ и прерываний таймера динамической индикации
	HAL_TIM_Base_Start_IT(config.htim);
	HAL_TIM_PWM_Start_IT(config.htim, config.channel);
}

/**
 * @brief Обработка прерывания по окончанию импульса ШИМ таймера динамической индикации
 */
void Drv_Indicator::isr_pulse(void)
{
	Decoder::cs_enable(false, &config.decoder);
}

/**
 * @brief Обработка прерывания по окончанию периода ШИМ таймера динамической индикации
 */
void Drv_Indicator::isr_period(void)
{
	uint8_t byte;

	//  Глифы берутся либо из массива символов, либо непосредственно из буфера сегментов
	if(mode == Mode_t::Ascii_Mode)
	{
		byte = ~charToSegmDictionary[buffer_char[position]];	/*	Извлечение глифа из словаря ASCII кодов		*/
		
		// Десятичные точки
		byte ^=  buffer_points[position];						/*	Наложение десятичных точек на глифы			*/
	}
	else
	{
		byte = static_cast<uint8_t>(graphic_buffer>>(position * 8));	/* Извлечение 8 бит для соответствующего разряда индикатора		*/
	}


	Latch::send_byte(byte, &config.latch);			/*	Запись глифа или растра в регистр-защёлку	*/

	Decoder::select(position, &config.decoder);	/*	Выбор очередного разряда индиктора			*/
	Decoder::cs_enable(true, &config.decoder);	/*	Чип-селект дешифратора = активнен			*/

	position = static_cast<Digits_t>(position + 1);
	if(position == Digits_t::Digits_Qty) position = Digits_t::Digit_0;

}

/**
 * @brief Значение яркости свечения индикаторов
 * @param value яркость 0-99%
 */
void Drv_Indicator::brightness_set(uint8_t value)
{
	if(value > BRIGHTNESS_VALUE_MAX) value = BRIGHTNESS_VALUE_MAX;
	__HAL_TIM_SET_COMPARE(config.htim, config.channel, value);
}

/**
 * @brief Запись кода символа ASCII в буфер индикатора
 * @param position разряд 0-3
 * @param code код символа ASCII
 */
void Drv_Indicator::put_sign(uint8_t position, uint8_t code)
{
	if(position < Digits_t::Digits_Qty)
	{
		buffer_char[position] = code;
	}
}

/**
 * @brief Вкл./выкл. десятичной точки в выбранном разряде индикатора
 * @param position разряд 0-3
 * @param enable признак свечения true/false
 */
void Drv_Indicator::point_enable(uint8_t position, uint8_t enable)
{
	if(position < Digits_t::Digits_Qty)
	{
		buffer_points[position] = enable ? true : false;
	}	
}

/**
 * @brief Сдвиг содержимого буфера кодов символов ASCII влево на один разряд
 */
void Drv_Indicator::shift(void)
{
	for(uint8_t i = Digits_t::Digits_Qty - 1; i; i--)
	{
		buffer_char[i] = buffer_char[i - 1];
	}
	buffer_char[0] = ' ';
}

/**
 * @brief Отправка текстовой строки в кодировке ASCII на индикатор
 * @param указатель на текстовую строку
 */
void Drv_Indicator::send_text(const char * text)
{
	while(*text)
	{
		// Сдвиг индикатора на 1 символ влево
		for(uint8_t i = Digits_t::Digits_Qty - 1; i; i--)
		{
			buffer_char[i] = buffer_char[i - 1];
		}
		buffer_char[0] = ' ';

		buffer_char[0] = static_cast<uint8_t>(*text);

		text++;
	}
}
