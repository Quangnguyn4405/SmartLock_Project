/*
 * display.c
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#include "led_7seg.h"
#include "main.h"
#include "spi.h"

/* Private variables */
static uint8_t led_7seg[4] = { 0xFF, 0xFF, 0xFF, 0xFF };  // All segments OFF initially

/*
 * Segment encoding for digits 0-9 (Active LOW - Common Anode)
 * Bit order: dp g f e d c b a
 * 0 = segment ON, 1 = segment OFF
 *
 * Digit 0: a,b,c,d,e,f ON  = 0b00000011 = 0x03
 * Digit 1: b,c ON          = 0b10011111 = 0x9F
 * Digit 2: a,b,d,e,g ON    = 0b00100101 = 0x25
 * Digit 3: a,b,c,d,g ON    = 0b00001101 = 0x0D
 * Digit 4: b,c,f,g ON      = 0b10011001 = 0x99
 * Digit 5: a,c,d,f,g ON    = 0b01001001 = 0x49
 * Digit 6: a,c,d,e,f,g ON  = 0b01000001 = 0x41
 * Digit 7: a,b,c ON        = 0b00011111 = 0x1F
 * Digit 8: all ON          = 0b00000001 = 0x01
 * Digit 9: a,b,c,d,f,g ON  = 0b00001001 = 0x09
 */
static uint8_t led_7seg_map_of_output[10] = {
    0x03,   // 0
    0x9F,   // 1
    0x25,   // 2
    0x0D,   // 3
    0x99,   // 4
    0x49,   // 5
    0x41,   // 6
    0x1F,   // 7
    0x01,   // 8
    0x09    // 9
};

/* Character encoding for A-F, -, blank */
static uint8_t led_7seg_char_map[] = {
    0x11,   // A (index 0)
    0xC1,   // b (index 1)
    0x63,   // C (index 2)
    0x85,   // d (index 3)
    0x61,   // E (index 4)
    0x71,   // F (index 5)
    0xFD,   // - (index 6)
    0xFF,   // blank (index 7)
};

static uint16_t led_7seg_index = 0;
static uint16_t spi_buffer = 0xFFFF;  // All OFF initially

/* Functions */

/**
 * @brief  Init LED 7-segment
 */
void led_7seg_init(void) {
    HAL_GPIO_WritePin(LD_LATCH_GPIO_Port, LD_LATCH_Pin, GPIO_PIN_SET);

    // Clear all digits
    for (int i = 0; i < 4; i++) {
        led_7seg[i] = 0xFF;  // All segments OFF
    }
    spi_buffer = 0xFFFF;
}

/**
 * @brief  Scan LED 7-segment (multiplexing)
 * @note   Must be called every 1ms in timer interrupt
 */
void led_7seg_display(void) {
    // Clear digit select bits, keep other bits
    spi_buffer &= 0x00FF;

    // Set segment data (high byte)
    spi_buffer |= (uint16_t)led_7seg[led_7seg_index] << 8;

    // Set digit select (low byte) - Active LOW
    switch (led_7seg_index) {
    case 0:  // Digit 0 (leftmost)
        spi_buffer |= 0x00B0;   // Turn OFF digits 1,2,3
        spi_buffer &= 0xFFBF;   // Turn ON digit 0 (bit 6 = 0)
        break;
    case 1:  // Digit 1
        spi_buffer |= 0x00D0;   // Turn OFF digits 0,2,3
        spi_buffer &= 0xFFDF;   // Turn ON digit 1 (bit 5 = 0)
        break;
    case 2:  // Digit 2
        spi_buffer |= 0x00E0;   // Turn OFF digits 0,1,3
        spi_buffer &= 0xFFEF;   // Turn ON digit 2 (bit 4 = 0)
        break;
    case 3:  // Digit 3 (rightmost)
        spi_buffer |= 0x0070;   // Turn OFF digits 0,1,2
        spi_buffer &= 0xFF7F;   // Turn ON digit 3 (bit 7 = 0)
        break;
    default:
        break;
    }

    // Move to next digit
    led_7seg_index = (led_7seg_index + 1) % 4;

    // Send data via SPI
    // LATCH sequence: LOW -> Transmit -> HIGH
    HAL_GPIO_WritePin(LD_LATCH_GPIO_Port, LD_LATCH_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, (uint8_t*)&spi_buffer, 2, 1);
    HAL_GPIO_WritePin(LD_LATCH_GPIO_Port, LD_LATCH_Pin, GPIO_PIN_SET);
}

/**
 * @brief  Display a digit at a position of LED 7-segment
 * @param  num      Number to display (0-9)
 * @param  position Position (0-3, from left to right)
 * @param  show_dot Show decimal point (1: show, 0: hide)
 */
void led_7seg_set_digit(int num, int position, uint8_t show_dot) {
    if (position < 0 || position > 3) return;

    if (num >= 0 && num <= 9) {
        led_7seg[position] = led_7seg_map_of_output[num];
        if (show_dot) {
            led_7seg[position] &= 0xFE;  // Turn ON dp (bit 0 = 0)
        }
    }
}

/**
 * @brief  Control the colon LED (between digit 1 and 2)
 * @param  status   1: turn on, 0: turn off
 */
void led_7seg_set_colon(uint8_t status) {
    if (status == 1)
        spi_buffer &= ~(1 << 3);  // Turn ON (Active LOW)
    else
        spi_buffer |= (1 << 3);   // Turn OFF
}

/**
 * @brief  Turn on debug LED (LED6, LED7, LED8)
 * @param  index    LED index (6, 7, or 8)
 */
void led_7seg_debug_turn_on(uint8_t index) {
    if (index >= 6 && index <= 8) {
        spi_buffer |= 1 << (index - 6);  // Note: might be inverted, check hardware
    }
}

/**
 * @brief  Turn off debug LED (LED6, LED7, LED8)
 * @param  index    LED index (6, 7, or 8)
 */
void led_7seg_debug_turn_off(uint8_t index) {
    if (index >= 6 && index <= 8) {
        spi_buffer &= ~(1 << (index - 6));
    }
}

/**
 * @brief  Display a 4-digit number on LED 7-segment
 * @param  number   Number to display (0-9999)
 */
void led_7seg_set_number(int number) {
    if (number < 0) number = 0;
    if (number > 9999) number = 9999;

    led_7seg_set_digit((number / 1000) % 10, 0, 0);
    led_7seg_set_digit((number / 100) % 10, 1, 0);
    led_7seg_set_digit((number / 10) % 10, 2, 0);
    led_7seg_set_digit(number % 10, 3, 0);
}

/**
 * @brief  Clear all digits (turn off all segments)
 */
void led_7seg_clear(void) {
    for (int i = 0; i < 4; i++) {
        led_7seg[i] = 0xFF;  // All segments OFF
    }
}
