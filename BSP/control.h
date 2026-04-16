#ifndef __CONTROL_H
#define __CONTROL_H		

#include "main.h"

struct SWI
{
	int8_t PinState;
	int8_t JudgeStep;
	int8_t Flag;
};

void ReadKey(void);

void local0(void);
void local1(void);
void Reaction(void);
void sw_reac(void);
void KY_reac(void);

void signal_process(void);

#endif

