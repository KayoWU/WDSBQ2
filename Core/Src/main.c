/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dac.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "fsmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "bsp_nt35510_lcd.h"
#include <stdio.h>
#include "key.h"
#include "lcd.h"
#include "AD9834.h"

#include "signal.h"
#include "disp.h"

#include "control.h"

#include "ad9226.h"

#include "fos.h"
#include "osc.h"
#include "osc_ui.h"
#include "osc_param.h"
extern void osc_thread(void);
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint16_t ad[1250];
uint8_t sin1[320]={120,122,125,127,129,132,134,136,139,141,143,146,148,150,152,155,157,159,161,163,166,168,170,172,174,176,178,180,182,184,186,188,190,192,194,195,197,199,201,202,204,206,207,209,210,212,213,215,216,218,219,220,221,223,224,225,226,227,228,229,230,231,232,232,233,234,235,235,236,236,237,237,238,238,238,238,239,239,239,239,239,239,239,239,239,238,238,238,238,237,237,236,236,235,235,234,233,232,232,231,230,229,228,227,226,225,224,223,221,220,219,218,216,215,213,212,210,209,207,206,204,202,201,199,197,195,194,192,190,188,186,184,182,180,178,176,174,172,170,168,166,163,161,159,157,155,152,150,148,146,143,141,139,136,134,132,129,127,125,122,120,118,115,113,111,108,106,104,101,99,97,94,92,90,88,85,83,81,79,77,74,72,70,68,66,64,62,60,58,56,54,52,50,48,46,45,43,41,39,38,36,34,33,31,30,28,27,25,24,22,21,20,19,17,16,15,14,13,12,11,10,9,8,8,7,6,5,5,4,4,3,3,2,2,2,2,1,1,1,1,1,1,1,1,1,2,2,2,2,3,3,4,4,5,5,6,7,8,8,9,10,11,12,13,14,15,16,17,19,20,21,22,24,25,27,28,30,31,33,34,36,38,39,41,43,45,46,48,50,52,54,56,58,60,62,64,66,68,70,72,74,77,79,81,83,85,88,90,92,94,97,99,101,104,106,108,111,113,115,118};

uint8_t y[SIZE_ARR_Y];
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int mode=0;
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_FSMC_Init();
  MX_USART1_UART_Init();
  MX_TIM2_Init();
  MX_DAC_Init();
  MX_TIM4_Init();
  MX_ADC1_Init();
  MX_TIM3_Init();
  MX_TIM5_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
	AD9226_init();
//		
	HAL_TIM_IC_Start(&htim5,TIM_CHANNEL_1);
//	HAL_ADC_Start_DMA(&hadc1, (uint32_t *)ad, 1250);
//	HAL_TIM_Base_Start(&htim3);
//	HAL_Delay(1000);
	
	NT35510_Init ();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
//	AD9834_Init();
	HAL_TIM_Base_Start_IT(&htim2);
//	LCD_SetColors(WHITE,BLACK);
//	LCD_SetFont(&Font24x48);
//	NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
	
//	fs_system_initialization();
	myosc_param_heap_init();
	
	
	mycreate_grid_data();//4
	myosc_create_ui();//5
	myosc_thead_init();//9
	while (1)
	{

//		AD9226_process();
//		osc_thread();	
		
//		HAL_Delay(100);
		ReadKey();
		sw_reac();
		Reaction();
//		
//		if(lcd_para.autoadd_flag)
//		{
//			if(uwTick-lcd_para.autotime>=1000)
//			{
//				HAL_DAC_Stop_DMA(&hdac,DAC_CHANNEL_1);
//				HAL_DAC_Stop_DMA(&hdac,DAC_CHANNEL_2);
//				lcd_para.fre+=1000;
//				lcd_pro();
//				dac_pro();		
//				lcd_para.autotime=uwTick;
//			}
//		}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 15;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
