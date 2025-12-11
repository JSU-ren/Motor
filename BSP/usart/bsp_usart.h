#ifndef __BSP_USART_H
#define __BSP_USART_H

#include "stm32f4xx.h"
#include <stdio.h>

// USART1 引脚定义 (PA9-TX, PA10-RX)
#define USART1_TX_PIN       GPIO_Pin_9
#define USART1_RX_PIN       GPIO_Pin_10
#define USART1_GPIO_PORT    GPIOA
#define USART1_GPIO_CLK     RCC_AHB1Periph_GPIOA
#define USART1_TX_SOURCE    GPIO_PinSource9
#define USART1_RX_SOURCE    GPIO_PinSource10

// 初始化串口1
void USART1_Init(uint32_t baudrate);

// 发送一个字节
void USART1_SendByte(uint8_t byte);

// 发送字符串
void USART1_SendString(const char *str);

// 发送数据
void USART1_SendData(uint8_t *data, uint16_t len);

// 接收一个字节 (阻塞)
uint8_t USART1_ReceiveByte(void);

// 检查是否有数据可读
uint8_t USART1_Available(void);

// 获取接收缓冲区中的数据数量
uint16_t USART1_GetRxCount(void);

// 从接收缓冲区读取一个字节
uint8_t USART1_ReadByte(uint8_t *data);

// 清空接收缓冲区
void USART1_ClearRxBuffer(void);

#endif /* __BSP_USART_H */
