/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Modbus.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern modbusHandler_t ModbusH;
extern uint16_t ModbusDATA[8];
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define PActTop_ClosedLimit_Pin GPIO_PIN_0
#define PActTop_ClosedLimit_GPIO_Port GPIOA
#define PActBot_ClosedLimit_Pin GPIO_PIN_1
#define PActBot_ClosedLimit_GPIO_Port GPIOA
#define HallSensor_Digital_Pin GPIO_PIN_2
#define HallSensor_Digital_GPIO_Port GPIOA
#define HallSensor_Analog_Pin GPIO_PIN_3
#define HallSensor_Analog_GPIO_Port GPIOA
#define PressTop_LimitSwitch_Pin GPIO_PIN_4
#define PressTop_LimitSwitch_GPIO_Port GPIOA
#define Motor_Up_Pin GPIO_PIN_5
#define Motor_Up_GPIO_Port GPIOA
#define Motor_Down_Pin GPIO_PIN_6
#define Motor_Down_GPIO_Port GPIOA
#define MotorSpeed_PWM_Pin GPIO_PIN_7
#define MotorSpeed_PWM_GPIO_Port GPIOA
#define PActTop_OpenLimit_Pin GPIO_PIN_0
#define PActTop_OpenLimit_GPIO_Port GPIOB
#define PActBot_OpenLimit_Pin GPIO_PIN_1
#define PActBot_OpenLimit_GPIO_Port GPIOB
#define PActBot_CloseValve_Pin GPIO_PIN_9
#define PActBot_CloseValve_GPIO_Port GPIOA
#define PActBot_OpenValve_Pin GPIO_PIN_10
#define PActBot_OpenValve_GPIO_Port GPIOA
#define PActTop_CloseValve_Pin GPIO_PIN_11
#define PActTop_CloseValve_GPIO_Port GPIOA
#define PActTop_OpenValve_Pin GPIO_PIN_12
#define PActTop_OpenValve_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
