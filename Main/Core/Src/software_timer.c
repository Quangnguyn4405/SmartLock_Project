/*
 * software_timer.c
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#include "software_timer.h"

volatile uint16_t timer_flag[NUM_TIMERS];
volatile uint16_t timer_counter[NUM_TIMERS];

/**
 * @brief   Khởi tạo module software timer
 */
void softTimer_Init(void)
{
    for (uint8_t i = 0; i < NUM_TIMERS; i++) {
        timer_flag[i] = 0;
        timer_counter[i] = 0;
    }
}

/**
 * @brief   Đặt giá trị cho timer
 * @param   index: Chỉ số timer (0 đến NUM_TIMERS-1)
 * @param   value: Số tick (mỗi tick = TIMER_CYCLE_MS = 10ms)
 */
void setTimer(uint8_t index, uint16_t value)
{
    if (index < NUM_TIMERS) {
        timer_counter[index] = value;
        timer_flag[index] = 0;
    }
}

/**
 * @brief   Cập nhật tất cả timer
 * @note    Gọi hàm này mỗi 10ms từ TIM2 interrupt callback
 *
 *          main.c:
 *          void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
 *          {
 *              if (htim->Instance == TIM2) {
 *                  softTimer_Run();
 *              }
 *          }
 */
void softTimer_Run(void)
{
    for (uint8_t i = 0; i < NUM_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) {
                timer_flag[i] = 1;
            }
        }
    }
}
