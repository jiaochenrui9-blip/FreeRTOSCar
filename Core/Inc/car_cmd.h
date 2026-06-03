#ifndef FREEROTSCAR_CAR_CMD_H
#define FREEROTSCAR_CAR_CMD_H

#include <stdint.h>

typedef enum
{
    CAR_FORWARD = 0,
    CAR_BACKWARD,
    CAR_LEFT,
    CAR_RIGHT,
    CAR_STOP,
    CAR_SET_SPEED,
} Car_State;

typedef struct
{
    Car_State state;
    int16_t value;
} Car_Cmd_t;

typedef struct
{
    Car_State motion;
    uint8_t speed;
} Car_Status_t;

#endif /* FREEROTSCAR_CAR_CMD_H */
