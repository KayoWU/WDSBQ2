#ifndef _KEY_H
#define _KEY_H
#include "main.h"
#include <stdbool.h>

struct Keys{
	bool Key_Status;
	bool Key_Singleflag;
	bool Key_Longflag;
	bool Key_Doubleflag;
	uint8_t Key_Clickstatus;
  uint32_t Key_Clicktime;
	uint8_t Key_Doublestatus;
	uint32_t Key_Doubletime;
};
extern struct Keys Key[4];
extern uint8_t flag;
void key_pro(void);


#endif 
