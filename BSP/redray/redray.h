#ifndef __REDRAY_H
#define __REDRAY_H

#include "stm32f4xx.h"

// PA8, PG9

void Redray_Init(void);
uint8_t Redray_Left_Read(void);
uint8_t Redray_Right_Read(void);

#endif
