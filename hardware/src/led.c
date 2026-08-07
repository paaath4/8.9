/**
 * @file    led.c
 * @brief   LED 驱动实现文件。
 */
#include "led.h"


/* 点亮 LED1—LED4 */
void led_on(uint8_t led_num)
{
    if(!IS_VALID_LED(led_num))//检查参数是否合法（是否为0，为0直接return返回，为1继续进行switch）
    {
        return;
    }
    switch(led_num)//确认参数合法之后,switch来通过led_num参数确定点亮哪个灯
    {
        case 0:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_3, GPIO_PIN_SET);
            break;
        case 1:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_4, GPIO_PIN_SET);
            break;
        case 2:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_5, GPIO_PIN_SET);
            break;
        case 3:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_6, GPIO_PIN_SET);
            break;
        default:
            break;
    }
}

/* 熄灭 LED1~LED4 */
void led_off(uint8_t led_num)
{
    if(!IS_VALID_LED(led_num))//检查参数是否合法（是否为0，为0直接return返回，为1继续进行switch）
    {
        return;
    }
    switch(led_num)//switch来通过led_num参数确定熄灭哪个灯
    {
        case 0:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_3, GPIO_PIN_RESET);
            break;
        case 1:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_4, GPIO_PIN_RESET);
            break;
        case 2:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_5, GPIO_PIN_RESET);
            break;
        case 3:
            HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_6, GPIO_PIN_RESET);
            break;
        default:
            break;
    }
}

void onebyone_led_on(void)
{
    static uint8_t led_num = 0U;

    led_on(led_num);
    HAL_Delay(250U);
    led_off(led_num);
    HAL_Delay(250U);
    led_num++;
    if(led_num >= LED_COUNT)
    {
        led_num = 0U;
    }
  
}//流水灯函数，从一号灯泡开始循环亮灯
