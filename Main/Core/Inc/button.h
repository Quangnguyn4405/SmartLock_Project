/*
 * button.h
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"
#include <stdbool.h>


#define KEY_NONE        0xFF    /* Không có phím nào */


/**
 * @brief   Khởi tạo module ma trận phím
 * @param   hspi: Pointer to SPI handle (SPI1)
 */
void button_Init(SPI_HandleTypeDef *hspi);

/**
 * @brief   Quét ma trận phím - gọi mỗi 10-20ms
 */
void button_Scan(void);

/**
 * @brief   Lấy phím vừa được nhấn (chỉ trả về 1 lần)
 * @retval  Ký tự phím ('0'-'9', 'A'-'D', '*', '#') hoặc KEY_NONE
 */
char button_GetKey(void);

/**
 * @brief   Kiểm tra có phím nào đang được nhấn giữ
 * @retval  true nếu có phím đang được nhấn
 */
bool button_IsPressed(void);

/**
 * @brief   Xóa buffer phím
 */
void button_Clear(void);

#endif /* INC_BUTTON_H_ */
