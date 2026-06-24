//
// Created by game on 2026/6/2.
//
#ifndef FREEROTSCAR_CAR_H
#define FREEROTSCAR_CAR_H

#include "car_cmd.h"
void Car_Stop(void);
void Car_Forward(void);
void Car_Backward(void);
void Car_Left(void);
void Car_Right(void);
void Car_Init(void);
void Car_SetSpeed( uint8_t speed);

#endif //FREEROTSCAR_CAR_H
