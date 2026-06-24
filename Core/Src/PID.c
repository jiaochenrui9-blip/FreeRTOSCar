#include "PID.h"

void PID_Init(PID_TypeDef *pid,
              float kp,
              float ki,
              float kd,
              float outMin,
              float outMax,
              float integralMin,
              float integralMax)
{
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;

    pid->target = 0.0f;
    pid->actual = 0.0f;

    pid->error0 = 0.0f;
    pid->error1 = 0.0f;

    pid->integral = 0.0f;
    pid->out = 0.0f;

    pid->outMin = outMin;
    pid->outMax = outMax;

    pid->integralMin = integralMin;
    pid->integralMax = integralMax;
}

void PID_SetTarget(PID_TypeDef *pid, float target)
{
    pid->target = target;
}

float PID_Calculate(PID_TypeDef *pid, float actual)
{
    pid->actual = actual;
    pid->error1 = pid->error0;
    pid->error0 = pid->target - pid->actual;

    pid->integral += pid->error0;
    if (pid->integral > pid->integralMax)
    {
        pid->integral = pid->integralMax;
    }
    else if (pid->integral < pid->integralMin)
    {
        pid->integral = pid->integralMin;
    }

    pid->out = pid->Kp * pid->error0
             + pid->Ki * pid->integral
             + pid->Kd * (pid->error0 - pid->error1);

    if (pid->out > pid->outMax)
    {
        pid->out = pid->outMax;
    }
    else if (pid->out < pid->outMin)
    {
        pid->out = pid->outMin;
    }

    return pid->out;
}

void PID_Reset(PID_TypeDef *pid)
{
    pid->actual = 0.0f;
    pid->error0 = 0.0f;
    pid->error1 = 0.0f;
    pid->integral = 0.0f;
    pid->out = 0.0f;
}
