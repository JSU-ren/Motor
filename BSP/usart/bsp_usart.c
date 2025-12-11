#include "bsp_usart.h"
#include <errno.h>
#include <sys/stat.h>

// 接收缓冲区
#define USART1_RX_BUF_SIZE  256
static uint8_t USART1_RxBuffer[USART1_RX_BUF_SIZE];
static volatile uint16_t USART1_RxHead = 0;
static volatile uint16_t USART1_RxTail = 0;

/**
 * @brief  初始化串口1 
 * @param  baudrate: 115200
 */
void USART1_Init(uint32_t baudrate)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    USART_InitTypeDef USART_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    // 使能时钟
    RCC_AHB1PeriphClockCmd(USART1_GPIO_CLK, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

    // 配置GPIO复用功能
    GPIO_PinAFConfig(USART1_GPIO_PORT, USART1_TX_SOURCE, GPIO_AF_USART1);
    GPIO_PinAFConfig(USART1_GPIO_PORT, USART1_RX_SOURCE, GPIO_AF_USART1);

    // 配置TX引脚 (PA9)
    GPIO_InitStruct.GPIO_Pin = USART1_TX_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(USART1_GPIO_PORT, &GPIO_InitStruct);

    // 配置RX引脚 (PA10)
    GPIO_InitStruct.GPIO_Pin = USART1_RX_PIN;
    GPIO_Init(USART1_GPIO_PORT, &GPIO_InitStruct);

    // 配置USART1
    USART_InitStruct.USART_BaudRate = baudrate;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStruct);

    // 配置NVIC
    NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // 使能接收中断
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    // 使能USART1
    USART_Cmd(USART1, ENABLE);
}

/**
 * @brief  发送一个字节
 * @param  byte: 要发送的字节
 */
void USART1_SendByte(uint8_t byte)
{
    USART_SendData(USART1, byte);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

/**
 * @brief  发送字符串
 * @param  str: 要发送的字符串
 */
void USART1_SendString(const char *str)
{
    while (*str) {
        USART1_SendByte(*str++);
    }
}

/**
 * @brief  发送数据
 * @param  data: 数据指针
 * @param  len: 数据长度
 */
void USART1_SendData(uint8_t *data, uint16_t len)
{
    while (len--) {
        USART1_SendByte(*data++);
    }
}

/**
 * @brief  接收一个字节 (阻塞)
 * @return 接收到的字节
 */
uint8_t USART1_ReceiveByte(void)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == RESET);
    return (uint8_t)USART_ReceiveData(USART1);
}

/**
 * @brief  检查是否有数据可读
 * @return 1-有数据, 0-无数据
 */
uint8_t USART1_Available(void)
{
    return (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) != RESET) ? 1 : 0;
}

// GCC newlib 系统调用重定向 - printf支持
int _write(int fd, char *ptr, int len)
{
    (void)fd;
    for (int i = 0; i < len; i++) {
        USART1_SendByte(ptr[i]);
    }
    return len;
}

int _read(int fd, char *ptr, int len)
{
    (void)fd;
    (void)ptr;
    (void)len;
    return 0;
}

int _close(int fd)
{
    (void)fd;
    return -1;
}

int _lseek(int fd, int ptr, int dir)
{
    (void)fd;
    (void)ptr;
    (void)dir;
    return 0;
}

int _fstat(int fd, struct stat *st)
{
    (void)fd;
    st->st_mode = S_IFCHR;
    return 0;
}

int _isatty(int fd)
{
    (void)fd;
    return 1;
}

caddr_t _sbrk(int incr)
{
    extern char _end;
    extern char _estack;
    static char *heap_end = NULL;
    char *prev_heap_end;

    if (heap_end == NULL) {
        heap_end = &_end;
    }
    prev_heap_end = heap_end;

    if (heap_end + incr > &_estack) {
        errno = ENOMEM;
        return (caddr_t)-1;
    }

    heap_end += incr;
    return (caddr_t)prev_heap_end;
}

/**
 * @brief  USART1中断服务函数
 */
void USART1_IRQHandler(void)
{
    uint8_t data;
    uint16_t next;

    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) {
        data = (uint8_t)USART_ReceiveData(USART1);

        next = (USART1_RxHead + 1) % USART1_RX_BUF_SIZE;
        if (next != USART1_RxTail) {
            USART1_RxBuffer[USART1_RxHead] = data;
            USART1_RxHead = next;
        }
    }
}

/**
 * @brief  获取接收缓冲区中的数据数量
 * @return 缓冲区中的字节数
 */
uint16_t USART1_GetRxCount(void)
{
    return (USART1_RxHead - USART1_RxTail + USART1_RX_BUF_SIZE) % USART1_RX_BUF_SIZE;
}

/**
 * @brief  从接收缓冲区读取一个字节
 * @param  data: 存储读取数据的指针
 * @return 1-成功, 0-缓冲区为空
 */
uint8_t USART1_ReadByte(uint8_t *data)
{
    if (USART1_RxHead == USART1_RxTail) {
        return 0;
    }
    *data = USART1_RxBuffer[USART1_RxTail];
    USART1_RxTail = (USART1_RxTail + 1) % USART1_RX_BUF_SIZE;
    return 1;
}

/**
 * @brief  清空接收缓冲区
 */
void USART1_ClearRxBuffer(void)
{
    USART1_RxHead = 0;
    USART1_RxTail = 0;
}
