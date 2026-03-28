/**
  * @file   ir_receiver.h
  * @brief  Модуль приёмника сигналов от инфракрасных пультов дистанционного управления
  *			Приёмник VS1838B
  *			Обрабатываются прерывания по переднему и заднему фронтам выхода ИК-приёмника
  *			и подсчитываются длительности между прерываниями.
  *			Для подсчёта длительностей используется отдельный таймер, настроенный на частоту 100 кГц.
  *			По приходу прерывания считывается значение счётного регистра и счётный регистр сбрасывается
  *
  *			Прерывание по достижению окончания периода (ARR) означает, что воздействие на кнопку пульта прекратилось
  *			или сигнал от пульта не поступает
  */

/* Includes ------------------------------------------------------------------*/
#include "ir_receiver.h"


/* Defines -------------------------------------------------------------------*/


/**
 * @brief Временные характеристики пачек импульсов, 1 попугай = 0.01 мс
 */
#define DUTY_START_STOP_BIT_PULSE		920				/*!< Длительность импульса старт/стоп бита			*/
#define DUTY_START_BIT_PAUSE			450				/*!< Длительность паузы старт бита					*/
#define DUTY_STOP_BIT_PAUSE				220				/*!< Длительность паузы стоп бита					*/
#define VOLATILE_OF_START_STOP			30				/*!< Отклонение от стреднего значения				*/

#define DUTY_SINGLE_PRESS_BIT			3960			/*!< Длительность сигнала одиночного нажатия		*/
#define DUTY_HOLD_BIT					9670			/*!< Длительность сигнала удержания кнопки			*/
#define VOLATILE_OF_SINGLE_HOLD			500

#define DUTY_ONE_BIT_PULSE				165				/*!< Длительность импульса логической 1 в коде		*/
#define DUTY_ONE_BIT_PAUSE				60				/*!< Длительность паузы  логической 1 в коде		*/
#define DUTY_ZERO_BIT_PULSE				60				/*!< Длительность импульса логического 0 в коде		*/
#define DUTY_ZERO_BIT_PAUSE				60				/*!< Длительность паузы  логического 0 в коде		*/
#define VOLATILE_OF_DATA				20

#define BATCH_ERROR_CODE				0xFFFFFFFF		/*!< Признак ошибки во время приёма пачки			*/

/* Variables -----------------------------------------------------------------*/
/**
 * @brief	Соответствие кодов нажатых клавиш и пачек импульсов
 * 			Определяется моделью пульта ДУ
 */
static const uint32_t keys[MODULE_IR_RECEIVER::KEY_CODE_QTY] = {

		[MODULE_IR_RECEIVER::KEY_CODE_0]			= 0x00FF6897,
		[MODULE_IR_RECEIVER::KEY_CODE_1]			= 0x00FF30CF,
		[MODULE_IR_RECEIVER::KEY_CODE_2]			= 0x00FF18E7,
		[MODULE_IR_RECEIVER::KEY_CODE_3]			= 0x00FF7A85,
		[MODULE_IR_RECEIVER::KEY_CODE_4]			= 0x00FF10EF,
		[MODULE_IR_RECEIVER::KEY_CODE_5]			= 0x00FF38C7,
		[MODULE_IR_RECEIVER::KEY_CODE_6]			= 0x00FF5AA5,
		[MODULE_IR_RECEIVER::KEY_CODE_7]			= 0x00FF42BD,
		[MODULE_IR_RECEIVER::KEY_CODE_8]			= 0x00FF4AB5,
		[MODULE_IR_RECEIVER::KEY_CODE_9]			= 0x00FF52AD,
		[MODULE_IR_RECEIVER::KEY_CODE_CH_MINUS]		= 0x00FFA25D,
		[MODULE_IR_RECEIVER::KEY_CODE_CH]			= 0x00FF629D,
		[MODULE_IR_RECEIVER::KEY_CODE_CH_PLUS]		= 0x00FFE21D,
		[MODULE_IR_RECEIVER::KEY_CODE_PREV]			= 0x00FF22DD,
		[MODULE_IR_RECEIVER::KEY_CODE_NEXT]			= 0x00FF02FD,
		[MODULE_IR_RECEIVER::KEY_CODE_PLAY_PAUSE]	= 0x00FFC23D,
		[MODULE_IR_RECEIVER::KEY_CODE_VOL_PLUS]		= 0x00FFE01F,
		[MODULE_IR_RECEIVER::KEY_CODE_VOL_MINUS]	= 0x00FFA857,
		[MODULE_IR_RECEIVER::KEY_CODE_EQ]			= 0x00FF906F,
		[MODULE_IR_RECEIVER::KEY_CODE_100_PLUS]		= 0x00FF9867,
		[MODULE_IR_RECEIVER::KEY_CODE_100_MINUS]	= 0x00FFB04F,
};



/**
 * Экземпляр приёмника сигналов от инфракрасных пультов дистанционного управления
 */
/* Functions */
void vsq838b_timer_start(void);
void vsq838b_isr_timer_period(void);
void vs1838b_ir_pin_isr(void);

///* Variables */
//module_vs1838b_t module_vs1838b = {
//
//	.batch				= BATCH_ERROR_CODE,
//	.is_press			= false,
//	.is_hold			= false,
//
//	.timer.htim			= IR_RECEIVER_HTIM,
//	.timer.start		= vsq838b_timer_start,
//	.timer.isr_period	= vsq838b_isr_timer_period,
//
//	.isr_ir_in = vs1838b_ir_pin_isr,
//};


/* Functions -----------------------------------------------------------------*/
/**
 * @brief	Преобразование пачки импульсов в код нажатой кнопки
 * @param	batch пачка принятых импульсов
 * @retval	код нажатой кнопки на пульте
 */
uint8_t MODULE_IR_RECEIVER::get_key(uint32_t batch)
{
	uint8_t code = KEY_CODE_ERROR;

	for(uint8_t i=0; i<KEY_CODE_QTY;i++)
	{
		if(keys[i] == batch) code = i;
	}

	return code;
}
/**
 * @brief	Включение прерываний по таймеру подсчёта длительностей импульсов в пачках
 */
void MODULE_IR_RECEIVER::timer_start(void)
{
	HAL_TIM_Base_Start_IT(IR_RECEIVER_HTIM);
}

/**
 * @brief	Обработчик прерывания окончания периода подсчёта длительностей импульсов в пачке
 */
void MODULE_IR_RECEIVER::isr_period(void)
{
	if(is_hold)
	{
		batch = BATCH_ERROR_CODE;
		is_hold = false;
	}
}

/**
 * @brief	Обработка прерывания по фронту или срезу входа ИК-приёмника
 */
void MODULE_IR_RECEIVER::isr_ir_in(void)
{
	static batch_receive_phase_t phase = BATCH_START_STOP_PULSE_WAIT;

	uint16_t duty = __HAL_TIM_GET_COUNTER(IR_RECEIVER_HTIM);		/*	Извлечение длительности сигнала в пачке		*/

	switch(phase)
	{
		case BATCH_START_STOP_PULSE_WAIT:
			if( (duty > (DUTY_START_STOP_BIT_PULSE - VOLATILE_OF_START_STOP) ) &&
				(duty < (DUTY_START_STOP_BIT_PULSE + VOLATILE_OF_START_STOP) ) )
			{
				phase = BATCH_START_STOP_PULSE_RECEIVED;
			}
			break;

		case BATCH_START_STOP_PULSE_RECEIVED:
			if( (duty > (DUTY_START_BIT_PAUSE - VOLATILE_OF_START_STOP) ) &&
				(duty < (DUTY_START_BIT_PAUSE + VOLATILE_OF_START_STOP) ) )
			{
				batch = 0;
				phase = BATCH_ONE_PULSE_SKIPP;
			}
			else
			if( (duty > (DUTY_STOP_BIT_PAUSE - VOLATILE_OF_START_STOP) ) &&
				(duty < (DUTY_STOP_BIT_PAUSE + VOLATILE_OF_START_STOP) ) )
			{
				phase = BATCH_STOP_BIT_RECEIVED;
			}
			else
			{
				phase = BATCH_ERROR;
			}
			break;

		case BATCH_ONE_PULSE_SKIPP:
			phase = BATCH_ONE_PULSE_SKIPPED;
			break;

		case BATCH_ONE_PULSE_SKIPPED:
			if( (duty > (DUTY_ONE_BIT_PULSE - VOLATILE_OF_DATA) ) &&
				(duty < (DUTY_ONE_BIT_PULSE + VOLATILE_OF_DATA) ) )
			{
				// Принята '1'
				batch = (batch<<1)|0x01;
				phase = BATCH_ONE_PULSE_SKIPP;
			}
			else
			if( (duty > (DUTY_ONE_BIT_PAUSE - VOLATILE_OF_DATA) ) &&
				(duty < (DUTY_ONE_BIT_PAUSE + VOLATILE_OF_DATA) ) )
			{
				// Принят '0'
				batch = (batch<<1)&(~0x01);
				phase = BATCH_ONE_PULSE_SKIPP;
			}
			else
			if( (duty > (DUTY_HOLD_BIT - VOLATILE_OF_SINGLE_HOLD) ) &&
				(duty < (DUTY_HOLD_BIT + VOLATILE_OF_SINGLE_HOLD) ) )
			{
				is_hold = true;
				phase = BATCH_START_STOP_PULSE_WAIT;
			}
			else
			if( (duty > (DUTY_SINGLE_PRESS_BIT - VOLATILE_OF_SINGLE_HOLD) ) &&
				(duty < (DUTY_SINGLE_PRESS_BIT + VOLATILE_OF_SINGLE_HOLD) ) )
			{
				phase = BATCH_START_STOP_PULSE_WAIT;
			}
			else
			if( (duty > (DUTY_START_STOP_BIT_PULSE - VOLATILE_OF_START_STOP) ) &&
				(duty < (DUTY_START_STOP_BIT_PULSE + VOLATILE_OF_START_STOP) ) )
			{
				phase = BATCH_START_STOP_PULSE_RECEIVED;
			}
			else
			{
				phase = BATCH_ERROR;
			}
			break;

		case BATCH_STOP_BIT_RECEIVED:
			if(batch != BATCH_ERROR_CODE)
			{
				is_press = true;
			}
			phase = BATCH_START_STOP_PULSE_WAIT;
			break;

		case BATCH_ERROR:
			batch = BATCH_ERROR_CODE;
			phase = BATCH_START_STOP_PULSE_WAIT;
			break;

		default:
			break;
	}

	__HAL_TIM_SET_COUNTER(IR_RECEIVER_HTIM, 0);		/*	Сброс счётчика длительностей импульсов в пачке	*/
}



