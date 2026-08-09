/**
 * @file    remote_flow.c
 * @brief   遥控流水灯状态机实现
 */
#include "remote_flow.h"
#include "led.h"
#include "stdbool.h"
#include "buzzer.h"

/* 全局信号，可在 main.c 手动赋值 0~3 切换模式 */
int signal = IDLE;

/* 计时器 */

void flow_timer_start(flow_timer_t *t, uint32_t ms)
{
    t->start_ms    = HAL_GetTick();
    t->duration_ms = ms;
    t->running     = 1U;
}

void flow_timer_stop(flow_timer_t *t)
{
    t->running = 0U;
}

uint8_t flow_timer_expired(flow_timer_t *t)
{
    if (t->running == 0U)
    {
        return 0U;
    }
    if ((HAL_GetTick() - t->start_ms) >= t->duration_ms)
    {
        t->start_ms = HAL_GetTick();   /* 重置计时器：周期触发 */
        return 1U;
    }
    return 0U;
}

/* 非阻塞状态机（参考reference 的 LED_FSM） */
static enum flow_mode current_mode_;       /* 当前正在播放的模式 */
static enum flow_mode target_mode_;        /* signal 对应的目标模式 */
static flow_timer_t  blink_timer_;         /* 模式内步进计时器 */
static flow_timer_t  buzzer_timer_;//蜂鸣器计时器
static uint16_t      buzzer_time_counter_ = 0U;
static uint16_t      led_mark = 0U;        /* 当前亮的 LED 掩码 */
static bool          is_entering_mode_ = true; /* 是否刚进入新模式，需要做进入动作 */

/* 状态机更新：每轮 while 调用一次，非阻塞 */
void remote_flow_run(void)
{
    /* 越界检查：signal 只在 0~3 有效 */
    if (signal < IDLE || signal >= (int)FLOW_MODE_COUNT)
    {
        return;
    }

    /* 立刻切换：每轮都读一次 signal，变了马上进入新模式，
     * 不需要等当前这一步播完 */
    target_mode_ = (enum flow_mode)signal;
    if (current_mode_ != target_mode_)
    {
        led_set_mask(LED_ALL, GPIO_PIN_RESET);   /* 切模式前先把四颗 LED 全灭 */
        buzzer_off();
        current_mode_ = target_mode_;
        is_entering_mode_ = true;
    }

    switch (current_mode_)
    {
    case IDLE:
        /* 空闲：四颗 LED 全灭，停在原地 */
        led_set_mask(LED_ALL, GPIO_PIN_RESET);
        buzzer_off();
        flow_timer_stop(&blink_timer_);
        flow_timer_stop(&buzzer_timer_);
        break;

    case FLOW_SEQ:
        /* 单灯流动：始终只有一颗灯亮，每 100ms 左移一颗 */
        if (is_entering_mode_)
        {
            flow_timer_start(&blink_timer_, 100U);
            is_entering_mode_ = false;
            led_mark = LED1_PIN;
            led_set_mask(led_mark, GPIO_PIN_SET);
        }
        if (flow_timer_expired(&blink_timer_))
        {
            led_set_mask(led_mark, GPIO_PIN_RESET);
            led_mark = (uint16_t)(led_mark << 1);
            if (led_mark > LED4_PIN)
            {
                led_mark = LED1_PIN;
            }
            led_set_mask(led_mark, GPIO_PIN_SET);
        }
        break;

    case FLOW_PAIR:
        /* 双灯流动：两颗一组，每 200ms 左移一组 */
        if (is_entering_mode_)
        {
            flow_timer_start(&blink_timer_, 200U);
            flow_timer_start(&buzzer_timer_, 100U);
            is_entering_mode_ = false;
            led_mark = LED1_PIN | LED2_PIN;
            led_set_mask(led_mark, GPIO_PIN_SET);
        }
        if (flow_timer_expired(&blink_timer_))
        {
            led_set_mask(led_mark, GPIO_PIN_RESET);
            led_mark = (uint16_t)(led_mark << 2);
            if (led_mark > (LED4_PIN | LED3_PIN))
            {
                led_mark = LED1_PIN | LED2_PIN;
            }
            led_set_mask(led_mark, GPIO_PIN_SET);
        }
        if (flow_timer_expired(&buzzer_timer_))
        {
            buzzer_time_counter_++;
            if (buzzer_time_counter_ > 3U)
            {
                buzzer_on();
                buzzer_time_counter_ = 0U;
            }
            else
            {
                buzzer_off();
            }
        }
        break;

    case FLOW_ALL:
        /* 一起亮灭：每 400ms 整体翻转 */
        if (is_entering_mode_)
        {
            flow_timer_start(&blink_timer_, 400U);
            flow_timer_start(&buzzer_timer_, 50U);
            is_entering_mode_ = false;
            led_mark = LED_ALL;
            led_set_mask(led_mark, GPIO_PIN_SET);
        }
        if (flow_timer_expired(&blink_timer_))
        {
            led_toggle_mask(led_mark);
        }
        if (flow_timer_expired(&buzzer_timer_))
        {
            buzzer_time_counter_++;
            if (buzzer_time_counter_ > 2U)
            {
                buzzer_on();
                buzzer_time_counter_ = 0U;
            }
            else
            {
                buzzer_off();
            }

        }
        break;

    default:
        break;
    }
}
