#include "signal.h"
#include "bsp_nt35510_lcd.h"
#include "ad9226.h"

extern uint8_t y[];
extern uint8_t sin1[];
extern uint16_t ad[];
extern uint8_t last_y[];
extern TIM_HandleTypeDef htim5;
char text1[50];

int8_t X_mode=0;
int8_t Y_mode=1;

extern uint32_t AD9226_Rec_Buf[];


void signal_sample()
{	
	
	if(X_mode==1)
	{
		for(int i=0;i<SIZE_ARR_Y;i++)
		{
			last_y[i]=y[i];
			y[i]=LCD_short/2+((LCD_short-AD9226_Rec_Buf[i]*LCD_short/4096)-(LCD_short/2))*Y_mode;
			
		}
	}
	else if(X_mode==0)
	{
		for(int i=0;i<SIZE_ARR_Y;i++)
		{
			last_y[i]=y[i];
//			y[i]=120+((240-AD9226_Rec_Buf[i*5]*240/3721)-120)*Y_mode;
			y[i]=LCD_short/2+((LCD_short-AD9226_Rec_Buf[i*5]*LCD_short/4096)-(LCD_short/2))*Y_mode;
		}
	}
	
	

}

double get_fre(void)
{
	return 1.0*80000000/HAL_TIM_ReadCapturedValue(&htim5,TIM_CHANNEL_1);
}

//¹ýÑ¹¿ªÂ·
//void BRK(void)
//{
//	for(int i=0;i<1250;i++)
//	{
//		if(ad[i]==0||ad[i]>3721)
//		{
//			HAL_GPIO_WritePin(BREAK_GPIO_Port,BREAK_Pin,GPIO_PIN_SET);
//		}
//	}
//}
