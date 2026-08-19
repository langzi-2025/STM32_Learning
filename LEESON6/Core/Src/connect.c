//* 写通信的中断处理函数 //
#include "connect.h"
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart == &huart2)
  {
    HAL_UART_Transmit_IT(&huart2,data,datalen);
    HAL_UART_Receive_IT(&huart2,data,datalen);
  }
}