/**
  * @file   adc.с
  * @brief  Модуль аналого-цифрового преобразования
  *			АЦП настроено таким образом, чтобы выполнять чтение выбранного канала
  *			с использованием одного ранка без применения DMA
  */

/* Includes ------------------------------------------------------------------*/
#include "adc.h"


/* Variables -----------------------------------------------------------------*/


/* Functions -----------------------------------------------------------------*/

/**
 * @brief	Девиация двух значений
 * @param	value1 первая величина
 * @param	value2 вторая величина
 * @retval  девиация двух величин
 */
uint32_t MODULE_ADC::deviation(uint32_t value1, uint32_t value2)
{
	uint32_t temp_value = 0;

	if (value1 > value2)
	{
		temp_value = value1 - value2;
	}
	else
	{
		temp_value = value2 - value1;
	}

	return temp_value;
}

/**
 * @brief	Медианное значение трёх значений
 * @param	a первая величина
 * @param	b вторая величина
 * @param	c третья величина
 * @retval  медиана
 */
uint32_t MODULE_ADC::median_of_3(uint32_t a, uint32_t b, uint32_t c)
{
	uint32_t median;


	if ((a <= b) && (a <= c))
	{
		median = (b <= c) ? b : c;
	}
	else
	if ((b <= a) && (b <= c))
	{
		median = (a <= c) ? a : c;
	}
	else
	{
		median = (a <= b) ? a : b;
	}

	return median;
}

/**
 * @brief	Выбор канала для чтения АЦП
 * @note	Номер ранка определяется при насройке АЦП в CubeMX
 * @param	channel канал АЦП
 */
void MODULE_ADC::set_channel(ADC_HandleTypeDef * adc, uint8_t channel)
{
	 ADC_ChannelConfTypeDef sConfig = {0};
	 
	 sConfig.Channel = channel;
	 sConfig.Rank = 1;
	 HAL_ADC_ConfigChannel(adc, &sConfig);
}

/**
 * @brief	Запуск преобразования
 */
void MODULE_ADC::start(ADC_HandleTypeDef * adc)
{
	HAL_ADC_Start(adc);
}

/**
 * @brief	Ожидание предварительно запущенного преобразования
 * @param	timeout время принудительного завершения ожидания
 * @retval  Результат преобразования
 */
uint16_t MODULE_ADC::wait(ADC_HandleTypeDef * adc, uint16_t timeout)
{
	HAL_ADC_PollForConversion(adc, timeout);
	return HAL_ADC_GetValue(adc);
}

/**
 * @brief	Запуск и ожидание преобразования
 * @note	Перед вызовом функции необходимо выбрать требуемый канал АЦП
 * @retval  Результат преобразования
 */
uint16_t MODULE_ADC::read(ADC_HandleTypeDef * adc)
{
	HAL_ADC_Start(adc);
	HAL_ADC_PollForConversion(adc, 1);
	return HAL_ADC_GetValue(adc);
}

/**
 * @brief	Чтение выбранного канала АЦП N раз и усреднение по медианам
 * @param	channel канал АЦП
 * @param	n количество троекратных чтений
 * @retval  Результат преобразования
 */
uint16_t MODULE_ADC::median(ADC_HandleTypeDef * adc, uint32_t channel, uint8_t n)
{
	uint16_t a, b, c;
	uint32_t sum = 0;
	
	set_channel(adc, channel);
	
	if (n == 0) n = 1;
	
	for (uint8_t i = 0; i < n; i++)
	{
		a = read(adc);
		b = read(adc);
		c = read(adc);

		sum += static_cast<uint16_t>(median_of_3(a, b, c));
	}
	
	return static_cast<uint16_t>(sum / n);
}
