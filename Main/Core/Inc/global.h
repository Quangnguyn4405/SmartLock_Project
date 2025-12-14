/*
 * global.h
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

// Includes //
#include "main.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define PASSWORD_LENGTH         4           /* Độ dài mật khẩu */
#define MAX_WRONG_ATTEMPTS      3           /* Số lần nhập sai tối đa */
#define LOCKOUT_TIME_SEC        60          /* Thời gian khóa (giây) */
#define AUTO_LOCK_TIME_SEC      10          /* Tự động khóa sau (giây) */

/* Default password: "1234" */
#define DEFAULT_PASSWORD        "1234"


#define TICKS_PER_SECOND        1000        /* 1000 x 1ms = 1000ms */
#define TICKS_1MS               1
#define TICKS_10MS              10
#define TICKS_50MS              50
#define TICKS_100MS             100
#define TICKS_200MS             200
#define TICKS_500MS             500
#define TICKS_1SEC              1000


typedef enum {
    SYS_STATE_INIT = 0,         /* Khởi động hệ thống */
    SYS_STATE_LOCKED,           /* Đang khóa, chờ nhập password */
    SYS_STATE_ENTERING,         /* Đang nhập password */
    SYS_STATE_UNLOCKED,         /* Đã mở khóa */
    SYS_STATE_ERROR,            /* Nhập sai password */
    SYS_STATE_LOCKOUT,          /* Bị khóa do nhập sai quá nhiều */
    SYS_STATE_ALARM             /* Báo động */
} SystemState_t;

typedef enum {
    LOCK_CLOSED = 0,            /* Khóa đang đóng */
    LOCK_OPEN                   /* Khóa đang mở */
} LockStatus_t;


/* System state */
extern volatile SystemState_t g_systemState;
extern volatile LockStatus_t g_lockStatus;

/* Password */
extern char g_storedPassword[PASSWORD_LENGTH + 1];
extern char g_inputBuffer[PASSWORD_LENGTH + 1];
extern volatile uint8_t g_inputIndex;

/* Counters */
extern volatile uint8_t g_wrongAttempts;
extern volatile uint16_t g_lockoutCounter;
extern volatile uint16_t g_autoLockCounter;


void global_Init(void);
void global_ResetInput(void);
bool global_CheckPassword(void);
bool global_AddDigit(char c);
bool global_IsInputComplete(void);

#endif /* INC_GLOBAL_H_ */
