/**
 * @file    remote_flow.h
 * @brief   遥控流水灯状态机头文件。
 */

#ifndef REMOTE_FLOW_H
#define REMOTE_FLOW_H

#include "stm32h7xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 遥控流水灯模式 */
enum flow_mode
{
    IDLE            = 0,   /* 空闲：四颗 LED 全灭，停在原地 */
    FLOW_SEQ        = 1,   /* 逐个亮灭（单灯流动） */
    FLOW_PAIR       = 2,   /* 两两亮灭（双灯流动） */
    FLOW_ALL        = 3,   /* 一起亮灭 */
    FLOW_MODE_COUNT,       /* 模式总数，用于 signal 越界检查 */
};

/* 计时器结构体定义 */
typedef struct
{
    uint32_t start_ms;     /* 启动时记录的 HAL_GetTick() 时刻 */
    uint32_t duration_ms;  /* 持续时间（ms） */
    uint8_t  running;      /* 1=计时中，0=未启动或已停止 */
} flow_timer_t;


/* 启动计时器：记录当前时刻并开始计时 */
void flow_timer_start(flow_timer_t *t, uint32_t ms);

/* 停止计时器：置 running=0，后续查询不再到期 */
void flow_timer_stop(flow_timer_t *t);

/* 查询是否到期（与 reference 一致：到期自动重置 start_time，周期触发）：
 * 到期返回 1 并重置计时起点，只要不 flow_timer_stop() 就每隔 duration_ms 触发一次 */
uint8_t flow_timer_expired(flow_timer_t *t);

/*全局信号，可在 main.c 手动赋值 0~3 切换模式 */
extern int signal;

/* 状态机更新函数：每轮 while 循环调用一次，signal 一变立刻切换模式 */
void remote_flow_run(void);

#ifdef __cplusplus
}
#endif

#endif /* REMOTE_FLOW_H */
