/*
 * global.c
 *
 *  Created on: Dec 14, 2025
 *      Author: Admin
 */

#include "global.h"

/* System state */
volatile SystemState_t g_systemState = SYS_STATE_INIT;
volatile LockStatus_t g_lockStatus = LOCK_CLOSED;

/* Password management */
char g_storedPassword[PASSWORD_LENGTH + 1] = DEFAULT_PASSWORD;
char g_inputBuffer[PASSWORD_LENGTH + 1] = {0};
volatile uint8_t g_inputIndex = 0;

/* Security counters */
volatile uint8_t g_wrongAttempts = 0;
volatile uint16_t g_lockoutCounter = 0;
volatile uint16_t g_autoLockCounter = 0;

void global_Init(void)
{
    g_systemState = SYS_STATE_INIT;
    g_lockStatus = LOCK_CLOSED;

    strcpy(g_storedPassword, DEFAULT_PASSWORD);
    memset(g_inputBuffer, 0, sizeof(g_inputBuffer));
    g_inputIndex = 0;

    g_wrongAttempts = 0;
    g_lockoutCounter = 0;
    g_autoLockCounter = 0;
}

void global_ResetInput(void)
{
    memset(g_inputBuffer, 0, sizeof(g_inputBuffer));
    g_inputIndex = 0;
}

bool global_AddDigit(char c)
{
    if (g_inputIndex >= PASSWORD_LENGTH) {
        return false;
    }

    g_inputBuffer[g_inputIndex] = c;
    g_inputIndex++;
    g_inputBuffer[g_inputIndex] = '\0';

    return true;
}

bool global_IsInputComplete(void)
{
    return (g_inputIndex >= PASSWORD_LENGTH);
}

bool global_CheckPassword(void)
{
    return (strcmp(g_inputBuffer, g_storedPassword) == 0);
}
