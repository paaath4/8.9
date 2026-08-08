/**
 * @file    led.c
 * @brief   LED 驱动实现文件。
 */
#include "led.h"

/* 点亮 LED1 */
void led_on(uint8_t led_num)
{
    if(!IS_VALID_LED(led_num))//检查参数是否合法（是否为0，为0直接return返回，为1继续进行switch）
    {
        return;
    }
    switch(led_num)//确认参数合法之后,switch来通过led_num参数确定点亮哪个灯
    {
        case 1:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_3, GPIO_PIN_SET);
            break;
        case 2:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_4, GPIO_PIN_SET);
            break;
        case 3:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_5, GPIO_PIN_SET);
            break;
        case 4:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_6, GPIO_PIN_SET);
            break;
        default:
            break;
    }
}

/* 熄灭 LED1 */
void led_off(uint8_t led_num)
{
    if(!IS_VALID_LED(led_num))//检查参数是否合法（是否为0，为0直接return返回，为1继续进行switch）
    {
        return;
    }
    switch(led_num)//switch来通过led_num参数确定熄灭哪个灯
    {
        case 1:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_3, GPIO_PIN_RESET);
            break;
        case 2:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_4, GPIO_PIN_RESET);
            break;
        case 3:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_5, GPIO_PIN_RESET);
            break;
        case 4:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_6, GPIO_PIN_RESET);
            break;
        default:
            break;
    }
}

void led_on_flow(void)
{
    for(uint8_t i = 1U; i <= LED_COUNT; i++)
    {
        led_on(i);
        HAL_Delay(100U);
        led_off(i);
        HAL_Delay(100U);
    }
}//作业二：流水灯函数