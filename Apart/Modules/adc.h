/**
  * @file   adc.h
  * @brief  Модуль аналого-цифрового преобразования
  *
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __ADC_H_
#define __ADC_H_


/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* Defines -------------------------------------------------------------------*/

/**
  * @brief	Псевдонимы встроенных АЦП
  */
extern ADC_HandleTypeDef	hadc1;
#define HADC_1				&hadc1

/**
  * @brief	Пользовательские имена каналов АЦП, использованных в устройстве
  * 			Значения определяются при настройке АЦП в CubeMX
  */
#define ADC_CHANNEL_VIN_1					0		/*	PA0		*/
#define ADC_CHANNEL_VIN_2					1		/*	PA1		*/
#define ADC_CHANNEL_TEMP_1					4		/*	PA4		*/
#define ADC_CHANNEL_TEMP_2					8		/*	PB0		*/


class MODULE_ADC{

public:

	void set_channel(ADC_HandleTypeDef * adc, uint8_t channel);					/*	Выбор канала АЦП														*/
	
	void start(ADC_HandleTypeDef * adc);										/*	Только старт АЦП. Раздельный запуск и чтение результатов				*/
	uint16_t wait(ADC_HandleTypeDef * adc, uint16_t timeout);					/*	Ожидание и чтение результата преобразования, таймаут в мс.				*/

	uint16_t read(ADC_HandleTypeDef * adc);										/*	Старт, ожидание, чтение.  Без выбора канала.							*/
	uint16_t median(ADC_HandleTypeDef * adc, uint32_t channel, uint8_t n);		/*	Медианное значение с выбором канала и количеством замеров				*/

private:

	uint32_t deviation(uint32_t value1, uint32_t value2);						/*	Девиация двух величин		*/
	uint32_t median_of_3(uint32_t a, uint32_t b, uint32_t c);					/*	Медиана трёх величин		*/

};

/* Variables -----------------------------------------------------------------*/


#endif /* __ADC_H_ */
