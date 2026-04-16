/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
#include<stdio.h>
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
#define LCD_long 800
#define LCD_short 480



#define SIZE_ARR_Y 500
	
	

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LCD_BL_Pin GPIO_PIN_9
#define LCD_BL_GPIO_Port GPIOF
#define AD_D0_Pin GPIO_PIN_0
#define AD_D0_GPIO_Port GPIOC
#define AD_D1_Pin GPIO_PIN_1
#define AD_D1_GPIO_Port GPIOC
#define AD_D2_Pin GPIO_PIN_2
#define AD_D2_GPIO_Port GPIOC
#define AD_D3_Pin GPIO_PIN_3
#define AD_D3_GPIO_Port GPIOC
#define AD9834A1_Pin GPIO_PIN_1
#define AD9834A1_GPIO_Port GPIOA
#define AD9834A2_Pin GPIO_PIN_2
#define AD9834A2_GPIO_Port GPIOA
#define AD9834A6_Pin GPIO_PIN_6
#define AD9834A6_GPIO_Port GPIOA
#define AD9834A7_Pin GPIO_PIN_7
#define AD9834A7_GPIO_Port GPIOA
#define AD_D4_Pin GPIO_PIN_4
#define AD_D4_GPIO_Port GPIOC
#define AD_D5_Pin GPIO_PIN_5
#define AD_D5_GPIO_Port GPIOC
#define AD9834B0_Pin GPIO_PIN_0
#define AD9834B0_GPIO_Port GPIOB
#define AD9834B1_Pin GPIO_PIN_1
#define AD9834B1_GPIO_Port GPIOB
#define K0_Pin GPIO_PIN_2
#define K0_GPIO_Port GPIOB
#define LCD_RES_Pin GPIO_PIN_11
#define LCD_RES_GPIO_Port GPIOF
#define KEY3_Pin GPIO_PIN_12
#define KEY3_GPIO_Port GPIOB
#define KEY4_Pin GPIO_PIN_14
#define KEY4_GPIO_Port GPIOB
#define AD_D6_Pin GPIO_PIN_6
#define AD_D6_GPIO_Port GPIOC
#define AD_D7_Pin GPIO_PIN_7
#define AD_D7_GPIO_Port GPIOC
#define AD_D8_Pin GPIO_PIN_8
#define AD_D8_GPIO_Port GPIOC
#define AD_D9_Pin GPIO_PIN_9
#define AD_D9_GPIO_Port GPIOC
#define AD_CLK_Pin GPIO_PIN_8
#define AD_CLK_GPIO_Port GPIOA
#define KEY1_Pin GPIO_PIN_11
#define KEY1_GPIO_Port GPIOA
#define KEY2_Pin GPIO_PIN_12
#define KEY2_GPIO_Port GPIOA
#define AD_D10_Pin GPIO_PIN_10
#define AD_D10_GPIO_Port GPIOC
#define AD_D11_Pin GPIO_PIN_11
#define AD_D11_GPIO_Port GPIOC

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
