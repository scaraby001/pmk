/**
  * @file   indicator.h
  * @brief  Четырёхразрядный семисегментный индикатор
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __INDICATOR_H_
#define __INDICATOR_H_


/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "74ac138d.h"
#include "74hc595d.h"


/* Variables -----------------------------------------------------------------*/

/**
  * @brief	Здесь назначается таймер динамической индикации
  * 		Частота таймера после предделителя 40 кГц
  * 		Период ШИМ (ARR) 0-99. Частота обновления всего индикатора - 100 Гц
  * 		Два вектора прерываний: окончание импульса - яркость свечения индикатора,
  * 		окончание периода - циклический выбор разряда индикатора
  */
extern TIM_HandleTypeDef 		htim10;					/*!< Структура таймера динамической индикации					*/
#define INDICATOR_TIMER			&htim10					/*!< Адрес структуры таймера динамической индикации				*/
#define INDICATOR_PWM_CHANNEL	TIM_CHANNEL_1			/*!< Канал ШИМ таймера динамической индикации					*/


/* Defines -------------------------------------------------------------------*/

class MODULE_INDICATOR{

public:

	MS_74AC138D decoder;		/*!<	Микросхема дешифратора-селектора разряда индикатора	*/
	MS_74HC595D reg;			/*!<	Регистр-защёлка шины данных индикатора				*/

	/**
	 * @ brief	Режим работы индикатора
	 */
	typedef enum{
		ASCII_MODE,				/*!<	Режим записи в специальный буфер ASCII кодов		*/
		LL_MODE,				/*!<	Режим побитного доступа к светодиодам индикатора	*/
	}mode_t;

	/**
	 * @ brief Порядковые номера разрядов индикатора от младшего к старшему
	 */
	typedef enum{
		DIGIT_0,
		DIGIT_1,
		DIGIT_2,
		DIGIT_3,

		DIGITS_QTY,
	}digits_t;

	TIM_HandleTypeDef *	htim;				/*!< Указатель на параметры таймера динамической индикации				*/

	void init(void);						/*	Инициализация портов, подключенных к микросхемам					*/

	void isr_pulse (void);					/*!< Обработчик прерывания окончания импульса ШИМ таймера				*/
	void isr_period (void);					/*!< Обработчик прерывания окончания периода ШИМ таймера				*/

	void brightness_set (uint8_t value);	/*!< Значения Кз яркости свечения индикатора 0-99%						*/

	void mode_set(mode_t md) { mode = md; };						/* Выбор режима ASCII/LL						*/
	void put_raster(uint32_t graph) {graphic_buffer = graph; };	/* Запись непосредственно в сегменты			*/

	void put_sign(uint8_t position, uint8_t code);			/*!	Вывод символа в кодировке ASCII на индикатор		*/
	void point_enable(uint8_t position, uint8_t enable);	/*!	Вкл./выкл. десятичной точки на индикаторе			*/
	void shift(void);										/*!	Сдвиг содержимого буфера влево на 1 символ
																с вводом пробела в младший разряд					*/

	void send_text(const char * text);			/*!< Отправка текстовой строки на индикатор							*/

	MODULE_INDICATOR() : htim(INDICATOR_TIMER), mode(ASCII_MODE), graphic_buffer(0xFFFFFFFFU), position(DIGIT_0)
		{}

private:

	mode_t mode;							/*!< Вкл./выкл. буфера кодов символов											*/
	uint32_t graphic_buffer;				/*!< Низкоуровневое состояние индикатора: 4 байта, проецируемые на сегменты		*/
	uint8_t position;						/*!< Номер разряда, который светится в данный момент							*/
	uint8_t buffer_char[DIGITS_QTY];		/*!< Буфер сегментов индикатора. Сюда загружаются глифы							*/
	uint8_t buffer_points[DIGITS_QTY];		/*!< Буфер состояния десятичных точек											*/
};


/**
 *  Глифы символов семисегментного индикатора (ASCII)
 */
const uint8_t charToSegmDictionary[256] = {

	[0x00U] = 0x00U,
	[0x01U] = 0x00U,
	[0x02U] = 0x00U,
	[0x03U] = 0x00U,
	[0x04U] = 0x00U,
	[0x05U] = 0x00U,
	[0x06U] = 0x00U,
	[0x07U] = 0x00U,
	[0x08U] = 0x00U,
	[0x09U] = 0x00U,
	[0x0AU] = 0x00U,
	[0x0BU] = 0x00U,
	[0x0CU] = 0x00U,
	[0x0DU] = 0x00U,
	[0x0EU] = 0x00U,
	[0x0FU] = 0x00U,
	[0x10U] = 0x00U,
	[0x11U] = 0x00U,
	[0x12U] = 0x00U,
	[0x13U] = 0x00U,
	[0x14U] = 0x00U,
	[0x15U] = 0x00U,
	[0x16U] = 0x00U,
	[0x17U] = 0x00U,
	[0x18U] = 0x00U,
	[0x19U] = 0x00U,
	[0x1AU] = 0x00U,
	[0x1BU] = 0x00U,
	[0x1CU] = 0x00U,
	[0x1DU] = 0x00U,
	[0x1EU] = 0x00U,
	[0x1FU] = 0x00U,

	[' '] = 0x00U,
	[0x21U] = 0x00U,
	[0x22U] = 0x00U,
	[0x23U] = 0x00U,
	[0x24U] = 0x00U,
	[0x25U] = 0x00U,
	[0x26U] = 0x00U,
	[0x27U] = 0x00U,
	[0x28U] = 0x00U,
	[0x29U] = 0x00U,
	[0x2AU] = 0x00U,
	[0x2BU] = 0x00U,
	[0x2CU] = 0x00U,
	['-'] = 0x02U,
	[0x2EU] = 0x00U,
	[0x2FU] = 0x00U,

	['0'] = 0xFCU,
	['1'] = 0x60U,
	['2'] = 0xDAU,
	['3'] = 0xF2U,
	['4'] = 0x66U,
	['5'] = 0xB6U,
	['6'] = 0xBEU,
	['7'] = 0xE0U,
	['8'] = 0xFEU,
	['9'] = 0xF6U,
	[0x3AU] = 0x00U,
	[0x3BU] = 0x00U,
	[0x3CU] = 0x00U,
	[0x3DU] = 0x00U,
	[0x3EU] = 0x00U,
	[0x3FU] = 0x00U,

	[0x40U] = 0x00U,
	[0x41U] = 0x00U,
	[0x42U] = 0x00U,
	[0x43U] = 0x00U,
	[0x44U] = 0x00U,
	[0x45U] = 0x00U,
	[0x46U] = 0x00U,
	[0x47U] = 0x00U,
	[0x48U] = 0x00U,
	[0x49U] = 0x00U,
	[0x4AU] = 0x00U,
	[0x4BU] = 0x00U,
	[0x4CU] = 0x00U,
	[0x4DU] = 0x00U,
	[0x4EU] = 0x00U,
	[0x4FU] = 0x00U,
	[0x50U] = 0x00U,
	[0x51U] = 0x00U,
	[0x52U] = 0x00U,
	[0x53U] = 0x00U,
	[0x54U] = 0x00U,
	[0x55U] = 0x00U,
	[0x56U] = 0x00U,
	[0x57U] = 0x00U,
	[0x58U] = 0x00U,
	[0x59U] = 0x00U,
	[0x5AU] = 0x00U,
	[0x5BU] = 0x00U,
	[0x5CU] = 0x00U,
	[0x5DU] = 0x00U,
	[0x5EU] = 0x00U,
	[0x5FU] = 0x00U,

	[0x60U] = 0x00U,
	['a'] = 0xEE,
	['b'] = 0x3E,
	['c'] = 0x9C,
	['d'] = 0x7A,
	['e'] = 0x9E,
	['f'] = 0x8E,
	['g'] = 0xBE,
	['h'] = 0x6E,
	['i'] = 0x0C,
	['j'] = 0x70,
	[0x6BU] = 0x00U,
	['l'] = 0x1C,
	[0x6DU] = 0x00U,
	['n'] = 0x2A,
	['o'] = 0x3A,
	['p'] = 0xCE,
	['q'] = 0xE6,
	['r'] = 0x0A,
	['s'] = 0xB6,
	['t'] = 0x1E,
	['u'] = 0x7C,
	[0x76U] = 0x00U,
	[0x77U] = 0x00U,
	[0x78U] = 0x00U,
	['y'] = 0x76,
	['z'] = 0xDA,
	[0x7BU] = 0x00U,
	[0x7CU] = 0x00U,
	[0x7DU] = 0x00U,
	['~'] = 0xC6,				/*!<	Градус цельсия		*/
	[0x7FU] = 0x00U,

};

#endif /* __INDICATOR_H_ */
