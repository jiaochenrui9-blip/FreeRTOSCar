#ifndef FREEROTSCAR_ENCODER_H
#define FREEROTSCAR_ENCODER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#define ENCODER_LEFT                 1U
#define ENCODER_RIGHT                2U
#define ENCODER_COUNTS_PER_REV       1560.0f
#define ENCODER_SAMPLE_PERIOD_MS     10U
#define ENCODER_SAMPLE_PERIOD_SEC    0.01f

void Encoder_Init(void);
uint8_t Encoder_IsReady(void);
void Encoder_Update10ms(void);
int16_t Encoder_Get(uint8_t n);
float Encoder_GetSpeedRPS(uint8_t n);
float SpeedAbs(float speed);

#ifdef __cplusplus
}
#endif

#endif
