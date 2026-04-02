#ifndef _SENSOR_H
#define _SENSOR_H
#include "sys.h"


void ADC_init(void);

void IR_GPIO_Config(void);
void filter(void);

void __irSendFreq (int8_t   __cNumber);
void __irCLose (int8_t   __cNumber);
void open_IR(void);
void close_IR(void);



#endif
