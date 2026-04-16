#include "key.h"
#include "tim.h"
#include "bsp_nt35510_lcd.h"
#include "lcd.h"
#include "dac.h"
#include "control.h"
extern int mode;
struct Keys Key[4];
extern struct SWI SW[];
	
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim==&htim2)
	{

			switch(SW[0].JudgeStep)
			{
				case 0:
					if(SW[0].PinState==1)
					{
						SW[0].JudgeStep=1;
					}
					break;
				case 1:
					if(SW[0].PinState==1)
					{
						SW[0].Flag=1;//不等松手，直接判断
						SW[0].JudgeStep=2;
					}
					else
					{
						SW[0].JudgeStep=0;
					}
					break;
				case 2:
					if(SW[0].PinState==0)
					{
						//SW[0].Flag=1;//等松手再判断
						SW[0].JudgeStep=0;
					}
					break;
				}
		


				Key[0].Key_Status=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_12);
				Key[1].Key_Status=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_11);
				Key[2].Key_Status=HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_12);
				Key[3].Key_Status=HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_14);

		for(int i=0;i<4;i++)
		{
			switch(Key[i].Key_Clickstatus)
			{
				
				
				case 0:
					if(Key[i].Key_Status==GPIO_PIN_RESET)Key[i].Key_Clickstatus=1;
					break;
				
				
				
				case 1:
					if(Key[i].Key_Status==GPIO_PIN_RESET)
					{
						Key[i].Key_Clickstatus=2;
						Key[i].Key_Clicktime=0;
					}
					else Key[i].Key_Clickstatus=0;
					break;
					
					
					
				case 2:
					if(Key[i].Key_Status==GPIO_PIN_RESET)
					{
						Key[i].Key_Clicktime++;
					}else if(Key[i].Key_Status==GPIO_PIN_SET&&Key[i].Key_Clicktime>=150)
					{
						Key[i].Key_Longflag=1;
						Key[i].Key_Clickstatus=0;
					}else if(Key[i].Key_Status==GPIO_PIN_SET&&Key[i].Key_Clicktime<150)
					{
						switch(Key[i].Key_Doublestatus)
						{
							case 0:
								Key[i].Key_Doublestatus=1;
								Key[i].Key_Doubletime=0;
								break;
							case 1:
								Key[i].Key_Doubleflag=1;
								Key[i].Key_Doublestatus=0;
								break;
						}							
						Key[i].Key_Clickstatus=0;
					}	
					break;
			}
			
			
			
			
			
			if(Key[i].Key_Doublestatus==1)
			{
				Key[i].Key_Doubletime++;
				if(Key[i].Key_Doubletime>=75)
				{
					Key[i].Key_Singleflag=1;
					Key[i].Key_Doublestatus=0;				
				}
			}
			
		}
	}
}
char test1[20];
uint8_t flag=1;
void key_pro(void)
{
	for(int i=0;i<4;i++)
	{
		if(Key[i].Key_Singleflag==1)
		{
			switch(i)
			{
				case 0:
					if(flag)
					{
						sprintf(test1,"               ");
						NT35510_DispStringLine_EN(LINE(2),(char *)test1);
						lcd_para.wave++;
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						if(lcd_para.wave>=4)lcd_para.wave=0;
					}
					break;
				case 1:
					if(flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						sprintf(test1,"               ");
						NT35510_DispStringLine_EN(LINE(3),(char *)test1);					
						lcd_para.fre+=100;
						if(lcd_para.fre>1000000)
						{
							lcd_para.fre=100;
						}										
					}
					break;
				case 2:
					if(flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						sprintf(test1,"               ");
						NT35510_DispStringLine_EN(LINE(4),(char *)test1);							
						lcd_para.amp+=0.1;
						if(lcd_para.amp>=3.4)lcd_para.amp=0;	
					}	
					break;
						
				case 3:
					if(flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						dac_pro();
						flag=0;
						sprintf(test1,"      ");
						NT35510_DispStringLine_EN(LINE(6),(char *)test1);	
						sprintf(test1,"  Wave_Out");
						NT35510_DispStringLine_EN(LINE(6),(char *)test1);	
					}
					else if(!flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						HAL_DAC_Stop_DMA(&hdac,DAC_CHANNEL_1);
						HAL_DAC_Stop_DMA(&hdac,DAC_CHANNEL_2);
						
						
//						Led_Off(Led_1);
						flag=1;
					}
					break;
			
			}
			Key[i].Key_Singleflag=0;
		}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////						
		if(Key[i].Key_Longflag==1)
		{
			switch(i)
			{
				case 0:
					if(flag&&lcd_para.wave==1)
					{		
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						sprintf(test1,"               ");
						NT35510_DispStringLine_EN(LINE(5),(char *)test1);
						lcd_para.duty+=10;
						if(lcd_para.duty>90)lcd_para.duty=10;
					}
					break;
				case 1:
					if(flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						sprintf(test1,"               ");
						NT35510_DispStringLine_EN(LINE(3),(char *)test1);							
						lcd_para.fre+=100;
						if(lcd_para.fre>1000000)
						{
							lcd_para.fre=100;
						}						
					}
					if(!flag)
					{
						if(lcd_para.autoadd_flag)lcd_para.autoadd_flag=0;
						else 
						{
							lcd_para.autoadd_flag=1;
							lcd_para.autotime=uwTick;
						}
					}
					break;
				case 2:
					if(flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						sprintf(test1,"               ");
						NT35510_DispStringLine_EN(LINE(4),(char *)test1);						
						lcd_para.amp+=0.1;
						if(lcd_para.amp>=3.4)lcd_para.amp=0;
					}						
					break;
				case 3:
					if(flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						dac_pro();
						flag=0;
						sprintf(test1,"      ");
						NT35510_DispStringLine_EN(LINE(6),(char *)test1);	
						sprintf(test1,"  Wave_Out");
						NT35510_DispStringLine_EN(LINE(6),(char *)test1);	
					}
					else if(!flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						HAL_DAC_Stop_DMA(&hdac,DAC_CHANNEL_1);
						HAL_DAC_Stop_DMA(&hdac,DAC_CHANNEL_2);
						
						
//						Led_Off(Led_1);
						flag=1;
					}
					break;
			
			}
			Key[i].Key_Longflag=0;
		}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
		if(Key[i].Key_Doubleflag==1)
		{
			switch(i)
			{
				case 0:
					if(flag)
					{			
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);						
						sprintf(test1,"               ");
						NT35510_DispStringLine_EN(LINE(2),(char *)test1);
						lcd_para.wave+=2;
						if(lcd_para.wave>=4)lcd_para.wave=0;
					}
					break;
				case 1:
					if(flag)
					{	
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						sprintf(test1,"               ");
						NT35510_DispStringLine_EN(LINE(3),(char *)test1);						
						lcd_para.fre+=200;
						if(lcd_para.fre>1000000)
						{
							lcd_para.fre=100;
						}
					}
					break;
				case 2:
					if(flag)
					{	
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						sprintf(test1,"               ");
						NT35510_DispStringLine_EN(LINE(4),(char *)test1);						
						lcd_para.amp+=0.2;
						if(lcd_para.amp>=3.4)lcd_para.amp=0;	
					}
					break;
				case 3:
					if(flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						dac_pro();
						flag=0;
						sprintf(test1,"      ");
						NT35510_DispStringLine_EN(LINE(6),(char *)test1);	
						sprintf(test1,"  Wave_Out");
						NT35510_DispStringLine_EN(LINE(6),(char *)test1);	
					}
					else if(!flag)
					{
						NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
						HAL_DAC_Stop_DMA(&hdac,DAC_CHANNEL_1);
						HAL_DAC_Stop_DMA(&hdac,DAC_CHANNEL_2);
						
						
//						Led_Off(Led_1);
						flag=1;
					}
					break;
			
			}
			Key[i].Key_Doubleflag=0;
		}
		
		
	}
	
	
	
	
}



