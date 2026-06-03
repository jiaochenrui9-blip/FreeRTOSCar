#include "servo.h"

#include "tim.h"

#define SERVO_TIMER_CHANNEL TIM_CHANNEL_1
#define SERVO_MIN_PULSE_US  500U
#define SERVO_MAX_PULSE_US  2500U
#define SERVO_MAX_ANGLE     180U

void Servo_Init(void)
{
    HAL_TIM_PWM_Start(&htim3, SERVO_TIMER_CHANNEL);
    Servo_Center();
}

void Servo_SetAngle(uint8_t angle)
{
    uint32_t pulse;

    if (angle > SERVO_MAX_ANGLE)
    {
        angle = SERVO_MAX_ANGLE;
    }

    pulse = SERVO_MIN_PULSE_US +
            ((uint32_t)angle * (SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US)) / SERVO_MAX_ANGLE;

    __HAL_TIM_SET_COMPARE(&htim3, SERVO_TIMER_CHANNEL, pulse);
}

void Servo_Left(void)
{
    Servo_SetAngle(SERVO_LEFT_ANGLE);
}

void Servo_Center(void)
{
    Servo_SetAngle(SERVO_CENTER_ANGLE);
}

void Servo_Right(void)
{
    Servo_SetAngle(SERVO_RIGHT_ANGLE);
}
