/*
 * display.h
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

#include "main.h"


/**
 * @brief   Khởi tạo module LED 7-segment
 * @param   hspi: Pointer to SPI handle (SPI1)
 */
void display_Init(SPI_HandleTypeDef *hspi);

/**
 * @brief   Cập nhật LED 7-segment - gọi liên tục để quét (mỗi 2-5ms)
 */
void display_Update(void);

/**
 * @brief   Hiển thị 1 ký tự trên digit cuối (bên phải)
 * @param   c: Ký tự cần hiển thị ('0'-'9', 'A'-'D', '*', '#')
 */
void display_ShowChar(char c);

/**
 * @brief   Hiển thị số 4 chữ số
 * @param   num: Số từ 0-9999
 */
void display_ShowNumber(uint16_t num);

/**
 * @brief   Xóa màn hình
 */
void display_Clear(void);


#endif /* INC_DISPLAY_H_ */
