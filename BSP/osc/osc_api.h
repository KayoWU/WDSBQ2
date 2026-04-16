/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : notify.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2019 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
	* BEEP TIM3 CHANNEL1 PWM Gerente
	* LED is TIM4 CH3 and CH4
  */
#ifndef __OSC_API_H__
#define __OSC_API_H__	

/* Includes ------------------------------------------------------------------*/
int osc_api_dmaf(void);
static void osc_create_analog_data(unsigned char * ch1_o,unsigned short * ch1_m);
int osc_trig_read(unsigned short * ch1_m,int trig_type,int trig_source);

#endif


