#include "Encoder.h"

#include "tim.h"

static volatile int16_t Encoder_LeftCount = 0;
static volatile int16_t Encoder_RightCount = 0;
static volatile float Encoder_LeftSpeedRPS = 0.0f;
static volatile float Encoder_RightSpeedRPS = 0.0f;
static volatile uint8_t Encoder_Ready = 0;

void Encoder_Init(void)
{
    Encoder_Ready = 0;

    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);

    __HAL_TIM_SET_COUNTER(&htim2, 0);
    __HAL_TIM_SET_COUNTER(&htim3, 0);

    Encoder_LeftCount = 0;
    Encoder_RightCount = 0;
    Encoder_LeftSpeedRPS = 0.0f;
    Encoder_RightSpeedRPS = 0.0f;
    Encoder_Ready = 1;
}

uint8_t Encoder_IsReady(void)
{
    return Encoder_Ready;
}

void Encoder_Update10ms(void)
{
    if (Encoder_Ready == 0)
    {
        return;
    }

    Encoder_LeftCount = (int16_t)__HAL_TIM_GET_COUNTER(&htim2);
    Encoder_RightCount = (int16_t)__HAL_TIM_GET_COUNTER(&htim3);

    __HAL_TIM_SET_COUNTER(&htim2, 0);
    __HAL_TIM_SET_COUNTER(&htim3, 0);

    Encoder_LeftSpeedRPS = (float)Encoder_LeftCount / ENCODER_COUNTS_PER_REV / ENCODER_SAMPLE_PERIOD_SEC;
    Encoder_RightSpeedRPS = (float)Encoder_RightCount / ENCODER_COUNTS_PER_REV / ENCODER_SAMPLE_PERIOD_SEC;
}

int16_t Encoder_Get(uint8_t n)
{
    if (n == ENCODER_LEFT)
    {
        return Encoder_LeftCount;
    }

    if (n == ENCODER_RIGHT)
    {
        return Encoder_RightCount;
    }

    return 0;
}

float Encoder_GetSpeedRPS(uint8_t n)
{
    if (n == ENCODER_LEFT)
    {
        return Encoder_LeftSpeedRPS;
    }

    if (n == ENCODER_RIGHT)
    {
        return Encoder_RightSpeedRPS;
    }

    return 0.0f;
}

float SpeedAbs(float speed)
{
    if (speed < 0.0f)
    {
        return -speed;
    }

    return speed;
}
