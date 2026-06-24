/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdlib.h>

#include "car_cmd.h"
#include "car.h"
#include "usart.h"
#include "OLED.h"
#include "Encoder.h"
#include "PID.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
uint8_t rxData;
char Cmd[20];
uint8_t Index=0; 
Car_Status_t g_carStatus = {
  .motion = CAR_STOP,
  .target = 60.0f
};
/* USER CODE END Variables */
/* Definitions for CommdTask */
osThreadId_t CommdTaskHandle;
const osThreadAttr_t CommdTask_attributes = {
  .name = "CommdTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ControlTask */
osThreadId_t ControlTaskHandle;
const osThreadAttr_t ControlTask_attributes = {
  .name = "ControlTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for DisplayTask */
osThreadId_t DisplayTaskHandle;
const osThreadAttr_t DisplayTask_attributes = {
  .name = "DisplayTask",
  .stack_size = 384 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for commandQueue */
osMessageQueueId_t commandQueueHandle;
const osMessageQueueAttr_t commandQueue_attributes = {
  .name = "commandQueue"
};
/* Definitions for uartSem */
osSemaphoreId_t uartSemHandle;
const osSemaphoreAttr_t uartSem_attributes = {
  .name = "uartSem"
};
extern PID_TypeDef LeftPID;
extern PID_TypeDef RightPID;
/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartCommdTask(void *argument);
void StartControlTask(void *argument);
void StartDisplayTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of uartSem */
  uartSemHandle = osSemaphoreNew(1, 0, &uartSem_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of commandQueue */
  commandQueueHandle = osMessageQueueNew (16, sizeof(Car_Cmd_t), &commandQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of CommdTask */
  CommdTaskHandle = osThreadNew(StartCommdTask, NULL, &CommdTask_attributes);

  /* creation of ControlTask */
  ControlTaskHandle = osThreadNew(StartControlTask, NULL, &ControlTask_attributes);

  /* creation of DisplayTask */
  DisplayTaskHandle = osThreadNew(StartDisplayTask, NULL, &DisplayTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  HAL_UART_Receive_IT(&huart1, &rxData, 1);
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartCommdTask */
/**
  * @brief  Function implementing the CommdTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartCommdTask */
void StartCommdTask(void *argument)
{
  /* USER CODE BEGIN StartCommdTask */
  Car_Cmd_t cmd;
  /* Infinite loop */
  for(;;)
  {
    osSemaphoreAcquire(uartSemHandle, osWaitForever);
    if (Cmd[0] == 'F')
    {
      cmd.state = CAR_FORWARD;
      cmd.value = 0;
      osMessageQueuePut(commandQueueHandle, &cmd, 0, osWaitForever);
    }
    else if (Cmd[0] == 'B')
    {
      cmd.state = CAR_BACKWARD;
      cmd.value = 0;
      osMessageQueuePut(commandQueueHandle, &cmd, 0, osWaitForever);
    }
    else if (Cmd[0] == 'L')
    {
      cmd.state = CAR_LEFT;
      cmd.value = 0;
      osMessageQueuePut(commandQueueHandle, &cmd, 0, osWaitForever);
    }
    else if (Cmd[0] == 'R')
    {
      cmd.state = CAR_RIGHT;
      cmd.value = 0;
      osMessageQueuePut(commandQueueHandle, &cmd, 0, osWaitForever);
    }
    else if (Cmd[0] == 'S')
    {
      cmd.state = CAR_STOP;
      cmd.value = 0;
      osMessageQueuePut(commandQueueHandle, &cmd, 0, osWaitForever);
    }
    else if (Cmd[0] == 'V')
    {
      int target = atoi((char *)&Cmd[1]);
      if (target >= 0 && target <= 100)
      {
        cmd.state = CAR_SET_SPEED;
        cmd.value = target;
        osMessageQueuePut(commandQueueHandle, &cmd, 0, osWaitForever);
      }
    }
  }
  /* USER CODE END StartCommdTask */
}

/* USER CODE BEGIN Header_StartControlTask */
/**
* @brief Function implementing the ControlTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartControlTask */
void StartControlTask(void *argument)
{
  /* USER CODE BEGIN StartControlTask */
  Car_Cmd_t cmd;

  g_carStatus.motion = CAR_STOP;
  g_carStatus.target = 60.0f;

  Car_Stop();
  Car_SetSpeed(0);

  for(;;)
  {
    osMessageQueueGet(commandQueueHandle, &cmd, 0, osWaitForever);

    if (cmd.state == CAR_STOP)
    {
      g_carStatus.motion = CAR_STOP;
      PID_SetTarget(&LeftPID, 0.0f);
      PID_SetTarget(&RightPID, 0.0f);
      PID_Reset(&LeftPID);
      PID_Reset(&RightPID);
      Car_SetSpeed(0);
      Car_Stop();
    }
    else if (cmd.state == CAR_FORWARD)
    {
      g_carStatus.motion = CAR_FORWARD;
      Car_Forward();
      PID_SetTarget(&LeftPID, g_carStatus.target);
      PID_SetTarget(&RightPID, g_carStatus.target);
    }
    else if (cmd.state == CAR_BACKWARD)
    {
      g_carStatus.motion = CAR_BACKWARD;
      Car_Backward();
      PID_SetTarget(&LeftPID, g_carStatus.target);
      PID_SetTarget(&RightPID, g_carStatus.target);
    }
    else if (cmd.state == CAR_LEFT)
    {
      g_carStatus.motion = CAR_LEFT;
      Car_Left();
      PID_SetTarget(&LeftPID, 0.0f);
      PID_SetTarget(&RightPID, g_carStatus.target);
    }
    else if (cmd.state == CAR_RIGHT)
    {
      g_carStatus.motion = CAR_RIGHT;
      Car_Right();
      PID_SetTarget(&LeftPID, g_carStatus.target);
      PID_SetTarget(&RightPID, 0.0f);
    }
    else if (cmd.state == CAR_SET_SPEED)
    {
      g_carStatus.target = (float)cmd.value;

      if (g_carStatus.motion != CAR_STOP)
      {
        PID_SetTarget(&LeftPID, g_carStatus.target);
        PID_SetTarget(&RightPID, g_carStatus.target);
      }
    }
  }
  /* USER CODE END StartControlTask */
}

/* USER CODE BEGIN Header_StartDisplayTask */
/**
* @brief Function implementing the DisplayTask thread.
* @param argument: Not used
* @retval None
*/
static const char *CarMotionText(Car_State motion)
{
  switch (motion)
  {
  case CAR_FORWARD:  return "FORWARD";
  case CAR_BACKWARD: return "BACK";
  case CAR_LEFT:     return "LEFT";
  case CAR_RIGHT:    return "RIGHT";
  case CAR_STOP:     return "STOP";
  default:           return "UNKNOWN";
  }
}

static void OLED_ShowSignedNum(uint8_t x, uint8_t y, int32_t num)
{
  if (num < 0)
  {
    OLED_ShowString(x, y, "-");
    OLED_ShowNum((uint8_t)(x + 6), y, (uint32_t)(-num));
  }
  else
  {
    OLED_ShowNum(x, y, (uint32_t)num);
  }
}
/* USER CODE END Header_StartDisplayTask */
void StartDisplayTask(void *argument)
{
  /* USER CODE BEGIN StartDisplayTask */
  uint8_t refreshMark = 0;
  OLED_Init();

  for(;;)
  {
    Car_State motion = g_carStatus.motion;
    float target = g_carStatus.target;
    int32_t leftSpeedX100 = (int32_t)(Encoder_GetSpeedRPS(ENCODER_LEFT) * 100.0f);
    int32_t rightSpeedX100 = (int32_t)(Encoder_GetSpeedRPS(ENCODER_RIGHT) * 100.0f);

    OLED_Clear();

    OLED_ShowString(0, 0, "TARGET:");
    OLED_ShowNum(48, 0, (uint32_t)target);
    OLED_ShowString(120, 0, refreshMark ? "." : " ");

    OLED_ShowString(0, 16, "DIR:");
    OLED_ShowString(30, 16, CarMotionText(motion));

    OLED_ShowString(0, 32, "RUN:");
    OLED_ShowString(30, 32, motion == CAR_STOP ? "NO" : "YES");

    OLED_ShowString(0, 48, "L:");
    OLED_ShowSignedNum(12, 48, leftSpeedX100);
    OLED_ShowString(54, 48, "R:");
    OLED_ShowSignedNum(66, 48, rightSpeedX100);

    OLED_Update();
    refreshMark = !refreshMark;
    osDelay(200);
  }
  /* USER CODE END StartDisplayTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef* huart)
{
  if (huart->Instance == USART1)
  {

    if (rxData == '\r' || rxData == '\n')
    {
      if (Index > 0)
      {
        Cmd[Index] = '\0';
        Index = 0;
        osSemaphoreRelease(uartSemHandle);
      }
    }
    else
    {
      if (Index<sizeof(Cmd)-1)
      {
        Cmd[Index] = rxData;
        Index++;
      }
    }
    HAL_UART_Receive_IT(huart, &rxData, 1);
  }
}
/* USER CODE END Application */
