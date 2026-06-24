#ifndef __PID_H
#define __PID_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

typedef struct
{
    float Kp;
    float Ki;
    float Kd;

    float target;
    float actual;

    float error0;
    float error1;

    float integral;
    float out;

    float outMax;
    float outMin;

    float integralMax;
    float integralMin;
} PID_TypeDef;

void PID_Init(PID_TypeDef *pid,
              float kp,
              float ki,
              float kd,
              float outMin,
              float outMax,
              float integralMin,
              float integralMax);
void PID_SetTarget(PID_TypeDef *pid, float target);
float PID_Calculate(PID_TypeDef *pid, float actual);
void PID_Reset(PID_TypeDef *pid);

#ifdef __cplusplus
}
#endif

#endif
