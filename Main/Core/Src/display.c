/*
 * display.c
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#include "display.h"

#define SEG_A       0x01
#define SEG_B       0x02
#define SEG_C       0x04
#define SEG_D       0x08
#define SEG_E       0x10
#define SEG_F       0x20
#define SEG_G       0x40
#define SEG_DP      0x80

/* Segment patterns */
static const uint8_t SEGMENTS[] = {
    /* 0-9 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,          /* 0 */
    SEG_B | SEG_C,                                          /* 1 */
    SEG_A | SEG_B | SEG_D | SEG_E | SEG_G,                  /* 2 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_G,                  /* 3 */
    SEG_B | SEG_C | SEG_F | SEG_G,                          /* 4 */
    SEG_A | SEG_C | SEG_D | SEG_F | SEG_G,                  /* 5 */
    SEG_A | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G,          /* 6 */
    SEG_A | SEG_B | SEG_C,                                  /* 7 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G,  /* 8 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_F | SEG_G,          /* 9 */
    /* A-F (index 10-15) */
    SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G,          /* A */
    SEG_C | SEG_D | SEG_E | SEG_F | SEG_G,                  /* B */
    SEG_A | SEG_D | SEG_E | SEG_F,                          /* C */
    SEG_B | SEG_C | SEG_D | SEG_E | SEG_G,                  /* D */
    SEG_A | SEG_D | SEG_E | SEG_F | SEG_G,                  /* E */
    SEG_A | SEG_E | SEG_F | SEG_G                           /* F */
};

#define PATTERN_DASH    SEG_G                               /* - */
#define PATTERN_EQUAL   (SEG_D | SEG_G)                     /* = */
#define PATTERN_EMPTY   0x00                                /* (blank) */

static SPI_HandleTypeDef *hSpi = NULL;

#define NUM_DIGITS      4
static uint8_t displayBuffer[NUM_DIGITS] = {0};  /* Segment data cho 4 digit */
static uint8_t currentDigit = 0;                 /* Digit đang quét */

static const uint8_t DIGIT_SELECT[NUM_DIGITS] = {
    0x01,   /* Digit 0 - trái nhất */
    0x02,   /* Digit 1 */
    0x04,   /* Digit 2 */
    0x08    /* Digit 3 - phải nhất */
};

/**
 * @brief   Gửi data ra 74HC595 và latch
 */
static void display_SendData(uint8_t segments, uint8_t digitSel)
{
    uint8_t data[2];

    /* Byte 0: Segment data (a-g, dp) */
    data[0] = segments;

    /* Byte 1: Digit select */
    data[1] = digitSel;

    /* Gửi qua SPI */
    HAL_SPI_Transmit(hSpi, data, 2, HAL_MAX_DELAY);

    /* Pulse LATCH để xuất data ra LED */
    HAL_GPIO_WritePin(LD_LATCH_GPIO_Port, LD_LATCH_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LD_LATCH_GPIO_Port, LD_LATCH_Pin, GPIO_PIN_RESET);
}

/**
 * @brief   Chuyển ký tự thành segment pattern
 */
static uint8_t display_CharToSegment(char c)
{
    if (c >= '0' && c <= '9') {
        return SEGMENTS[c - '0'];
    }
    else if (c >= 'A' && c <= 'F') {
        return SEGMENTS[10 + (c - 'A')];
    }
    else if (c >= 'a' && c <= 'f') {
        return SEGMENTS[10 + (c - 'a')];
    }
    else if (c == '*' || c == '-') {
        return PATTERN_DASH;
    }
    else if (c == '#' || c == '=') {
        return PATTERN_EQUAL;
    }
    else {
        return PATTERN_EMPTY;
    }
}

void display_Init(SPI_HandleTypeDef *hspi)
{
    hSpi = hspi;

    /* Clear buffer */
    for (uint8_t i = 0; i < NUM_DIGITS; i++) {
        displayBuffer[i] = PATTERN_EMPTY;
    }
    currentDigit = 0;

    /* LATCH pin low */
    HAL_GPIO_WritePin(LD_LATCH_GPIO_Port, LD_LATCH_Pin, GPIO_PIN_RESET);
}

void display_Update(void)
{
    if (hSpi == NULL) return;

    /* Gửi segment data và chọn digit */
    display_SendData(displayBuffer[currentDigit], DIGIT_SELECT[currentDigit]);

    /* Chuyển sang digit tiếp theo */
    currentDigit = (currentDigit + 1) % NUM_DIGITS;
}

void display_ShowChar(char c)
{
    /* Dịch các digit sang trái */
    for (uint8_t i = 0; i < NUM_DIGITS - 1; i++) {
        displayBuffer[i] = displayBuffer[i + 1];
    }

    /* Đặt ký tự mới vào digit cuối (bên phải) */
    displayBuffer[NUM_DIGITS - 1] = display_CharToSegment(c);
}

void display_ShowNumber(uint16_t num)
{
    if (num > 9999) num = 9999;

    displayBuffer[0] = SEGMENTS[(num / 1000) % 10];
    displayBuffer[1] = SEGMENTS[(num / 100) % 10];
    displayBuffer[2] = SEGMENTS[(num / 10) % 10];
    displayBuffer[3] = SEGMENTS[num % 10];

    /* Xóa leading zeros */
    if (num < 1000) displayBuffer[0] = PATTERN_EMPTY;
    if (num < 100)  displayBuffer[1] = PATTERN_EMPTY;
    if (num < 10)   displayBuffer[2] = PATTERN_EMPTY;
}

void display_Clear(void)
{
    for (uint8_t i = 0; i < NUM_DIGITS; i++) {
        displayBuffer[i] = PATTERN_EMPTY;
    }
}
