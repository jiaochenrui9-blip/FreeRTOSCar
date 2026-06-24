/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "cmsis_os.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "car.h"
#include "Encoder.h"
#include "PID.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SPEED_PID_KP 1.0f
#define SPEED_PID_KI 0.0f
#define SPEED_PID_KD 0.0f
#define SPEED_PID_OUT_MIN 0.0f
#define SPEED_PID_OUT_MAX 100.0f
#define SPEED_PID_INTEGRAL_MIN -100.0f
#define SPEED_PID_INTEGRAL_MAX 100.0f

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
PID_TypeDef LeftPID={
  .Kp=0,
  .Ki=0,
  .Kd=0,
  .integralMax = 0,
  .integralMin = 0,
  .outMax = 0,
  .outMin = 0,
};
PID_TypeDef RightPID={
  .Kp=0,
  .Ki=0,
  .Kd=0,
  .integralMax = 0,
  .integralMin = 0,
  .outMax = 0,
  .outMin = 0,
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */
extern uint8_t rxData;
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static uint32_t PIDOutToCompare(float out)
{
  uint32_t arr;
  uint32_t compare;

  if (out <= 0.0f)
  {
    return 0;
  }

  if (out > 100.0f) //输出限幅
  {
    out = 100.0f;
  }

  arr = __HAL_TIM_GET_AUTORELOAD(&htim1);
  compare = (uint32_t)(((float)(arr + 1U) * out) / 100.0f);
  if (compare > arr)
  {
    compare = arr;
  }

  return compare;
}

static void Motor_SetPIDOut(float leftOut, float rightOut)
{
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, PIDOutToCompare(leftOut));
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, PIDOutToCompare(rightOut));
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
  User_MotorGPIO_Init();
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);
  PID_Init(&LeftPID,
           SPEED_PID_KP,
           SPEED_PID_KI,
           SPEED_PID_KD,
           SPEED_PID_OUT_MIN,
           SPEED_PID_OUT_MAX,
           SPEED_PID_INTEGRAL_MIN,
           SPEED_PID_INTEGRAL_MAX);
  PID_Init(&RightPID,
           SPEED_PID_KP,
           SPEED_PID_KI,
           SPEED_PID_KD,
           SPEED_PID_OUT_MIN,
           SPEED_PID_OUT_MAX,
           SPEED_PID_INTEGRAL_MIN,
           SPEED_PID_INTEGRAL_MAX);
  Encoder_Init();
  Car_Init();
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in cmsis_os2.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM4 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */
  static uint8_t encoderSampleTick = 0;

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM4)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */
  if (htim->Instance == TIM4)
  {
    encoderSampleTick++;
    if (encoderSampleTick >= ENCODER_SAMPLE_PERIOD_MS)
    {
      encoderSampleTick = 0;
      Encoder_Update10ms();
      float LeftSpeed=SpeedAbs(Encoder_GetSpeedRPS(ENCODER_LEFT));
      float RightSpeed=SpeedAbs(Encoder_GetSpeedRPS(ENCODER_RIGHT));
      float LeftOut = 0.0f;
      float RightOut = 0.0f;

      if (LeftPID.target <= 0.0f)
      {
        PID_Reset(&LeftPID);
      }
      else
      {
        LeftOut = PID_Calculate(&LeftPID, LeftSpeed);
      }

      if (RightPID.target <= 0.0f)
      {
        PID_Reset(&RightPID);
      }
      else
      {
        RightOut = PID_Calculate(&RightPID, RightSpeed);
      }

      Motor_SetPIDOut(LeftOut, RightOut);

    }
  }

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
