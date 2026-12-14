/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define ON 0
#define OFF 1
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

TIM_HandleTypeDef htim3;

UART_HandleTypeDef huart1;

/* Definitions for ActuatorControl */
osThreadId_t ActuatorControlHandle;
const osThreadAttr_t ActuatorControl_attributes = {
  .name = "ActuatorControl",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for MonitorSensors */
osThreadId_t MonitorSensorsHandle;
const osThreadAttr_t MonitorSensors_attributes = {
  .name = "MonitorSensors",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for PressControl */
osThreadId_t PressControlHandle;
const osThreadAttr_t PressControl_attributes = {
  .name = "PressControl",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */
modbusHandler_t ModbusH;
uint16_t ModbusDATA[8];
bool PActTopOpenLimit = false;
bool PActTopClosedLimit = false;
bool PActBotOpenLimit = false;
bool PActBotClosedLimit = false;
bool PressTopLimit = false;
bool PressBottomLimit = false;
bool PressStop = false;
uint16_t pwm_val;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM3_Init(void);
void StartActuatorControl(void *argument);
void StartMonitorSensors(void *argument);
void StartPressControl(void *argument);

/* USER CODE BEGIN PFP */
void PActuatorHoming();
void PressHoming();
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_USART1_UART_Init();
  MX_ADC1_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
  ModbusH.uModbusType = MB_SLAVE;
  ModbusH.port =  &huart1;
  ModbusH.u8id = 1; //Modbus slave ID
  ModbusH.u16timeOut = 1000;
  ModbusH.EN_Port = NULL;
  ModbusH.u16regs = ModbusDATA;
  ModbusH.u16regsize= sizeof(ModbusDATA)/sizeof(ModbusDATA[0]);
  ModbusH.xTypeHW = USART_HW;
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  //Initialize Modbus library
  ModbusInit(&ModbusH);
  //Start capturing traffic on serial Port
  ModbusStart(&ModbusH);
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of ActuatorControl */
  ActuatorControlHandle = osThreadNew(StartActuatorControl, NULL, &ActuatorControl_attributes);

  /* creation of MonitorSensors */
  MonitorSensorsHandle = osThreadNew(StartMonitorSensors, NULL, &MonitorSensors_attributes);

  /* creation of PressControl */
  PressControlHandle = osThreadNew(StartPressControl, NULL, &PressControl_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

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

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = DISABLE;
  hadc1.Init.ContinuousConvMode = ENABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_3;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 0;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 19999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, Motor_Up_Pin|Motor_Down_Pin|PActBot_CloseValve_Pin|PActBot_OpenValve_Pin
                          |PActTop_CloseValve_Pin|PActTop_OpenValve_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : PActTop_ClosedLimit_Pin PActBot_ClosedLimit_Pin HallSensor_Digital_Pin PressTop_LimitSwitch_Pin */
  GPIO_InitStruct.Pin = PActTop_ClosedLimit_Pin|PActBot_ClosedLimit_Pin|HallSensor_Digital_Pin|PressTop_LimitSwitch_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : Motor_Up_Pin Motor_Down_Pin PActBot_CloseValve_Pin PActBot_OpenValve_Pin
                           PActTop_CloseValve_Pin PActTop_OpenValve_Pin */
  GPIO_InitStruct.Pin = Motor_Up_Pin|Motor_Down_Pin|PActBot_CloseValve_Pin|PActBot_OpenValve_Pin
                          |PActTop_CloseValve_Pin|PActTop_OpenValve_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PActTop_OpenLimit_Pin PActBot_OpenLimit_Pin */
  GPIO_InitStruct.Pin = PActTop_OpenLimit_Pin|PActBot_OpenLimit_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartActuatorControl */
/**
  * @brief  Function implementing the ActuatorControl thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartActuatorControl */
void StartActuatorControl(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {

	  if (((ModbusDATA[0] & 0x4) == 0x0) && !PActBotOpenLimit && PressTopLimit)
	  {
		  //Move Bed to Removal Position
		  osDelay(500);
		  HAL_GPIO_WritePin(PActTop_OpenValve_GPIO_Port, PActTop_OpenValve_Pin, OFF);
		  HAL_GPIO_WritePin(PActTop_CloseValve_GPIO_Port, PActTop_CloseValve_Pin, OFF);
		  HAL_GPIO_WritePin(PActBot_OpenValve_GPIO_Port, PActBot_OpenValve_Pin, ON);
		  HAL_GPIO_WritePin(PActBot_CloseValve_GPIO_Port, PActBot_CloseValve_Pin, OFF);
	  }
	  else if (((ModbusDATA[0] & 0x2) == 0x0) && !PActTopOpenLimit && PressTopLimit)
	  {
		  //Open Mold
		  osDelay(500);
		  HAL_GPIO_WritePin(PActTop_OpenValve_GPIO_Port, PActTop_OpenValve_Pin, ON);
		  HAL_GPIO_WritePin(PActTop_CloseValve_GPIO_Port, PActTop_CloseValve_Pin, OFF);
		  HAL_GPIO_WritePin(PActBot_OpenValve_GPIO_Port, PActBot_OpenValve_Pin, OFF);
		  HAL_GPIO_WritePin(PActBot_CloseValve_GPIO_Port, PActBot_CloseValve_Pin, OFF);
	  }
	  else if (((ModbusDATA[0] & 0x2) == 0x2) && !PActTopClosedLimit)
	  {
		  //Close Mold
		  osDelay(500);
		  HAL_GPIO_WritePin(PActTop_OpenValve_GPIO_Port, PActTop_OpenValve_Pin,OFF);
		  HAL_GPIO_WritePin(PActTop_CloseValve_GPIO_Port, PActTop_CloseValve_Pin, ON);
		  HAL_GPIO_WritePin(PActBot_OpenValve_GPIO_Port, PActBot_OpenValve_Pin, OFF);
		  HAL_GPIO_WritePin(PActBot_CloseValve_GPIO_Port, PActBot_CloseValve_Pin, OFF);
	  }
	  else if (((ModbusDATA[0] & 0x4) == 0x4) && !PActBotClosedLimit && PressTopLimit)
	  {
	  	  //Move Bed to Press Position
	  	  osDelay(500);
	  	  HAL_GPIO_WritePin(PActTop_OpenValve_GPIO_Port, PActTop_OpenValve_Pin,OFF);
	  	  HAL_GPIO_WritePin(PActTop_CloseValve_GPIO_Port, PActTop_CloseValve_Pin, OFF);
	  	  HAL_GPIO_WritePin(PActBot_OpenValve_GPIO_Port, PActBot_OpenValve_Pin, OFF);
	  	  HAL_GPIO_WritePin(PActBot_CloseValve_GPIO_Port, PActBot_CloseValve_Pin, ON);
	  }
	  else
	  {
		  HAL_GPIO_WritePin(PActTop_OpenValve_GPIO_Port, PActTop_OpenValve_Pin, OFF);
		  HAL_GPIO_WritePin(PActTop_CloseValve_GPIO_Port, PActTop_CloseValve_Pin, OFF);
		  HAL_GPIO_WritePin(PActBot_OpenValve_GPIO_Port, PActBot_OpenValve_Pin, OFF);
		  HAL_GPIO_WritePin(PActBot_CloseValve_GPIO_Port, PActBot_CloseValve_Pin, OFF);
	  }

      osDelay(1);
  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_StartMonitorSensors */
/**
* @brief Function implementing the MonitorSensors thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartMonitorSensors */
void StartMonitorSensors(void *argument)
{
  /* USER CODE BEGIN StartMonitorSensors */
  /* Infinite loop */
  for(;;)
  {

	  // Check press top limit
	  if (HAL_GPIO_ReadPin(PressTop_LimitSwitch_GPIO_Port, PressTop_LimitSwitch_Pin) == GPIO_PIN_SET)
		  PressTopLimit = true;
	  else
		  PressTopLimit = false;

	  // Check press bottom limit
	  if (HAL_GPIO_ReadPin(HallSensor_Digital_GPIO_Port, HallSensor_Digital_Pin) == GPIO_PIN_SET)
		  PressBottomLimit = true;
	  else
		  PressBottomLimit = false;

	  // Check top valve closed limit
	  if (HAL_GPIO_ReadPin(PActTop_ClosedLimit_GPIO_Port, PActTop_ClosedLimit_Pin) == GPIO_PIN_SET)
		  PActTopClosedLimit = true;
	  else
		  PActTopClosedLimit = false;

	  // Check bottom valve closed limit
	  if (HAL_GPIO_ReadPin(PActBot_ClosedLimit_GPIO_Port, PActBot_ClosedLimit_Pin) == GPIO_PIN_SET)
		  PActBotClosedLimit = true;
	  else
		  PActBotClosedLimit = false;

	  // Check top valve open limit
	  if (HAL_GPIO_ReadPin(PActTop_OpenLimit_GPIO_Port, PActTop_OpenLimit_Pin) == GPIO_PIN_SET)
		  PActTopOpenLimit = true;
	  else
		  PActTopOpenLimit = false;

	  // Check bottom valve open limit
	  if (HAL_GPIO_ReadPin(PActBot_OpenLimit_GPIO_Port, PActBot_OpenLimit_Pin) == GPIO_PIN_SET)
		  PActBotOpenLimit = true;
	  else
		  PActBotOpenLimit = false;

	  osDelay(1);
  }
  /* USER CODE END StartMonitorSensors */
}

/* USER CODE BEGIN Header_StartPressControl */
/**
* @brief Function implementing the PressControl thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartPressControl */
void StartPressControl(void *argument)
{
  /* USER CODE BEGIN StartPressControl */
  /* Infinite loop */
	HAL_GPIO_WritePin(Motor_Down_GPIO_Port, Motor_Down_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(Motor_Up_GPIO_Port, Motor_Up_Pin, GPIO_PIN_RESET);
  for(;;)
  {
//	  pwm_val = ModbusDATA[2];
//	  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, pwm_val);

	  if (((ModbusDATA[0] & 0x1) == 0x0) && !PressTopLimit)
	  {
		  //osDelay(500);
		  HAL_GPIO_WritePin(Motor_Up_GPIO_Port, Motor_Up_Pin, GPIO_PIN_SET);
		  HAL_GPIO_WritePin(Motor_Down_GPIO_Port, Motor_Down_Pin, GPIO_PIN_RESET);
	  }
	  else if (((ModbusDATA[0] & 0x1) == 0x1) && !PressBottomLimit && PActTopClosedLimit && PActBotClosedLimit)
	  {
		  //osDelay(500);
		  HAL_GPIO_WritePin(Motor_Down_GPIO_Port, Motor_Down_Pin, GPIO_PIN_SET);
		  HAL_GPIO_WritePin(Motor_Up_GPIO_Port, Motor_Up_Pin, GPIO_PIN_RESET);
	  }
	  else
	  {
		  //osDelay(500);
		  HAL_GPIO_WritePin(Motor_Down_GPIO_Port, Motor_Down_Pin, GPIO_PIN_SET);
		  HAL_GPIO_WritePin(Motor_Up_GPIO_Port, Motor_Up_Pin, GPIO_PIN_SET);
	  }


    osDelay(1);
  }
  /* USER CODE END StartPressControl */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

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

#ifdef  USE_FULL_ASSERT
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
