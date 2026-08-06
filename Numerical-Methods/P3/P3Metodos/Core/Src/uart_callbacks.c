#include "uart_callbacks.h"
#include "commander.h"
#include "main.h"

extern UART_HandleTypeDef huart2;

static uint8_t rx_byte;

void UART_StartRx(void) {
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == &huart2) {
        Commander_ProcessByte(rx_byte);
        // restart reception
        HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
    }
}
