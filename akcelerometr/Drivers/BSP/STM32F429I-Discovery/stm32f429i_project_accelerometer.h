/*
 * stm32f429i_project_accelerometer.h
 *
 *  Created on: Dec 6, 2026
 *      Author: Maciej Chodowiec
 */

#ifndef BSP_STM32F429I_DISCOVERY_STM32F429I_PROJECT_ACCELEROMETER_H_
#define BSP_STM32F429I_DISCOVERY_STM32F429I_PROJECT_ACCELEROMETER_H_

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32f429i_discovery.h"
#include "../Components/lsm303d/lsm303d.h"

typedef enum
{
  ACCELERO_OK = 0,
  ACCELERO_ERROR = 1,
  ACCELERO_TIMEOUT = 2
}ACCELERO_StatusTypeDef;

uint8_t BSP_ACCELERO_Init(void);
void    BSP_ACCELERO_Reset(void);
uint8_t BSP_ACCELERO_ReadID(void);
//void    BSP_ACCELERO_ITConfig(ACCELERO_InterruptConfigTypeDef *pIntConfigStruct);
void    BSP_ACCELERO_EnableIT(uint8_t IntPin);
void    BSP_ACCELERO_DisableIT(uint8_t IntPin);
void    BSP_ACCELERO_GetXYZ(int16_t* pfData);

#ifdef __cplusplus
}
#endif

#endif /* BSP_STM32F429I_DISCOVERY_STM32F429I_PROJECT_ACCELEROMETER_H_ */
