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

//enu定义三种模式
enum flow_mode
{
    FLOW_SEQ  = 0,   /* 逐个亮灭 */
    FLOW_PAIR = 1,   /* 两两亮灭 */
    FLOW_ALL  = 2,   /* 一起亮灭 */
};

/*全局信号，可在 main.c 手动赋值切换模式 */
extern int signal;

/* 状态机更新函数：每轮 while 循环调用一次，根据 signal 播放对应模式 */
void remote_flow_run(void);

#ifdef __cplusplus
}
#endif

#endif /* REMOTE_FLOW_H */
