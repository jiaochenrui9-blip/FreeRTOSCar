#ifndef __ULTRASONIC_H__
#define __ULTRASONIC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

void Ultrasonic_Init(void);
void ultrasonic_Send(void);
uint32_t ultrasonic_Get_Time(void);
uint16_t Get_distance(void);

#ifdef __cplusplus
}
#endif

#endif /* __ULTRASONIC_H__ */
