//! AHT20驱动
#ifndef __AHT20_H__
#define __AHT20_H__

#include "i2c.h"

void AHT20_Init(void);

void AHT20_Measure(void);

void AHT20_Receive(void);

void AHT20_Analyze(float *temperature, float *humidity);


#endif