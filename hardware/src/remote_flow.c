/**
 * @file    remote_flow.c
 * @brief   遥控流水灯状态机实现文件
 *          根据全局信号 signal切换三种流水灯模式
 */
#include "remote_flow.h"
#include "led.h"

/* 默认逐个亮灭 */
int signal = FLOW_SEQ;

/* 亮灭延时 */
#define STEP_MS 200U

/* 模式一：逐个亮灭 */
static void flow_seq(void)
{
    const uint16_t pin[LED_COUNT] = { LED1_PIN, LED2_PIN, LED3_PIN, LED4_PIN };

    for (uint8_t i = 0U; i < LED_COUNT; i++)
    {
        led_set_mask(pin[i], GPIO_PIN_SET);   /* 点亮当前这一颗 */
        HAL_Delay(STEP_MS);
        led_set_mask(pin[i], GPIO_PIN_RESET); /* 熄灭当前这一颗 */
        HAL_Delay(STEP_MS);
    }
}

/* 模式二：两两亮灭*/
static void flow_pair(void)
{
    led_set_mask(LED_LEFT, GPIO_PIN_SET);   /* 左两颗亮 */
    HAL_Delay(STEP_MS);
    led_set_mask(LED_LEFT, GPIO_PIN_RESET); /* 左两颗灭 */
    HAL_Delay(STEP_MS);

    led_set_mask(LED_RIGHT, GPIO_PIN_SET);   /* 右两颗亮 */
    HAL_Delay(STEP_MS);
    led_set_mask(LED_RIGHT, GPIO_PIN_RESET); /* 右两颗灭 */
    HAL_Delay(STEP_MS);
}

/* 模式三：一起亮灭 */
static void flow_all(void)
{
    led_set_mask(LED_ALL, GPIO_PIN_SET);   /* 四颗一起亮 */
    HAL_Delay(STEP_MS);
    led_set_mask(LED_ALL, GPIO_PIN_RESET); /* 四颗一起灭 */
    HAL_Delay(STEP_MS);
}

/* 状态机更新：读一次 signal，切到对应模式播放一轮 */
void remote_flow_run(void)
{
    switch (signal)
    {
        case FLOW_SEQ:
            flow_seq();
            break;
        case FLOW_PAIR:
            flow_pair();
            break;
        case FLOW_ALL:
            flow_all();
            break;
        default:
            break;
    }
}
