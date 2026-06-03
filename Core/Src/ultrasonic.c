#include "ultrasonic.h"

#include "gpio.h"
#include "tim.h"

#define ULTRASONIC_TRIG_PORT GPIOB
#define ULTRASONIC_TRIG_PIN  GPIO_PIN_0
#define ULTRASONIC_ECHO_PORT GPIOB
#define ULTRASONIC_ECHO_PIN  GPIO_PIN_1
#define ULTRASONIC_TIMEOUT_US 30000U
#define ULTRASONIC_DELAY_GUARD_MS 2U

static void Delay_us(uint16_t us)
{
    uint32_t start_tick = HAL_GetTick();

    __HAL_TIM_SET_COUNTER(&htim2, 0);
    while (__HAL_TIM_GET_COUNTER(&htim2) < us)
    {
        if ((HAL_GetTick() - start_tick) > ULTRASONIC_DELAY_GUARD_MS)
        {
            break;
        }
    }
}

static uint8_t Ultrasonic_WaitForLevel(GPIO_PinState level, uint32_t timeout_us)
{
    uint32_t start_tick = HAL_GetTick();
    uint32_t timeout_ms = (timeout_us / 1000U) + 2U;

    __HAL_TIM_SET_COUNTER(&htim2, 0);
    while (HAL_GPIO_ReadPin(ULTRASONIC_ECHO_PORT, ULTRASONIC_ECHO_PIN) != level)
    {
        if (__HAL_TIM_GET_COUNTER(&htim2) >= timeout_us)
        {
            return 0;
        }

        if ((HAL_GetTick() - start_tick) > timeout_ms)
        {
            return 0;
        }
    }

    return 1;
}

void Ultrasonic_Init(void)
{
    HAL_GPIO_WritePin(ULTRASONIC_TRIG_PORT, ULTRASONIC_TRIG_PIN, GPIO_PIN_RESET);
    HAL_TIM_Base_Start(&htim2);
}

void ultrasonic_Send(void)
{
    HAL_GPIO_WritePin(ULTRASONIC_TRIG_PORT, ULTRASONIC_TRIG_PIN, GPIO_PIN_RESET);
    Delay_us(2);

    HAL_GPIO_WritePin(ULTRASONIC_TRIG_PORT, ULTRASONIC_TRIG_PIN, GPIO_PIN_SET);
    Delay_us(10);

    HAL_GPIO_WritePin(ULTRASONIC_TRIG_PORT, ULTRASONIC_TRIG_PIN, GPIO_PIN_RESET);
}

uint32_t ultrasonic_Get_Time(void)
{
    uint32_t start_tick;

    if (Ultrasonic_WaitForLevel(GPIO_PIN_SET, ULTRASONIC_TIMEOUT_US) == 0)
    {
        return 0;
    }

    start_tick = HAL_GetTick();
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    while (HAL_GPIO_ReadPin(ULTRASONIC_ECHO_PORT, ULTRASONIC_ECHO_PIN) == GPIO_PIN_SET)
    {
        if (__HAL_TIM_GET_COUNTER(&htim2) >= ULTRASONIC_TIMEOUT_US)
        {
            return 0;
        }

        if ((HAL_GetTick() - start_tick) > ((ULTRASONIC_TIMEOUT_US / 1000U) + 2U))
        {
            return 0;
        }
    }

    return __HAL_TIM_GET_COUNTER(&htim2);
}

uint16_t Get_distance(void)
{
    uint32_t time;

    ultrasonic_Send();
    time = ultrasonic_Get_Time();

    if (time == 0)
    {
        return 0;
    }

    return (uint16_t)(time / 58U);
}
