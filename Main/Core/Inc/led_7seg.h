/*
 * display.h
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#ifndef INC_LED_7SEG_H_
#define INC_LED_7SEG_H_

/* Includes */
#include "stdint.h"

/* Functions */

/**
 * @brief  Init LED 7-segment
 */
void led_7seg_init(void);

/**
 * @brief  Display a digit at a position of LED 7-segment
 * @param  num      Number to display (0-9)
 * @param  position Position (0-3, from left to right)
 * @param  show_dot Show decimal point (1: show, 0: hide)
 */
void led_7seg_set_digit(int num, int position, uint8_t show_dot);

/**
 * @brief  Control the colon LED (between digit 1 and 2)
 * @param  status   1: turn on, 0: turn off
 */
void led_7seg_set_colon(uint8_t status);

/**
 * @brief  Scan LED 7-segment (multiplexing)
 * @note   Must be called every 1ms in timer interrupt
 */
void led_7seg_display(void);

/**
 * @brief  Turn on debug LED (LED6, LED7, LED8)
 * @param  index    LED index (6, 7, or 8)
 */
void led_7seg_debug_turn_on(uint8_t index);

/**
 * @brief  Turn off debug LED (LED6, LED7, LED8)
 * @param  index    LED index (6, 7, or 8)
 */
void led_7seg_debug_turn_off(uint8_t index);

/**
 * @brief  Display a 4-digit number on LED 7-segment
 * @param  number   Number to display (0-9999)
 */
void led_7seg_set_number(int number);

/**
 * @brief  Clear all digits (turn off all segments)
 */
void led_7seg_clear(void);


#endif /* INC_DISPLAY_H_ */
