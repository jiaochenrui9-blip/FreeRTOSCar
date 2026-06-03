#ifndef __SERVO_H__
#define __SERVO_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define SERVO_RIGHT_ANGLE   30U
#define SERVO_CENTER_ANGLE  90U
#define SERVO_LEFT_ANGLE    150U

void Servo_Init(void);
void Servo_SetAngle(uint8_t angle);
void Servo_Left(void);
void Servo_Center(void);
void Servo_Right(void);

#ifdef __cplusplus
}
#endif

#endif /* __SERVO_H__ */
