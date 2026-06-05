#include "LED.h"                  // Device header

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = (uint16_t)0x0006;  //0000 0000 0000 0110                          
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_SetBits(GPIOA, GPIO_Pin_1 | GPIO_Pin_2);
}

void LED_ON(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	GPIO_WriteBit(GPIOx, GPIO_Pin, (BitAction)0);
}
    
void LED_OFF(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	GPIO_WriteBit(GPIOx, GPIO_Pin, (BitAction)1);
}

void LED1_TURN(void)
{
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_1) == 1)
	{
		GPIO_WriteBit(GPIOA, GPIO_Pin_1, (BitAction)0);
	}
	else
	{
		GPIO_WriteBit(GPIOA, GPIO_Pin_1, (BitAction)1);
	}
}

void LED2_TURN(void)
{
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == 1)
	{
		GPIO_WriteBit(GPIOA, GPIO_Pin_2, (BitAction)0);
	}
	else
	{
		GPIO_WriteBit(GPIOA, GPIO_Pin_2, (BitAction)1);
	}
}
		
