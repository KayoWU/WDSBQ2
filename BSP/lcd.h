#ifndef __LCD_H_
#define __LCD_H_

#include "main.h"
struct lcd_paras
{
	uint16_t wave;
	uint64_t fre;
	double amp;
	uint16_t duty;
	uint16_t autoadd_flag;
	uint64_t autotime;
};
extern struct lcd_paras lcd_para;
void lcd_pro(void);

#endif
