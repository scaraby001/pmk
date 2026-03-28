/**
  * @file   keyboard.h
  * @brief  Модуль чтения и обработки кнопок и клавиатуры
  *
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __KEYBOARD_H_
#define __KEYBOARD_H_


/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "74ac138d.h"

/* Defines -------------------------------------------------------------------*/

class MODULE_KEYBOARD{

public:

	MS_74AC138D decoder;		/*!<	Микросхема дешифратора-селектора строк клавиатурной матрицы	*/

	/**
	 * @brief Коды клавиш клавиатуры и отдельно стоящих кнопок
	 *		  Кнопки нумеруются слева направо сверху вниз, исходя из схемотехники
	 *		  Но для совместимости с пультом ДУ, номера адаптированы под пульт,
	 *		  как в мобильном телефоне
	 */
	typedef enum{
		KEY_S7_1,				//	KEY_CODE_0,
		KEY_S8_2,				//	KEY_CODE_1,
		KEY_S9_3,				//	KEY_CODE_2,
		KEY_S15_UP,				//	KEY_CODE_3,
		KEY_S4_4,				//	KEY_CODE_4,
		KEY_S5_5,				//	KEY_CODE_5,
		KEY_S6_6,				//	KEY_CODE_6,
		KEY_S14_OK,				//	KEY_CODE_7,
		KEY_S1_7,				//	KEY_CODE_8,
		KEY_S2_8,				//	KEY_CODE_9,
		KEY_S3_9,				//	KEY_CODE_STAR,
		KEY_S13_DOWN,			//	KEY_CODE_HASH,
		KEY_S10_LEFT,			//	KEY_CODE_UP,
		KEY_S0_0,				//	KEY_CODE_DOWN,
		KEY_S11_RIGHT,			//	KEY_CODE_LEFT,
		KEY_S12_HASH,			//	KEY_CODE_RIGHT,
		KEY_B1_STAR,			//	KEY_CODE_OK,

		KEYS_QUANTITY,		// Количество кнопок

		KEY_ERROR	=	0xFFU,		/*!<	Признак неверного кода, которого нет в списке допустимых значений	*/
	}keyboard_code_t;

	uint8_t get_is_pressed(void)	{ return key.is_pressed;	};
	uint8_t get_is_holded(void)		{ return key.is_holded;		};
	keyboard_code_t get_code(void)	{ return key.code;			};

	void clear_is_pressed(void)		{ key.is_pressed = false;	};
	void clear_is_holded(void)		{ key.is_holded = false;	};

	void init(void);
	void isr(void);

private:

	/**
	 * @brief Временные метки (тайминги) начала воздействия на кнопки
	 */
	typedef struct{
		volatile uint32_t press[KEYS_QUANTITY];
		volatile uint32_t release[KEYS_QUANTITY];
		volatile uint32_t hold[KEYS_QUANTITY];
		volatile uint32_t hold_time[KEYS_QUANTITY];
	}timing_t;

	/**
	 * @brief	Состояния кнопок
	 * 			определяют момент наступления событий PRESS, RELEASE, HOLD
	 * 			Количество кнопок не может превышать 32
	 * @param	obsolete предшествующее побитное состояние кнопок
	 * @param	actual текущее побитное состояние кнопок
	 */
	struct{
		uint32_t obsolete;					/*!<	Предшествующее состояние кнопок								*/
		uint32_t actual;					/*!<	Текущее состояние кнопок									*/
		timing_t timing;					/*!<	Временные метки (тайминги) начала воздействия на кнопки		*/
	}matrix;

	/**
	 * @brief	Логические признаки нажатой кнопки
	 */
	struct
	{
		keyboard_code_t code;
		uint8_t is_pressed;
		uint8_t is_holded;
	}key;

	void keystroke_analysis(void);			/*	Анализ побитного состояния буферов кнопок	*/
};


/* Variables -----------------------------------------------------------------*/

#endif /* __KEYBOARD_H_ */
