/*
 * software_timer.h
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

/// Includes//
#include "main.h"

// Exported defines//
#define TIMER_CYCLE_MS      1       /* Chu kỳ timer cơ bản (ms) */
#define NUM_TIMERS          10      /* Số lượng software timer */

/* Timer index definitions */
#define TIMER_BTN_SCAN      0       /* Timer quét ma trận phím */
#define TIMER_LED_DISPLAY   1       /* Timer quét LED 7-segment */
#define TIMER_BUZZER        2       /* Timer buzzer */
#define TIMER_LCD           3       /* Timer LCD update */
#define TIMER_FSM           4       /* Timer FSM */
#define TIMER_AUTO_LOCK     5       /* Timer tự động khóa */
#define TIMER_LOCKOUT       6       /* Timer lockout */
#define TIMER_BLINK         7       /* Timer nhấp nháy */
#define TIMER_GENERAL       8       /* Timer đa dụng */
#define TIMER_COUNTDOWN     9       /* Timer đếm ngược */

// Exported types//
/* None */

// Exported variables //
extern volatile uint16_t timer_flag[NUM_TIMERS];
extern volatile uint16_t timer_counter[NUM_TIMERS];

// Exported functions //

/**
 * @brief   Khởi tạo module software timer
 */
void softTimer_Init(void);

void setTimer(uint8_t index, uint16_t value);

void softTimer_Run(void);


#endif /* INC_SOFTWARE_TIMER_H_ */
