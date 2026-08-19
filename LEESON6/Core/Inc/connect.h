#ifndef __CONNECT_H__
#define __CONNECT_H__

#include "usart.h"

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);

static uint8_t datalen = 2;
static uint8_t data[2] = {0,0};

#endif /* __CONNECT_H__ */