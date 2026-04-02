#ifndef __MAIN_H
#define __MAIN_H

#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "sram.h"
#include "malloc.h"
#include "led.h"
#include "timer.h"
#include "key.h"
#include "limits.h"
#include "beep.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "train.h"
#include "OLED.h"
#include "pwm.h"
#include "sensor.h"
#include "iic.h"

#include "Mouse_Drive.h"
#include "math.h"
#include "Mouse_Customer.h"
#include "Mouse_Drive_Init.h"
#include "Maze.h"
#include "maze_map.h"
#include "mouse_app.h"
#include "mouse_runtime.h"
#define TRUE 1

     #define FALSE 0


typedef struct
{

	u16 adc[6];
	u16 IR_adc[4];
	u16 Rout_adc;
	u16 Bat_v;
	
	int sp2;
	int sp3;

}WLMeter;
extern WLMeter meter;

extern uint8_t GucXStart;
extern uint8_t GucYStart;
extern uint8_t GucXGoal0;
extern uint8_t GucXGoal1;
extern uint8_t GucYGoal0;
extern uint8_t GucYGoal1;
extern MAZECOOR GmcCrossway[MAZETYPE * MAZETYPE];
extern float MouseCar_V;

void goalwall(void);
void floodwall(void);
void StartSave(void);
void StartGet(void);
void mouseSpurt_C(void);
int main_block(void);
int main_gpro(void);
int main_MPU6050(void);
bool wallsave(void);
bool wallget(void);

#endif 
