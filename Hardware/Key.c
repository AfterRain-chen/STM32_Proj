#include "Key.h"
#include "Delay.h"
#include "OLED.h"

#define KEYNUM 4
// uint8_t Key_Num[KEYNUM + 1];
uint16_t Key_Pin[KEYNUM + 1];
uint8_t Key_Event[KEYNUM + 1];

void Key_Init(void)
{
    // 初始化按键
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 将按键映射到数组，方便外部调用，不用关心具体是哪个引脚
    Key_Pin[1] = GPIO_Pin_11;
    Key_Pin[2] = GPIO_Pin_12;
    Key_Pin[3] = GPIO_Pin_13;
    Key_Pin[4] = GPIO_Pin_14;
}

/** @brief 读取指定按键引脚电平函数
 *  @param Num指定按键编码
 *  @retval 返回指定按键的引脚电平
 */

uint8_t Key_ReadPin(uint8_t Num)
{
    if (Num >= 1 && Num <= KEYNUM)
    {
        return GPIO_ReadInputDataBit(GPIOB, Key_Pin[Num]);
    }
    return 1;
}

uint8_t Key_GetNum(void)
{
    uint8_t KeyNum;
    if (!GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11))
    {
        Delay_ms(20); // 延迟20ms过滤按键抖动
        while (!GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11))
        {
            Delay_ms(20);
        }
        KeyNum = 1;
        //    }
        //    if (!GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11))
        //    {
        //        Delay_ms(20); // 延迟20ms过滤按键抖动
        //        while (!GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11))
        //        {
        //            Delay_ms(20);
        //        }
        //        KeyNum = 11;
    }
    return KeyNum;
}

// 状态机实现按键事件判别，四个按键分别判别，三种状态：单击，双击，长按
void Key_Tick(void)
{
    static uint8_t IRCount;
    static uint8_t Status[KEYNUM + 1];    // 状态机
    static uint8_t PrevState[KEYNUM + 1]; // 每个按键的前后状态
    static uint8_t CurrState[KEYNUM + 1];
    static uint8_t Key_Time[KEYNUM + 1]; // 按键按下的事件，由此区分长按,单击,双击
    uint8_t i;

    IRCount++;
    if (IRCount >= 20)
    {
		IRCount = 0;
        for (i = 0; i <= KEYNUM; i++)
        {
            PrevState[i] = CurrState[i];   // 保存上次状态
            CurrState[i] = Key_ReadPin(i); // 保存本次状态

            switch (Status[i])
            {
                case 0:
                {
                    if (PrevState[i] == 1 && CurrState[i] == 0)
                    {
                        Status[i] = 1;
                        Key_Time[i] = 0;
                    }
                    break;
                }
                case 1:
                {
                    Key_Time[i]++;
                    if (Key_Time[i] >= 50)
                    {
                        Status[i] = 0;
                        Key_Event[i] = KEY_LONG;
                        OLED_ShowNum(0, 0, i, 1);
                        OLED_ShowString(0, 16, "LONG");
                    }
                    if (PrevState[i] == 0 && CurrState[i] == 1)
                    {
                        Status[i] = 2;
                        Key_Time[i] = 0;
                    }
                    break;
                }

                case 2:
                {
                    Key_Time[i]++;
                    if (Key_Time[i] > 10)
                    {
                        Status[i] = 0;
                        Key_Event[i] = KEY_CLICK;
                        OLED_ShowNum(16, 0, i, 1);
                        OLED_ShowString(16, 16, "SINGLE CLICK");
                    }
                    if (PrevState[i] == 0 && CurrState[i] == 1)
                    {
                        Status[i] = 0;
                        Key_Event[i] = KEY_DOUBLE;
                        OLED_ShowNum(32, 0, i, 1);
                        OLED_ShowString(32, 16, "DOUBLE CLICK");
                    }
                    Key_Event[i] = KEY_DOUBLE;
                    break;
                }
            }
        }
    }
}
