/*
 * skopiowano z lsm303dlhc.c
 * przystosowano do spi 6-grudnia-2026
 * Maciej Chodowiec
 */
/**
  ******************************************************************************
  * @file    lsm303dlhc.c
  * @author  MCD Application Team
  * @version V2.0.0
  * @date    24-June-2015
  * @brief   This file provides a set of functions needed to manage the lsm303dlhc
  *          MEMS accelerometer.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT(c) 2015 STMicroelectronics</center></h2>
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "lsm303d.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Components
  * @{
  */

/** @addtogroup LSM303D
  * @{
  */

/** @defgroup LSM303D_Private_Variables
  * @{
  */
ACCELERO_DrvTypeDef Lsm303dDrv =
{
  LSM303D_AccInit,
  LSM303D_AccDeInit,
  LSM303D_ReadID,
  LSM303D_RebootCmd,
  0,
  LSM303D_AccZClickITConfig,
  0,
  0,
  0,
  0,
  LSM303D_AccFilterConfig,
  LSM303D_AccFilterCmd,
  LSM303D_AccReadXYZ
};
/**
  * @}
  */

/** @defgroup LSM303D_Private_Functions
  * @{
  */

/**
  * @brief  Set LSM303D Accelerometer Initialization.
  * @param  InitStruct: Init parameters:
  *         - Low byte  (uint8_t)InitStruct:        CTRL1 (AODR, BDU, Axes enable)
  *         - High byte (uint8_t)(InitStruct >> 8): CTRL2 (ABW, AFS, AST, SIM)
  * @retval None
  */
void LSM303D_AccInit(uint16_t InitStruct)
{
  uint8_t ctrl = 0x00;

  /* Low level SPI init */
  ACCL_IO_Init();

  /* Write value to CTRL1 register (ODR, BDU, Axes enable) */
  ctrl = (uint8_t)InitStruct;
  ACCL_IO_Write(&ctrl, LSM303D_CTRL1, 1);

  /* Write value to CTRL2 register (Anti-alias BW, Full-scale, SPI mode) */
  ctrl = (uint8_t)(InitStruct >> 8);
  ACCL_IO_Write(&ctrl, LSM303D_CTRL2, 1);
}

/**
  * @brief  LSM303D Accelerometer De-initialization (sets Power-Down mode).
  * @param  None
  * @retval None
  */
void LSM303D_AccDeInit(void)
{
  uint8_t ctrl = 0x00;

  /* Read CTRL1 register */
  ACCL_IO_Read(&ctrl, LSM303D_CTRL1, 1);

  /* Clear AODR[3:0] bits to enter Power-down mode */
  ctrl &= 0x0F;
  ACCL_IO_Write(&ctrl, LSM303D_CTRL1, 1);
}

/**
  * @brief  Read LSM303D ID (expected 0x49).
  * @param  None
  * @retval ID
  */
uint8_t LSM303D_ReadID(void)
{
  uint8_t ctrl = 0x00;

  /* Low level SPI init */
  ACCL_IO_Init();

  /* Read value at WHO_AM_I register address */
  ACCL_IO_Read(&ctrl, LSM303D_WHO_AM_I_ADDR, 1);

  return ctrl;
}

/**
  * @brief  Reboot memory content of LSM303D.
  * @param  None
  * @retval None
  */
void LSM303D_RebootCmd(void)
{
  uint8_t tmpreg = 0x00;

  /* Read CTRL0 register */
  ACCL_IO_Read(&tmpreg, LSM303D_CTRL0, 1);

  /* Enable reboot memory */
  tmpreg |= LSM303D_BOOT_REBOOTMEMORY;

  /* Write value to CTRL0 register */
  ACCL_IO_Write(&tmpreg, LSM303D_CTRL0, 1);
}

/**
  * @brief  Set High Pass Filter Modality.
  * @param  FilterStruct: contains data for filter config (AHPM[1:0] bits in CTRL7)
  * @retval None
  */
void LSM303D_AccFilterConfig(uint8_t FilterStruct)
{
  uint8_t tmpreg = 0x00;

  /* Read CTRL7 register */
  ACCL_IO_Read(&tmpreg, LSM303D_CTRL7, 1);

  /* Clear AHPM[1:0] bits (bits 7:6) */
  tmpreg &= 0x3F;
  tmpreg |= (FilterStruct & 0xC0);

  /* Write value to CTRL7 register */
  ACCL_IO_Write(&tmpreg, LSM303D_CTRL7, 1);
}

/**
  * @brief  Enable or Disable High Pass Filter on output data (AFDS bit in CTRL7).
  * @param  HighPassFilterState: new state of the High Pass Filter feature:
  *         @arg LSM303D_HIGHPASSFILTER_DISABLE
  *         @arg LSM303D_HIGHPASSFILTER_ENABLE
  * @retval None
  */
void LSM303D_AccFilterCmd(uint8_t HighPassFilterState)
{
  uint8_t tmpreg = 0x00;

  /* Read CTRL7 register */
  ACCL_IO_Read(&tmpreg, LSM303D_CTRL7, 1);

  /* Clear AFDS bit (bit 5) */
  tmpreg &= 0xDF;
  tmpreg |= (HighPassFilterState & 0x20);

  /* Write value to CTRL7 register */
  ACCL_IO_Write(&tmpreg, LSM303D_CTRL7, 1);
}

/**
  * @brief  Read X, Y & Z Acceleration values [mg].
  * @param  pData: Data out pointer (int16_t array of size 3)
  * @retval None
  */
void LSM303D_AccReadXYZ(int16_t* pData)
{
  int16_t pnRawData[3];
  uint8_t ctrl2 = 0x00;
  uint8_t buffer[6] = {0};
  uint8_t i = 0;
  float sensitivity = LSM303D_ACC_SENSITIVITY_2G;

  /* Read CTRL2 register to determine full-scale setting */
  ACCL_IO_Read(&ctrl2, LSM303D_CTRL2, 1);

  /* Burst-read 6 bytes starting from OUT_X_L_A (0x28..0x2D) */
  ACCL_IO_Read(buffer, LSM303D_OUT_X_L_A, 6);

  /* LSM303D acceleration output is always Little-Endian (16-bit 2's complement) */
  for (i = 0; i < 3; i++)
  {
    pnRawData[i] = (int16_t)(((uint16_t)buffer[2 * i + 1] << 8) | buffer[2 * i]);
  }

  /* Select sensitivity based on AFS[2:0] bits in CTRL2 (bits 5:3) */
  switch (ctrl2 & 0x38)
  {
    case LSM303D_FULLSCALE_2G:
      sensitivity = LSM303D_ACC_SENSITIVITY_2G;
      break;
    case LSM303D_FULLSCALE_4G:
      sensitivity = LSM303D_ACC_SENSITIVITY_4G;
      break;
    case LSM303D_FULLSCALE_6G:
      sensitivity = LSM303D_ACC_SENSITIVITY_6G;
      break;
    case LSM303D_FULLSCALE_8G:
      sensitivity = LSM303D_ACC_SENSITIVITY_8G;
      break;
    case LSM303D_FULLSCALE_16G:
      sensitivity = LSM303D_ACC_SENSITIVITY_16G;
      break;
    default:
      sensitivity = LSM303D_ACC_SENSITIVITY_2G;
      break;
  }

  /* Obtain the mg value for the three axes */
  for (i = 0; i < 3; i++)
  {
    pData[i] = (int16_t)((float)pnRawData[i] * sensitivity);
  }
}

/**
  * @brief  Enable or Disable High Pass Filter on Click (CTRL0: HP_Click).
  * @param  HighPassFilterClickState:
  *         @arg LSM303D_HPF_CLICK_DISABLE
  *         @arg LSM303D_HPF_CLICK_ENABLE
  * @retval None
  */
void LSM303D_AccFilterClickCmd(uint8_t HighPassFilterClickState)
{
  uint8_t tmpreg = 0x00;

  /* Read CTRL0 register */
  ACCL_IO_Read(&tmpreg, LSM303D_CTRL0, 1);

  tmpreg &= ~(LSM303D_HPF_CLICK_ENABLE);
  tmpreg |= HighPassFilterClickState;

  /* Write value to CTRL0 register */
  ACCL_IO_Write(&tmpreg, LSM303D_CTRL0, 1);
}

/**
  * @brief  Enable LSM303D Interrupt1 routing (CTRL3).
  * @param  LSM303D_IT: specifies the interrupt source on INT1
  * @retval None
  */
void LSM303D_IT1Enable(uint8_t LSM303D_IT)
{
  uint8_t tmpval = 0x00;

  ACCL_IO_Read(&tmpval, LSM303D_CTRL3, 1);
  tmpval |= LSM303D_IT;
  ACCL_IO_Write(&tmpval, LSM303D_CTRL3, 1);
}

/**
  * @brief  Disable LSM303D Interrupt1 routing (CTRL3).
  * @param  LSM303D_IT: specifies the interrupt source on INT1
  * @retval None
  */
void LSM303D_IT1Disable(uint8_t LSM303D_IT)
{
  uint8_t tmpval = 0x00;

  ACCL_IO_Read(&tmpval, LSM303D_CTRL3, 1);
  tmpval &= ~LSM303D_IT;
  ACCL_IO_Write(&tmpval, LSM303D_CTRL3, 1);
}

/**
  * @brief  Enable LSM303D Interrupt2 routing (CTRL4).
  * @param  LSM303D_IT: specifies the interrupt source on INT2
  * @retval None
  */
void LSM303D_IT2Enable(uint8_t LSM303D_IT)
{
  uint8_t tmpval = 0x00;

  ACCL_IO_Read(&tmpval, LSM303D_CTRL4, 1);
  tmpval |= LSM303D_IT;
  ACCL_IO_Write(&tmpval, LSM303D_CTRL4, 1);
}

/**
  * @brief  Disable LSM303D Interrupt2 routing (CTRL4).
  * @param  LSM303D_IT: specifies the interrupt source on INT2
  * @retval None
  */
void LSM303D_IT2Disable(uint8_t LSM303D_IT)
{
  uint8_t tmpval = 0x00;

  ACCL_IO_Read(&tmpval, LSM303D_CTRL4, 1);
  tmpval &= ~LSM303D_IT;
  ACCL_IO_Write(&tmpval, LSM303D_CTRL4, 1);
}

/**
  * @brief  Inertial Interrupt Generator 1 enable (IG_CFG1).
  * @param  ITCombination: OR, AND, 6D movement or 6D position recognition
  * @param  ITAxes: Axes to be enabled
  * @retval None
  */
void LSM303D_AccIG1InterruptEnable(uint8_t ITCombination, uint8_t ITAxes)
{
  uint8_t tmpval = 0x00;

  ACCL_IO_Read(&tmpval, LSM303D_IG_CFG1, 1);
  tmpval |= (ITAxes | ITCombination);
  ACCL_IO_Write(&tmpval, LSM303D_IG_CFG1, 1);
}

/**
  * @brief  Inertial Interrupt Generator 1 disable (IG_CFG1).
  * @param  ITCombination: OR, AND, 6D movement or 6D position recognition
  * @param  ITAxes: Axes to be disabled
  * @retval None
  */
void LSM303D_AccIG1InterruptDisable(uint8_t ITCombination, uint8_t ITAxes)
{
  uint8_t tmpval = 0x00;

  ACCL_IO_Read(&tmpval, LSM303D_IG_CFG1, 1);
  tmpval &= ~(ITAxes | ITCombination);
  ACCL_IO_Write(&tmpval, LSM303D_IG_CFG1, 1);
}

/**
  * @brief  Inertial Interrupt Generator 2 enable (IG_CFG2).
  * @param  ITCombination: OR, AND, 6D movement or 6D position recognition
  * @param  ITAxes: Axes to be enabled
  * @retval None
  */
void LSM303D_AccIG2InterruptEnable(uint8_t ITCombination, uint8_t ITAxes)
{
  uint8_t tmpval = 0x00;

  ACCL_IO_Read(&tmpval, LSM303D_IG_CFG2, 1);
  tmpval |= (ITAxes | ITCombination);
  ACCL_IO_Write(&tmpval, LSM303D_IG_CFG2, 1);
}

/**
  * @brief  Inertial Interrupt Generator 2 disable (IG_CFG2).
  * @param  ITCombination: OR, AND, 6D movement or 6D position recognition
  * @param  ITAxes: Axes to be disabled
  * @retval None
  */
void LSM303D_AccIG2InterruptDisable(uint8_t ITCombination, uint8_t ITAxes)
{
  uint8_t tmpval = 0x00;

  ACCL_IO_Read(&tmpval, LSM303D_IG_CFG2, 1);
  tmpval &= ~(ITAxes | ITCombination);
  ACCL_IO_Write(&tmpval, LSM303D_IG_CFG2, 1);
}

/**
  * @brief  Click interrupt enable.
  * @param  ITClick: the selected click interrupt to enable
  * @retval None
  */
void LSM303D_AccClickITEnable(uint8_t ITClick)
{
  uint8_t tmpval = 0x00;

  /* Read CLICK_CFG register */
  ACCL_IO_Read(&tmpval, LSM303D_CLICK_CFG, 1);
  tmpval |= ITClick;
  ACCL_IO_Write(&tmpval, LSM303D_CLICK_CFG, 1);

  /* Configure Click Threshold */
  tmpval = 0x0A;
  ACCL_IO_Write(&tmpval, LSM303D_CLICK_THS, 1);

  /* Configure Time Limit */
  tmpval = 0x05;
  ACCL_IO_Write(&tmpval, LSM303D_TIME_LIMIT, 1);

  /* Configure Latency */
  ACCL_IO_Write(&tmpval, LSM303D_TIME_LATENCY, 1);

  /* Configure Click Window */
  tmpval = 0x32;
  ACCL_IO_Write(&tmpval, LSM303D_TIME_WINDOW, 1);
}

/**
  * @brief  Click interrupt disable.
  * @param  ITClick: the selected click interrupt to disable
  * @retval None
  */
void LSM303D_AccClickITDisable(uint8_t ITClick)
{
  uint8_t tmpval = 0x00;

  ACCL_IO_Read(&tmpval, LSM303D_CLICK_CFG, 1);
  tmpval &= ~ITClick;
  ACCL_IO_Write(&tmpval, LSM303D_CLICK_CFG, 1);
}

/**
  * @brief  Click on Z axis interrupt config.
  * @param  None
  * @retval None
  */
void LSM303D_AccZClickITConfig(void)
{
  /* Select click IT as INT1 interrupt */
  LSM303D_IT1Enable(LSM303D_IT1_CLICK);

  /* Enable High pass filter for click IT */
  LSM303D_AccFilterClickCmd(LSM303D_HPF_CLICK_ENABLE);

  /* Enable single click IT on Z axis */
  LSM303D_AccClickITEnable(LSM303D_Z_SINGLE_CLICK);
}

/**
  * @brief  Set LSM303D Magnetometer (and Temperature) Initialization.
  * @param  InitStruct: Init parameters:
  *         - Low byte  (uint8_t)InitStruct:        CTRL5 (TEMP_EN, M_RES, M_ODR, LIR)
  *         - High byte (uint8_t)(InitStruct >> 8): CTRL6 (MFS[1:0])
  * @retval None
  */
void LSM303D_MagInit(uint16_t InitStruct)
{
  uint8_t ctrl = 0x00;

  /* Write value to CTRL5 register (Temp enable, Mag resolution, Mag ODR) */
  ctrl = (uint8_t)InitStruct;
  ACCL_IO_Write(&ctrl, LSM303D_CTRL5, 1);

  /* Write value to CTRL6 register (Mag full-scale) */
  ctrl = (uint8_t)(InitStruct >> 8);
  ACCL_IO_Write(&ctrl, LSM303D_CTRL6, 1);

  /* Enable Continuous-conversion mode in CTRL7 (preserve AHPM & AFDS bits) */
  ACCL_IO_Read(&ctrl, LSM303D_CTRL7, 1);
  ctrl &= 0xFC; /* Clear MD[1:0] -> 00 = Continuous-conversion mode */
  ACCL_IO_Write(&ctrl, LSM303D_CTRL7, 1);
}

/**
  * @brief  LSM303D Magnetometer De-initialization (sets Power-Down mode).
  * @param  None
  * @retval None
  */
void LSM303D_MagDeInit(void)
{
  uint8_t ctrl = 0x00;

  ACCL_IO_Read(&ctrl, LSM303D_CTRL7, 1);
  ctrl &= 0xFC;
  ctrl |= LSM303D_MAG_POWER_DOWN_MODE;
  ACCL_IO_Write(&ctrl, LSM303D_CTRL7, 1);
}

/**
  * @brief  Read X, Y & Z Magnetic field values [mgauss].
  * @param  pData: Data out pointer (int16_t array of size 3)
  * @retval None
  */
void LSM303D_MagReadXYZ(int16_t* pData)
{
  int16_t pnRawData[3];
  uint8_t ctrl6 = 0x00;
  uint8_t buffer[6] = {0};
  uint8_t i = 0;
  float sensitivity = LSM303D_M_SENSITIVITY_4Ga;

  /* Read CTRL6 register to determine magnetic full-scale setting */
  ACCL_IO_Read(&ctrl6, LSM303D_CTRL6, 1);

  /* Burst-read 6 bytes starting from OUT_X_L_M (0x08..0x0D) */
  ACCL_IO_Read(buffer, LSM303D_OUT_X_L_M, 6);

  /* LSM303D magnetic output is Little-Endian in X, Y, Z order */
  for (i = 0; i < 3; i++)
  {
    pnRawData[i] = (int16_t)(((uint16_t)buffer[2 * i + 1] << 8) | buffer[2 * i]);
  }

  /* Select sensitivity based on MFS[1:0] bits in CTRL6 (bits 6:5) */
  switch (ctrl6 & 0x60)
  {
    case LSM303D_MAG_FS_2_GA:
      sensitivity = LSM303D_M_SENSITIVITY_2Ga;
      break;
    case LSM303D_MAG_FS_4_GA:
      sensitivity = LSM303D_M_SENSITIVITY_4Ga;
      break;
    case LSM303D_MAG_FS_8_GA:
      sensitivity = LSM303D_M_SENSITIVITY_8Ga;
      break;
    case LSM303D_MAG_FS_12_GA:
      sensitivity = LSM303D_M_SENSITIVITY_12Ga;
      break;
    default:
      sensitivity = LSM303D_M_SENSITIVITY_4Ga;
      break;
  }

  /* Obtain the mgauss value for the three axes */
  for (i = 0; i < 3; i++)
  {
    pData[i] = (int16_t)((float)pnRawData[i] * sensitivity);
  }
}

/**
  * @brief  Read internal temperature sensor raw value (12-bit 2's complement, 8 LSB/degC).
  * @param  None
  * @retval Raw 12-bit signed temperature value
  */
int16_t LSM303D_TempRead(void)
{
  uint8_t buffer[2] = {0};
  int16_t raw_temp = 0;

  /* Burst-read TEMP_OUT_L (0x05) and TEMP_OUT_H (0x06) */
  ACCL_IO_Read(buffer, LSM303D_TEMP_OUT_L, 2);

  /* 12-bit right-justified two's complement: sign-extend from bit 11 */
  raw_temp = (int16_t)(((uint16_t)(buffer[1] & 0x0F) << 8) | buffer[0]);
  if (raw_temp & 0x0800)
  {
    raw_temp |= 0xF000;
  }

  return raw_temp;
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */
