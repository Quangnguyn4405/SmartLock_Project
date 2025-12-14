/*
 * software_timer.h
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

/* Includes */
#include "stdint.h"

/* Defines */
#define TIMER_CYCLE_2   1   // TIM2 cycle in ms
#define TIMER_CYCLE_4   1   // TIM4 cycle in ms

/* Variables */
extern uint8_t timer2_flag;
extern uint8_t timer4_flag;

/* Functions */
extern void timer2_init(void);
extern void timer4_init(void);

extern void timer2_set(int ms);
extern void timer4_set(int ms);

#endif /* INC_SOFTWARE_TIMER_H_ */
