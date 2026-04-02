#ifndef _PWM_H
#define _PWM_H
#include "sys.h"
void Go_Onestep(void);
void turn_left(int angle);
void turn_right(int angle);
void Motor12_Init(void);
void ENCODER_L_Configuration(void);
void ENCODER_R_Configuration(void);
void TIM6_Init(u16 prd,u16 psc);

void fan_init(u16 arr,u16 psc);


#endif
