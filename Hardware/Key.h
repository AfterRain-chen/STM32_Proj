#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

enum KeyEvent
{
    KEY_CLICK = 1,
    KEY_DOUBLE,
    KEY_LONG = 4
};
void Key_Init(void);
uint8_t Key_ReadPin(uint8_t Num);
uint8_t Key_GetNum(void);
void Key_Tick(void);

#endif //__KEY_H
