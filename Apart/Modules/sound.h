/**
  * @file   sound.h
  * @brief  Модуль генерации и воспроизведения звуков с помощью резонатора
  *
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __SOUND_H_
#define __SOUND_H_


/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* Variables -----------------------------------------------------------------*/

/* Defines -------------------------------------------------------------------*/

class MODULE_SOUND{

public:

	/**
	 * @brief	Звуки и мелодии
	 */
	typedef enum{
		NONE,
		POWER_OFF,
		POWER_ON,
		ERROR,
		LONG_BEEP,
		DOUBLE_BEEP,
		BEEP,
		LOW_BEEP,
		OK,
		SHORT_BEEP,
		APEX_LONG,
		APEX_MIDDLE,
		APEX_SHORT,
		FLIP,
		CASA_INTRO_1,
		CASA_INTRO_2,
		CASA_OUTRO_1,
		CASA_OUTRO_2,
		VICTORY,
	 
		SOUNDS_QTY
	}sound_index_t;

	/**
	 * @brief	Уровень громкости
	 */
	typedef enum{
		LEVEL_MUTE,
		LEVEL_LOW,
		LEVEL_MIDDLE,
		LEVEL_HIGH,
		
		LEVELS_QTY
	}sound_level_t;

	void level_set(sound_level_t lvl);
	sound_level_t level_get(void) { return level; };

	void isr(void);							/*!< Обработчик прерываний воспроизведения звуков			*/
	void play(sound_index_t index);			/*!< Постановка мелодии в буфер воспроизведения				*/
	void flip(void);						/*!< Щелчок. Вставляется только при условии пустого буфера	*/
	
	MODULE_SOUND() : level(LEVEL_HIGH), ring_buf{NONE}, put(0), get(0)
		{}

private:

	sound_level_t level;			/*!< Уровень громкости 										*/
	
	sound_index_t ring_buf[8];		/*!< Кольцевой буфер очереди воспроизводимых мелодий		*/
	uint8_t put;					/*!< Входящий индекс кольцевого буфера						*/
	uint8_t get;					/*!< Исходящий индекс кольцевого буфера						*/
};


#endif /* __SOUND_H_ */
