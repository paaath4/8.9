/**
 * @file    led.h
 * @brief   LED 驱动头文件。
 *          头文件放声明和宏，具体实现放在 led.c。
 */
#ifndef LED_H
#define LED_H

#include "stm32h7xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 宏定义：给 LED 使用的端口和引脚起名字 */
#define LED_GPIO_PORT GPIOB
#define LED1_PIN      GPIO_PIN_3
#define LED2_PIN      GPIO_PIN_4
#define LED3_PIN      GPIO_PIN_5
#define LED4_PIN      GPIO_PIN_6
#define LED_COUNT     4
#define IS_VALID_LED(id) ( (id) <= LED_COUNT && (id) >= 1U )//宏定义函数检查参数是否合法，id在有效范围内返回真，否则返回假

typedef struct
{
    uint16_t led_num;
    uint16_t on_ms;
    uint16_t off_ms;
  
} alarm_config;
//定义结构体alarm_config

void led_flow_run(alarm_config cfg);

/* 种子工程先提供无参数版本，只操作 LED1；题目 1 将其扩展为带编号参数版本 */


#ifdef __cplusplus
}
#endif

#endif /* LED_H */
