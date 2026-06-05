#include "stm32f10x.h"
#include "Delay.h"
#include "Key.h"
#include "OLED.h"
#include "Timer.h"

int main()
{
    OLED_Init();
    Key_Init();
	Timer_Init();
	
//	OLED_ShowNum(0, 0, 334, 3);
//	OLED_ShowChar(16, 8, 'C');
//	OLED_ShowString(32, 0, "HOEGN0");
	while (1)
    {
        OLED_Update();
		Delay_ms(500);
		//OLED_ReverseArea(0, 0, 8, 16);
		//OLED_DrawPoint(8, 63);
	}
}


void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		Key_Tick();
	}
	TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
}
