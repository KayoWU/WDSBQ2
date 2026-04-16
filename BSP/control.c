#include "control.h"
#include "bsp_nt35510_lcd.h"
#include "lcd.h"
#include "key.h"
#include "signal.h"
#include "disp.h"
#include "ad9226.h"

#include "osc.h"
#include "osc_ui.h"

extern void osc_thread(void);

struct SWI SW[4]={{0,0,1},{1,0,0},{1,0,0},{1,0,0}};
extern struct Keys Key[];
extern int mode;
extern int8_t X_mode;
extern int8_t Y_mode;


extern uint32_t AD9226_Rec_Buf[];
//extern volatile int8_t flag_ad;
extern TIM_HandleTypeDef htim1;

void ReadKey()
{
	SW[0].PinState=HAL_GPIO_ReadPin(K0_GPIO_Port,K0_Pin);
	
//	//通过mode控制KeyFlag信号源
//	if(mode==1)
//	{
//		SW[1].PinState=HAL_GPIO_ReadPin(K1_GPIO_Port,K1_Pin);
//		SW[2].PinState=HAL_GPIO_ReadPin(K2_GPIO_Port,K2_Pin);
//		SW[3].PinState=HAL_GPIO_ReadPin(K3_GPIO_Port,K3_Pin);
//	}
}

void sw_reac()
{
	if(SW[0].Flag==1)
	{
		mode=(mode+1)%2;
		if(mode==1)
		{
//			interface_init();
			mycreate_grid_data();//4
			myosc_create_ui();//5
			myosc_thead_init();//9
		}
		else
		{
			LCD_SetColors(WHITE,BLACK);
			LCD_SetFont(&Font24x48);
			NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);	/* 清屏，显示全黑 */   
		}
		SW[0].Flag=0;
	}
}

void Reaction(void)
{
	switch(mode)
	{
		case 0:
			local0();
			break;
		case 1:
//			local1();
//			KY_reac();
			osc_thread();
			mesure();
			break;
	}
}

void local0()
{
	key_pro();
	lcd_pro();
}


void signal_process(void)
{
	signal_sample();
	grid();
	plot_line();
}

void local1()
{
	KY_reac();
//	BRK();
	
//	signal_sample();
	AD9226_process();
	x_ruler();
	y_ruler();
	mesure();
	

	
//	grid();
//	plot_line();
}



void KY_reac()
{
	for(int i=0;i<4;i++)
	{
		if(Key[i].Key_Singleflag==1)
		{
//			mycreate_grid_data();//4
//			myosc_create_ui();//5
//			myosc_thead_init();//9
			switch(i)
			{	
				case 0:
					X_mode=(X_mode+1)%2;
					break;
				case 1:
					if(Y_mode==1)
					{
						Y_mode=5;
					}
					else
					{
						Y_mode=1;
					}
					break;
				case 2:
					
					break;
						
				case 3:
					
					break;
			
			}
			Key[i].Key_Singleflag=0;
		}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////						
		if(Key[i].Key_Longflag==1)
		{
			Key[i].Key_Longflag=0;
		}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
		if(Key[i].Key_Doubleflag==1)
		{
			Key[i].Key_Doubleflag=0;
		}
	}
}

