/**
  * @file   sound.h
  * @brief  Модуль генерации и воспроизведения звуков с помощью резонатора
  *
  */

/* Includes ------------------------------------------------------------------*/
#include "sound.h"


/* Defines -------------------------------------------------------------------*/

/**
 * @brief	Параметры кольцевого буфера, размер и маска инкремента
 */
#define SOUND_BUFF_SIZE	8
#define SOUND_BUFF_MASK	0x07

/**
 * @brief	Рассчётные коэффициенты для вычисления значений регистров таймера
 * 			для формирования звуков заданной частоты и громкости
 */
#define SOUND_TIMER_MAX_FREQUENCY			2000000									// Частота таймера после предделителя
#define VOLUME_ADUST_COEFFICIENT			200										// Привязка значений громкости к коэффициенту заполнения

/* Variables -----------------------------------------------------------------*/

/**
 * @brief	Таймер в режиме PWM Genetation CH1
 * 			Частота после предделителя 2000000 Гц
 */
extern TIM_HandleTypeDef 	htim1;					/*!< Структура таймера генерации звука					*/
#define SOUND_TIMER_HTIM	&htim1					/*!< Адрес структуры таймера генерации звука			*/
#define SOUND_PWM_CHANNEL	TIM_CHANNEL_1			/*!< Канал ШИМ таймера генерации звука					*/

/**
 * @brief	Параметры звуков (частота, длительность / Гц, мс). Если частота = 0, то это пауза
 */
static const uint16_t sound_none[4] = {0,80,0,0};
static const uint16_t power_off[10] = {2332, 80, 2512, 80, 2839, 80, 0, 80,0,0};
static const uint16_t power_on[8] = {2968, 80, 3265, 80, 0, 80,0,0};
static const uint16_t error[10]	= {717,80, 0, 80, 717, 80, 0, 80,0,0};
static const uint16_t long_beep[6] = {2176, 1000, 0, 80,0,0};
static const uint16_t double_beep[10] = {2176, 80, 0, 80, 2176, 80, 0, 80,0,0};
static const uint16_t beep[6] = {2176, 80, 0, 80,0,0};
static const uint16_t low_beep[6] = {742, 80, 0, 80,0,0};
static const uint16_t ok[8] = {1070, 200, 1209, 200, 0, 40,0,0};
static const uint16_t short_beep[6] = {2968, 30, 0, 30,0,0};
static const uint16_t apex_long[6] = {2176, 750, 0, 10,0,0};
static const uint16_t apex_middle[6] = {2176, 250, 0, 10,0,0};
static const uint16_t apex_short[6] = {2176, 100, 0, 10,0,0};
static const uint16_t flip[6] = {220, 5, 0, 80, 0, 0};
static const uint16_t casa_intro_1[22] = {784,125,0,40, 784,125,0,40, 784,125,0,40, 1046,437,0,40, 1318,250, 0,80, 0,0};
static const uint16_t casa_intro_2[32] = {0, 250, 1046,250,0,40, 1046,125,0,40, 988,125,0,40, 988,125,0,40, 880,125,0,40, 880,125,0,40, 784,250,0,40, 0,0};
static const uint16_t casa_outro_1[22] = {784,125,0,40, 784,125,0,40, 784,125,0,40, 988,437,0,40, 1175,250, 0,80, 0,0};
static const uint16_t casa_outro_2[32] = {0, 250, 784,250,0,40, 784,125,0,40, 880,125,0,40, 880,125,0,40, 988,125,0,40, 988,125,0,40, 1046,250,0,40, 0,0};
static const uint16_t victory[82] = {523,500,80,0,656,250,80,0,784,250,80,0,
							1047,125,80,0,1047,125,80,0,1047,125,80,0,1047,125,80,0,1047,125,80,0,1047,125,80,0,
							988,125,1047,125,
							1175,125,80,0,1175,125,80,0,1175,125,80,0,1175,125,80,0,1175,125,80,0,1175,125,80,0,
							1047,125,1175,125,1319,500,1175,500,
							1047,250,784,250,1047,250,
							0,80, 0,0
};

/**
 * @brief	Указатели на массивы с последовательностями звуков в мелодиях
 * 			должны строго соответствовать номерам мелодий внутри класса
 */
static const uint16_t * melody_p[MODULE_SOUND::SOUNDS_QTY] = {
	sound_none,
	power_off,
	power_on,
	error,
	long_beep,
	double_beep,
	beep,
	low_beep,
	ok,
	short_beep,
	apex_long,
	apex_middle,
	apex_short,
	flip,
	casa_intro_1,
	casa_intro_2,
	casa_outro_1,
	casa_outro_2,
	victory,
};

const uint8_t sound_level_values[MODULE_SOUND::LEVELS_QTY] = {0, 15, 30, 60};		/*!<	Уровни громкости в % от Кз, составляющего 0.5 периода генерируемого звука	*/

/* Functions -----------------------------------------------------------------*/

/**
 * @brief	Включение звукового таймера
 */
void sound_timer_on(void)
{
	HAL_TIM_PWM_Start(SOUND_TIMER_HTIM, SOUND_PWM_CHANNEL);
}

/**
 * @brief	Выключение звукового таймера
 */
void sound_timer_off(void)
{
	__HAL_TIM_SET_COMPARE(SOUND_TIMER_HTIM, SOUND_PWM_CHANNEL, 0);
}

/**
 * @brief	Настройка параметров звукового таймера
 * @param	frequency частота звука, Гц
 * @param	volume громкость звука, H-M-L
 */
void sound_timer_set(uint32_t frequency, uint32_t volume)
{
	sound_timer_off();

	if(frequency)
	{
		frequency = SOUND_TIMER_MAX_FREQUENCY/frequency;
		volume = (frequency * volume) / VOLUME_ADUST_COEFFICIENT;
		__HAL_TIM_SET_COMPARE(SOUND_TIMER_HTIM, SOUND_PWM_CHANNEL, volume);
		__HAL_TIM_SET_AUTORELOAD(SOUND_TIMER_HTIM, frequency);			
		
		sound_timer_on();
	}
}

/**
 * @brief Запись номера мелодии в кольцевой буфер очереди воспроизведения
 * @param index номер мелодии в списке доступных для воспроизведения 
 */
void MODULE_SOUND::play(sound_index_t index)
{
	if(level == MODULE_SOUND::LEVEL_MUTE)	return;

	ring_buf[put++ & SOUND_BUFF_MASK] = index;
}

/**
 * @brief Установка уровня громкости
 * @param lvl глобальный уровень громкости
 */
void MODULE_SOUND::level_set(sound_level_t lvl)
{
	level = lvl;
	
	if(level == MODULE_SOUND::LEVEL_MUTE) sound_timer_off();					// Для случая, если изменение громкости выполняется при включенном таймере
}

/**
 * @brief	Обработчик прерываний контроля длительности воспроизведения звуков
 */
void MODULE_SOUND::isr(void)
{
	static const uint16_t * melody = sound_none;		/*!< Воспроизводимая в текущий момент мелодия	*/
	static uint8_t i = 0;								/*!< Индекс в массиве нот и длительностей		*/
	static volatile uint16_t duty = 0;					/*!< Длительность воспроизведения звука			*/

	if(duty) duty--;

	if(duty) return;			// Воспроизводится очередной звук мелодии

	if(level == MODULE_SOUND::LEVEL_MUTE) return;
	
	if( (melody[i] == 0) && (melody[i + 1] == 0) )
	{
		// Опрос звукового буфера
		if((put - get) & SOUND_BUFF_MASK)
		{
			melody = melody_p[ring_buf[get++ & SOUND_BUFF_MASK]];
			i = 0;
		}			
	}
	else
	{
		// Очередная нота в мелодии
		sound_timer_set(melody[i], sound_level_values[level]);
		duty = melody[i + 1];
		
		i += 2;
	}
}
