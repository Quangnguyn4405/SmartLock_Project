/*
 * button.c
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#include "button.h"
#include "main.h"
#include "spi.h"

static const char button_keymap[16] = {
    '1', '2', '3', 'A',   // Row 0
    '4', '5', '6', 'B',   // Row 1
    '7', '8', '9', 'C',   // Row 2
    '*', '0', '#', 'D'    // Row 3
};

/* Variables */
uint16_t button_count[16] = {0};
static uint16_t button_spi_buffer = 0x0000;
static char last_key = KEY_NONE;

/* Functions */

/**
 * @brief  Init matrix button
 */
void button_init(void) {
    HAL_GPIO_WritePin(BTN_LOAD_GPIO_Port, BTN_LOAD_Pin, GPIO_PIN_SET);

    // Clear all counts
    for (int i = 0; i < 16; i++) {
        button_count[i] = 0;
    }
    last_key = KEY_NONE;
}

/**
 * @brief  Scan matrix button
 * @note   Call every 50ms for debouncing
 */
void button_scan(void) {
    // Latch button states: LOW pulse on BTN_LOAD
    HAL_GPIO_WritePin(BTN_LOAD_GPIO_Port, BTN_LOAD_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BTN_LOAD_GPIO_Port, BTN_LOAD_Pin, GPIO_PIN_SET);

    // Read button states via SPI
    HAL_SPI_Receive(&hspi1, (uint8_t*)&button_spi_buffer, 2, 10);

    // Process button states
    // The 74HC165 outputs are mapped in a specific order
    int button_index = 0;
    uint16_t mask = 0x8000;

    last_key = KEY_NONE;  // Reset last key

    for (int i = 0; i < 16; i++) {
        // Remap index based on hardware wiring
        if (i >= 0 && i <= 3) {
            button_index = i + 4;       // 0-3 -> 4-7
        } else if (i >= 4 && i <= 7) {
            button_index = 7 - i;       // 4-7 -> 3-0
        } else if (i >= 8 && i <= 11) {
            button_index = i + 4;       // 8-11 -> 12-15
        } else {
            button_index = 23 - i;      // 12-15 -> 11-8
        }

        // Check button state (Active LOW)
        if (button_spi_buffer & mask) {
            // Button released
            button_count[button_index] = 0;
        } else {
            // Button pressed
            button_count[button_index]++;

            // Record first press
            if (button_count[button_index] == 1) {
                last_key = button_keymap[button_index];
            }
        }

        mask = mask >> 1;
    }
}

/**
 * @brief  Get the last pressed key
 * @return Character of the key ('0'-'9', 'A'-'D', '*', '#') or KEY_NONE
 */
char button_get_key(void) {
    char key = last_key;
    last_key = KEY_NONE;  // Clear after reading
    return key;
}

/**
 * @brief  Check if a specific button is pressed
 * @param  index Button index (0-15)
 * @return 1 if pressed, 0 if not
 */
uint8_t button_is_pressed(uint8_t index) {
    if (index > 15) return 0;
    return (button_count[index] == 1) ? 1 : 0;
}

/**
 * @brief  Check if a specific button is held for a duration
 * @param  index    Button index (0-15)
 * @param  duration Number of scan cycles (e.g., 40 = 2 seconds if scan every 50ms)
 * @return 1 if held for the duration, 0 if not
 */
uint8_t button_is_held(uint8_t index, uint16_t duration) {
    if (index > 15) return 0;
    return (button_count[index] == duration) ? 1 : 0;
}

/**
 * @brief  Clear all button counts
 */
void button_clear(void) {
    for (int i = 0; i < 16; i++) {
        button_count[i] = 0;
    }
    last_key = KEY_NONE;
}
