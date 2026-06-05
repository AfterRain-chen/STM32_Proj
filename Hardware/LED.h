#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"
void LED_Init(void);
void LED_ON(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void LED_OFF(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void LED1_TURN(void);
void LED2_TURN(void);
	
#endif
