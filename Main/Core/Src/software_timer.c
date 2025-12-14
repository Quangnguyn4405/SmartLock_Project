/*
 * software_timer.c
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

/* Includes */
#include "software_timer.h"
#include "tim.h"

#include "led_7seg.h"

/* Variables */
uint8_t timer2_flag = 0;
uint16_t timer2_counter = 0;
uint16_t timer2_mul = 0;

uint8_t timer4_flag = 0;
uint16_t timer4_counter = 0;
uint16_t timer4_mul = 0;

/* Functions */

/**
 * @brief  	Init timer 2 interrupt
 * @param  	None
 * @retval 	None
 */
void timer2_init(void) {
    HAL_TIM_Base_Start_IT(&htim2);
}

/**
 * @brief  	Init timer 4 interrupt
 * @param  	None
 * @retval 	None
 */
void timer4_init(void) {
    HAL_TIM_Base_Start_IT(&htim4);
}

/**
 * @brief   Set duration of software timer 2
 * @param   ms Duration in milliseconds
 * @retval  None
 */
void timer2_set(int ms) {
    timer2_mul = ms / TIMER_CYCLE_2;
    timer2_counter = timer2_mul;
    timer2_flag = 0;
}

/**
 * @brief   Set duration of software timer 4
 * @param   ms Duration in milliseconds
 * @retval  None
 */
void timer4_set(int ms) {
    timer4_mul = ms / TIMER_CYCLE_4;
    timer4_counter = timer4_mul;
    timer4_flag = 0;
}

/**
 * @brief   Timer interrupt callback
 * @param   htim TIM Base handle
 * @note    This callback function is called by HAL
 * @retval  None
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    // Timer 2: Software timer for main loop tasks
    if (htim->Instance == TIM2) {
        if (timer2_counter > 0) {
            timer2_counter--;
            if (timer2_counter == 0) {
                timer2_flag = 1;
                timer2_counter = timer2_mul;
            }
        }
    }

    // Timer 4: LED 7-segment scanning (1ms)
    if (htim->Instance == TIM4) {
        if (timer4_counter > 0) {
            timer4_counter--;
            if (timer4_counter == 0) {
                timer4_flag = 1;
                timer4_counter = timer4_mul;
            }
        }

        // Scan LED 7-segment every 1ms
        led_7seg_display();
    }
}
