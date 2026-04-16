/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    dac.c
  * @brief   This file provides code for the configuration
  *          of the DAC instances.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "dac.h"

/* USER CODE BEGIN 0 */
#include "tim.h"
#include "key.h"
#include "lcd.h"
#include "math.h"
#include <stdlib.h>
#include "AD9834.h"
/* USER CODE END 0 */

DAC_HandleTypeDef hdac;
DMA_HandleTypeDef hdma_dac1;

/* DAC init function */
void MX_DAC_Init(void)
{

  /* USER CODE BEGIN DAC_Init 0 */

  /* USER CODE END DAC_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC_Init 1 */

  /* USER CODE END DAC_Init 1 */

  /** DAC Initialization
  */
  hdac.Instance = DAC;
  if (HAL_DAC_Init(&hdac) != HAL_OK)
  {
    Error_Handler();
  }

  /** DAC channel OUT1 config
  */
  sConfig.DAC_Trigger = DAC_TRIGGER_T4_TRGO;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_DISABLE;
  if (HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }

  /** DAC channel OUT2 config
  */
  sConfig.DAC_Trigger = DAC_TRIGGER_SOFTWARE;
  if (HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC_Init 2 */

  /* USER CODE END DAC_Init 2 */

}

void HAL_DAC_MspInit(DAC_HandleTypeDef* dacHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(dacHandle->Instance==DAC)
  {
  /* USER CODE BEGIN DAC_MspInit 0 */

  /* USER CODE END DAC_MspInit 0 */
    /* DAC clock enable */
    __HAL_RCC_DAC_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**DAC GPIO Configuration
    PA4     ------> DAC_OUT1
    PA5     ------> DAC_OUT2
    */
    GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* DAC DMA Init */
    /* DAC1 Init */
    hdma_dac1.Instance = DMA1_Stream5;
    hdma_dac1.Init.Channel = DMA_CHANNEL_7;
    hdma_dac1.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_dac1.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_dac1.Init.MemInc = DMA_MINC_ENABLE;
    hdma_dac1.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
    hdma_dac1.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
    hdma_dac1.Init.Mode = DMA_CIRCULAR;
    hdma_dac1.Init.Priority = DMA_PRIORITY_LOW;
    hdma_dac1.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_dac1) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(dacHandle,DMA_Handle1,hdma_dac1);

  /* USER CODE BEGIN DAC_MspInit 1 */

  /* USER CODE END DAC_MspInit 1 */
  }
}

void HAL_DAC_MspDeInit(DAC_HandleTypeDef* dacHandle)
{

  if(dacHandle->Instance==DAC)
  {
  /* USER CODE BEGIN DAC_MspDeInit 0 */

  /* USER CODE END DAC_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_DAC_CLK_DISABLE();

    /**DAC GPIO Configuration
    PA4     ------> DAC_OUT1
    PA5     ------> DAC_OUT2
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_4|GPIO_PIN_5);

    /* DAC DMA DeInit */
    HAL_DMA_DeInit(dacHandle->DMA_Handle1);
  /* USER CODE BEGIN DAC_MspDeInit 1 */

  /* USER CODE END DAC_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
uint16_t len=10000;

uint16_t wave[10000];

void wave_gen(void)
{
			
    uint16_t base = 2048; 
    double Amp=2048*lcd_para.amp/3.3; 
    uint16_t i; 
		len=1000000/lcd_para.fre;
    if (lcd_para.wave == 0) 
    {
        for (i = 0; i < len; i++)
        {
            wave[i] = (uint16_t)(base + sin((double)i / len * 6.283185307) * Amp);
        }
    }
    else if (lcd_para.wave == 1) // ???
    {
        for (i = 0; i < len *lcd_para.duty/100; i++)
        {
            wave[i] = base + Amp;
        }
        for (i = len *lcd_para.duty/100; i < len; i++)
        {
            wave[i] = base - Amp;
        } 
    }
    else if (lcd_para.wave == 2) // ??
    {

				
				for (i = 0; i < len; i++)
        {
            wave[i] = (uint16_t)(base + ((double)i / len - 0.5) * 2 * Amp);
        }
    }
    else if (lcd_para.wave == 3) // ???
    {
        for (i = 0; i < len / 2; i++)
        {
            wave[i] = (uint16_t)(base + ((double)i / len - 0.25) * 4 * Amp);
        }
        for (i = len / 2; i < len; i++)
        {
            wave[i] = (uint16_t)(base + ((double)(len - i) / len - 0.25) * 4 * Amp);
        }
    }
		for(int j=0;j<len;j++)
		{
			if(wave[j]==4096)wave[j]=4095;	
		}
}

void dac_pro(void)
{
	if(lcd_para.fre<100000)
	{
	HAL_TIM_Base_Start(&htim4);
	wave_gen();
	HAL_DAC_Start_DMA(&hdac,DAC_CHANNEL_1,(uint32_t *)wave,len,DAC_ALIGN_12B_R);
		
	}
	else
	{
		
		HAL_DAC_Stop_DMA(&hdac,DAC_CHANNEL_1);
		uint32_t ampdata=2482*lcd_para.amp/2; 
		//amp
		HAL_DAC_SetValue(&hdac,DAC_CHANNEL_2,DAC_ALIGN_12B_R,ampdata);
		HAL_DAC_Start(&hdac,DAC_CHANNEL_2);
		//fre wave
		if(lcd_para.wave==0)AD9834_Select_Wave(Sine_Wave);//Sine_Wave  Square_Wave  Triangle_Wave
		else if(lcd_para.wave==1)AD9834_Select_Wave(Square_Wave);
		AD9834_Set_Freq(FREQ_0,lcd_para.fre);		
	}

			
}

/* USER CODE END 1 */
