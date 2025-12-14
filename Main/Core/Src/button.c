/*
 * button.c
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#include "button.h"

#define NUM_ROWS            4
#define NUM_COLS            4
#define DEBOUNCE_COUNT      3   /* Số lần đọc liên tiếp để xác nhận */

static SPI_HandleTypeDef *hSpi = NULL;

/* Keymap: Ánh xạ [row][col] -> ký tự */
static const char KEYMAP[NUM_ROWS][NUM_COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

/* State variables */
static char lastKey = KEY_NONE;         /* Phím đọc được lần trước */
static char currentKey = KEY_NONE;      /* Phím đang được nhấn */
static char pressedKey = KEY_NONE;      /* Phím đã xác nhận (để user đọc) */
static uint8_t debounceCounter = 0;     /* Bộ đếm debounce */
static bool keyReady = false;           /* Có phím mới chưa đọc */

/**
 * @brief   Quét và tìm phím đang được nhấn
 * @retval  Ký tự phím hoặc KEY_NONE
 */
static char button_ScanMatrix(void)
{
    uint8_t rowPattern;
    uint8_t colData;

    for (uint8_t row = 0; row < NUM_ROWS; row++) {
        rowPattern = ~(1 << row) & 0x0F;

        /* Gửi row pattern qua SPI MOSI đến 74HC595 */
        HAL_SPI_Transmit(hSpi, &rowPattern, 1, HAL_MAX_DELAY);

        /* Pulse LOAD để load data vào shift register đọc */
        HAL_GPIO_WritePin(BTN_LOAD_GPIO_Port, BTN_LOAD_Pin, GPIO_PIN_RESET);
        for (volatile int i = 0; i < 10; i++);
        HAL_GPIO_WritePin(BTN_LOAD_GPIO_Port, BTN_LOAD_Pin, GPIO_PIN_SET);

        /* Đọc column data qua SPI MISO */
        colData = 0xFF;
        HAL_SPI_Receive(hSpi, &colData, 1, HAL_MAX_DELAY);
        for (uint8_t col = 0; col < NUM_COLS; col++) {
            if (!(colData & (1 << col))) {
                return KEYMAP[row][col];
            }
        }
    }

    return KEY_NONE;
}

void button_Init(SPI_HandleTypeDef *hspi)
{
    hSpi = hspi;

    lastKey = KEY_NONE;
    currentKey = KEY_NONE;
    pressedKey = KEY_NONE;
    debounceCounter = 0;
    keyReady = false;

    /* Set BTN_LOAD high */
    HAL_GPIO_WritePin(BTN_LOAD_GPIO_Port, BTN_LOAD_Pin, GPIO_PIN_SET);
}

void button_Scan(void)
{
    if (hSpi == NULL) return;
    char scannedKey = button_ScanMatrix();
    if (scannedKey == currentKey) {
        if (debounceCounter < DEBOUNCE_COUNT) {
            debounceCounter++;
        }
    } else {
        /* Phím khác, reset */
        currentKey = scannedKey;
        debounceCounter = 0;
    }

    /* Kiểm tra đã debounce đủ chưa */
    if (debounceCounter >= DEBOUNCE_COUNT) {
        if (currentKey != KEY_NONE && lastKey == KEY_NONE) {
            pressedKey = currentKey;
            keyReady = true;
        }
        lastKey = currentKey;
    }
}

char button_GetKey(void)
{
    if (keyReady) {
        keyReady = false;
        return pressedKey;
    }
    return KEY_NONE;
}

bool button_IsPressed(void)
{
    return (currentKey != KEY_NONE && debounceCounter >= DEBOUNCE_COUNT);
}

void button_Clear(void)
{
    keyReady = false;
    pressedKey = KEY_NONE;
}
