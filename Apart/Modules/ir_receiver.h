/**
  * @file   ir_receiver.h
  * @brief  Модуль приёмника сигналов от инфракрасных пультов дистанционного управления
  *			Приёмник VS1838B
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __IR_RECEIVER_H_
#define __IR_RECEIVER_H_


/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <stdbool.h>
#include "main.h"


/* Variables -----------------------------------------------------------------*/
/**
 * @brief	Таймер в режиме генерации прерываний
 * 			Частота после предделителя 100000 Гц
 */
extern TIM_HandleTypeDef 	htim9;				/*!< Структура таймера подсчёта длительностей ИК приёмника	*/
#define IR_RECEIVER_HTIM	&htim9				/*!< Адрес структуры таймера								*/


/* Defines -------------------------------------------------------------------*/

class MODULE_IR_RECEIVER{

public:

	/**
	 * @brief	Логические коды кнопок пульта ДУ CarMP3 от Arduino
	 */
	typedef enum{
		KEY_CODE_0,
		KEY_CODE_1,
		KEY_CODE_2,
		KEY_CODE_3,
		KEY_CODE_4,
		KEY_CODE_5,
		KEY_CODE_6,
		KEY_CODE_7,
		KEY_CODE_8,
		KEY_CODE_9,
		KEY_CODE_CH_MINUS,
		KEY_CODE_CH,
		KEY_CODE_CH_PLUS,
		KEY_CODE_PREV,
		KEY_CODE_NEXT,
		KEY_CODE_PLAY_PAUSE,
		KEY_CODE_VOL_PLUS,
		KEY_CODE_VOL_MINUS,
		KEY_CODE_EQ,
		KEY_CODE_100_PLUS,
		KEY_CODE_100_MINUS,

		KEY_CODE_QTY,

		KEY_CODE_ERROR = 255,
	}key_code_t;

	volatile uint8_t is_press;				/*!< Признак корректного нажатия на одну из кнопок								*/
	volatile uint8_t is_hold;				/*!< Признак удержания кнопки на пульте											*/
	volatile uint32_t batch;				/*!< Код принятой пачки импульсов												*/

	uint8_t get_key(uint32_t batch);		/*!< Преобразование пачки в код нажатой кнопки									*/

	TIM_HandleTypeDef *	htim;				/*!< Указатель на параметры таймера подсчёта длительностей импульсов в пачке	*/
	void timer_start(void);					/*!< Включение прерываний таймера												*/
	void isr_period(void);					/*!< Обработчик прерывания окончания периода ШИМ таймера						*/

	void isr_ir_in(void);					/*!< Обработчик прерывания по входу ИК-приёмника								*/

	MODULE_IR_RECEIVER() : htim(IR_RECEIVER_HTIM)
		{}

private:

	/**
	 * @brief	Состояние процесса приёма пачки импульсов от пульта ДУ
	 */
	typedef enum{
		BATCH_START_STOP_PULSE_WAIT,
		BATCH_START_STOP_PULSE_RECEIVED,
		BATCH_START_BIT_RECEIVED,
		BATCH_STOP_BIT_RECEIVED,
		BATCH_ONE_PULSE_SKIPP,
		BATCH_ONE_PULSE_SKIPPED,

		BATCH_ERROR,

		BATCH_PHASES_QTY
	}batch_receive_phase_t;

};

#endif /* __IR_RECEIVER_H_ */
