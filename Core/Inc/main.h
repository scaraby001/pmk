/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define BUT_3_Pin GPIO_PIN_0
#define BUT_3_GPIO_Port GPIOC
#define BUT_2_Pin GPIO_PIN_1
#define BUT_2_GPIO_Port GPIOC
#define IR_IN_Pin GPIO_PIN_2
#define IR_IN_GPIO_Port GPIOC
#define IR_IN_EXTI_IRQn EXTI2_IRQn
#define BUT_4_Pin GPIO_PIN_3
#define BUT_4_GPIO_Port GPIOC
#define VIN_1_Pin GPIO_PIN_0
#define VIN_1_GPIO_Port GPIOA
#define VIN_2_Pin GPIO_PIN_1
#define VIN_2_GPIO_Port GPIOA
#define USART_TX_Pin GPIO_PIN_2
#define USART_TX_GPIO_Port GPIOA
#define USART_RX_Pin GPIO_PIN_3
#define USART_RX_GPIO_Port GPIOA
#define TEMP_1_Pin GPIO_PIN_4
#define TEMP_1_GPIO_Port GPIOA
#define GREEN1_Pin GPIO_PIN_5
#define GREEN1_GPIO_Port GPIOA
#define GREEN2_Pin GPIO_PIN_6
#define GREEN2_GPIO_Port GPIOA
#define YELLOW1_Pin GPIO_PIN_7
#define YELLOW1_GPIO_Port GPIOA
#define IC3_ENABLE_Pin GPIO_PIN_4
#define IC3_ENABLE_GPIO_Port GPIOC
#define IC1_B_Pin GPIO_PIN_5
#define IC1_B_GPIO_Port GPIOC
#define TEMP_2_Pin GPIO_PIN_0
#define TEMP_2_GPIO_Port GPIOB
#define IC3_C_Pin GPIO_PIN_1
#define IC3_C_GPIO_Port GPIOB
#define IC3_B_Pin GPIO_PIN_2
#define IC3_B_GPIO_Port GPIOB
#define BUT_1_Pin GPIO_PIN_10
#define BUT_1_GPIO_Port GPIOB
#define IC3_A_Pin GPIO_PIN_12
#define IC3_A_GPIO_Port GPIOB
#define IC2_CLK_Pin GPIO_PIN_13
#define IC2_CLK_GPIO_Port GPIOB
#define IC2_UPDATE_Pin GPIO_PIN_14
#define IC2_UPDATE_GPIO_Port GPIOB
#define IC2_DATA_Pin GPIO_PIN_15
#define IC2_DATA_GPIO_Port GPIOB
#define IC1_A_Pin GPIO_PIN_6
#define IC1_A_GPIO_Port GPIOC
#define RED1_Pin GPIO_PIN_7
#define RED1_GPIO_Port GPIOC
#define SQW_Pin GPIO_PIN_9
#define SQW_GPIO_Port GPIOC
#define SQW_EXTI_IRQn EXTI9_5_IRQn
#define SPEAKER_Pin GPIO_PIN_8
#define SPEAKER_GPIO_Port GPIOA
#define RED2_Pin GPIO_PIN_9
#define RED2_GPIO_Port GPIOA
#define LINE_1_Pin GPIO_PIN_10
#define LINE_1_GPIO_Port GPIOA
#define IC1_ENABLE_Pin GPIO_PIN_11
#define IC1_ENABLE_GPIO_Port GPIOA
#define IC1_C_Pin GPIO_PIN_12
#define IC1_C_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define LINE_2_Pin GPIO_PIN_3
#define LINE_2_GPIO_Port GPIOB
#define LINE_4_Pin GPIO_PIN_4
#define LINE_4_GPIO_Port GPIOB
#define LINE_3_Pin GPIO_PIN_5
#define LINE_3_GPIO_Port GPIOB
#define YELLOW2_Pin GPIO_PIN_6
#define YELLOW2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
