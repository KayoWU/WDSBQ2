#ifndef __AD9226_H
#define __AD9226_H

#define AD_BUF_SIZE 2048

#include "main.h"

void AD9226_init(void);
void AD9226_process(void);
void AD9226_SetFreq(uint16_t f);
void AD9226_IT(void);

HAL_StatusTypeDef AD9226_HAL_TIM_DMABurst_MultiReadStart(TIM_HandleTypeDef *htim, uint32_t BurstBaseAddress,
                                                  uint32_t BurstRequestSrc, uint32_t  *BurstBuffer,
                                                  uint32_t  BurstLength, uint32_t  DataLength);


#endif
