/*
 * button.h
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

/* Includes */
#include <stdint.h>

/* Defines */
#define KEY_NONE    '\0'

/* Variables */
extern uint16_t button_count[16];

/* Functions */

/**
 * @brief  Init matrix button
 */
void button_init(void);

/**
 * @brief  Scan matrix button
 * @note   Call every 50ms for debouncing
 */
void button_scan(void);

/**
 * @brief  Get the last pressed key
 * @return Character of the key ('0'-'9', 'A'-'D', '*', '#') or KEY_NONE
 */
char button_get_key(void);

/**
 * @brief  Check if a specific button is pressed
 * @param  index Button index (0-15)
 * @return 1 if pressed, 0 if not
 */
uint8_t button_is_pressed(uint8_t index);

/**
 * @brief  Check if a specific button is held for a duration
 * @param  index    Button index (0-15)
 * @param  duration Number of scan cycles (e.g., 40 = 2 seconds if scan every 50ms)
 * @return 1 if held for the duration, 0 if not
 */
uint8_t button_is_held(uint8_t index, uint16_t duration);

/**
 * @brief  Clear all button counts
 */
void button_clear(void);

#endif /* INC_BUTTON_H_ */
