/*
 * skopiowano z lsm303dlhc.h
 * przystosowano do spi 6-grudnia-2026
 * Maciej Chodowiec
 */
/**
  ******************************************************************************
  * @file    lsm303d.h
  * @author  MCD Application Team
  * @version V2.0.0
  * @date    24-June-2015
  * @brief   This file contains all the functions prototypes for the lsm303d.c driver.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __LSM303D_H
#define __LSM303D_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "../Common/accelero.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Components
  * @{
  */

/** @addtogroup LSM303D
  * @{
  */

/******************************************************************************/
/*************************** START REGISTER MAPPING  **************************/
/******************************************************************************/

/* SPI Read/Write & Auto-Increment Masks (Section 6.2) ----------------------*/
#define LSM303D_SPI_READ                     ((uint8_t)0x80) /*!< Bit 0 (MSB): 1 = Read, 0 = Write */
#define LSM303D_SPI_WRITE                    ((uint8_t)0x00)
#define LSM303D_SPI_MS                       ((uint8_t)0x40) /*!< Bit 1: 1 = Auto-increment address in multi-byte R/W */

/* Temperature & Magnetic Field Registers ------------------------------------*/
#define LSM303D_TEMP_OUT_L                   0x05  /* Temperature output low byte (12-bit 2's complement) */
#define LSM303D_TEMP_OUT_H                   0x06  /* Temperature output high byte */
#define LSM303D_STATUS_M                     0x07  /* Magnetic status register */
#define LSM303D_OUT_X_L_M                    0x08  /* Output Register X magnetic field low byte */
#define LSM303D_OUT_X_H_M                    0x09  /* Output Register X magnetic field high byte */
#define LSM303D_OUT_Y_L_M                    0x0A  /* Output Register Y magnetic field low byte */
#define LSM303D_OUT_Y_H_M                    0x0B  /* Output Register Y magnetic field high byte */
#define LSM303D_OUT_Z_L_M                    0x0C  /* Output Register Z magnetic field low byte */
#define LSM303D_OUT_Z_H_M                    0x0D  /* Output Register Z magnetic field high byte */

/* Device Identification Register --------------------------------------------*/
#define LSM303D_WHO_AM_I_ADDR                0x0F  /* Device identification register */

/* Magnetic Interrupt & Offset Registers -------------------------------------*/
#define LSM303D_INT_CTRL_M                   0x12  /* Magnetic interrupt control register */
#define LSM303D_INT_SRC_M                    0x13  /* Magnetic interrupt source register */
#define LSM303D_INT_THS_L_M                  0x14  /* Magnetic interrupt threshold low byte */
#define LSM303D_INT_THS_H_M                  0x15  /* Magnetic interrupt threshold high byte */
#define LSM303D_OFFSET_X_L_M                 0x16  /* Magnetic offset X low byte */
#define LSM303D_OFFSET_X_H_M                 0x17  /* Magnetic offset X high byte */
#define LSM303D_OFFSET_Y_L_M                 0x18  /* Magnetic offset Y low byte */
#define LSM303D_OFFSET_Y_H_M                 0x19  /* Magnetic offset Y high byte */
#define LSM303D_OFFSET_Z_L_M                 0x1A  /* Magnetic offset Z low byte */
#define LSM303D_OFFSET_Z_H_M                 0x1B  /* Magnetic offset Z high byte */

/* High-Pass Filter Reference Registers --------------------------------------*/
#define LSM303D_REFERENCE_X                  0x1C  /* Reference value for HPF X-axis acceleration */
#define LSM303D_REFERENCE_Y                  0x1D  /* Reference value for HPF Y-axis acceleration */
#define LSM303D_REFERENCE_Z                  0x1E  /* Reference value for HPF Z-axis acceleration */

/* Control Registers (Shared Accel & Mag) ------------------------------------*/
#define LSM303D_CTRL0                        0x1F  /* Control register 0 (FIFO, HPF enables, BOOT) */
#define LSM303D_CTRL1                        0x20  /* Control register 1 (Accel ODR, BDU, Axes enable) */
#define LSM303D_CTRL2                        0x21  /* Control register 2 (Accel BW, FS, Self-test, SPI 3/4-wire) */
#define LSM303D_CTRL3                        0x22  /* Control register 3 (INT1 pin routing) */
#define LSM303D_CTRL4                        0x23  /* Control register 4 (INT2 pin routing) */
#define LSM303D_CTRL5                        0x24  /* Control register 5 (Temp enable, Mag res, Mag ODR, LIR) */
#define LSM303D_CTRL6                        0x25  /* Control register 6 (Mag full-scale) */
#define LSM303D_CTRL7                        0x26  /* Control register 7 (Accel HPF mode, Temp only, Mag mode) */

/* Acceleration Output & Status Registers ------------------------------------*/
#define LSM303D_STATUS_A                     0x27  /* Status register acceleration */
#define LSM303D_OUT_X_L_A                    0x28  /* Output Register X acceleration low byte */
#define LSM303D_OUT_X_H_A                    0x29  /* Output Register X acceleration high byte */
#define LSM303D_OUT_Y_L_A                    0x2A  /* Output Register Y acceleration low byte */
#define LSM303D_OUT_Y_H_A                    0x2B  /* Output Register Y acceleration high byte */
#define LSM303D_OUT_Z_L_A                    0x2C  /* Output Register Z acceleration low byte */
#define LSM303D_OUT_Z_H_A                    0x2D  /* Output Register Z acceleration high byte */

/* FIFO Registers ------------------------------------------------------------*/
#define LSM303D_FIFO_CTRL                    0x2E  /* FIFO control register */
#define LSM303D_FIFO_SRC                     0x2F  /* FIFO status register */

/* Inertial Interrupt Generators 1 & 2 ---------------------------------------*/
#define LSM303D_IG_CFG1                      0x30  /* Interrupt generator 1 configuration register */
#define LSM303D_IG_SRC1                      0x31  /* Interrupt generator 1 source register */
#define LSM303D_IG_THS1                      0x32  /* Interrupt generator 1 threshold register */
#define LSM303D_IG_DUR1                      0x33  /* Interrupt generator 1 duration register */

#define LSM303D_IG_CFG2                      0x34  /* Interrupt generator 2 configuration register */
#define LSM303D_IG_SRC2                      0x35  /* Interrupt generator 2 source register */
#define LSM303D_IG_THS2                      0x36  /* Interrupt generator 2 threshold register */
#define LSM303D_IG_DUR2                      0x37  /* Interrupt generator 2 duration register */

/* Click & Activity/Sleep Registers ------------------------------------------*/
#define LSM303D_CLICK_CFG                    0x38  /* Click configuration register */
#define LSM303D_CLICK_SRC                    0x39  /* Click source register */
#define LSM303D_CLICK_THS                    0x3A  /* Click threshold register */
#define LSM303D_TIME_LIMIT                   0x3B  /* Time Limit register */
#define LSM303D_TIME_LATENCY                 0x3C  /* Time Latency register */
#define LSM303D_TIME_WINDOW                  0x3D  /* Time Window register */
#define LSM303D_ACT_THS                      0x3E  /* Sleep-to-Wake, Return-to-Sleep activation threshold */
#define LSM303D_ACT_DUR                      0x3F  /* Sleep-to-Wake, Return-to-Sleep duration */

/******************************************************************************/
/**************************** END REGISTER MAPPING  ***************************/
/******************************************************************************/

#define I_AM_LSM303D                         ((uint8_t)0x49) /*!< WHO_AM_I default value */

/** @defgroup Acc_OutPut_DataRate_Selection (CTRL1: AODR[3:0])
  * @{
  */
#define LSM303D_ACC_ODR_POWER_DOWN           ((uint8_t)0x00) /*!< Power-down mode */
#define LSM303D_ACC_ODR_3_125_HZ             ((uint8_t)0x10) /*!< Output Data Rate = 3.125 Hz */
#define LSM303D_ACC_ODR_6_25_HZ              ((uint8_t)0x20) /*!< Output Data Rate = 6.25 Hz */
#define LSM303D_ACC_ODR_12_5_HZ              ((uint8_t)0x30) /*!< Output Data Rate = 12.5 Hz */
#define LSM303D_ACC_ODR_25_HZ                ((uint8_t)0x40) /*!< Output Data Rate = 25 Hz */
#define LSM303D_ACC_ODR_50_HZ                ((uint8_t)0x50) /*!< Output Data Rate = 50 Hz */
#define LSM303D_ACC_ODR_100_HZ               ((uint8_t)0x60) /*!< Output Data Rate = 100 Hz */
#define LSM303D_ACC_ODR_200_HZ               ((uint8_t)0x70) /*!< Output Data Rate = 200 Hz */
#define LSM303D_ACC_ODR_400_HZ               ((uint8_t)0x80) /*!< Output Data Rate = 400 Hz */
#define LSM303D_ACC_ODR_800_HZ               ((uint8_t)0x90) /*!< Output Data Rate = 800 Hz */
#define LSM303D_ACC_ODR_1600_HZ              ((uint8_t)0xA0) /*!< Output Data Rate = 1600 Hz */
/**
  * @}
  */

/** @defgroup Acc_Block_Data_Update (CTRL1: BDU)
  * @{
  */
#define LSM303D_BlockUpdate_Continuous       ((uint8_t)0x00) /*!< Continuous Update */
#define LSM303D_BlockUpdate_Single           ((uint8_t)0x08) /*!< Single Update: output registers not updated until MSB and LSB reading */
/**
  * @}
  */

/** @defgroup Acc_Axes_Selection (CTRL1: AZEN, AYEN, AXEN)
  * @{
  */
#define LSM303D_X_ENABLE                     ((uint8_t)0x01)
#define LSM303D_Y_ENABLE                     ((uint8_t)0x02)
#define LSM303D_Z_ENABLE                     ((uint8_t)0x04)
#define LSM303D_AXES_ENABLE                  ((uint8_t)0x07)
#define LSM303D_AXES_DISABLE                 ((uint8_t)0x00)
/**
  * @}
  */

/** @defgroup Acc_Anti_Alias_Filter_Bandwidth (CTRL2: ABW[1:0])
  * @{
  */
#define LSM303D_ACC_BW_773_HZ                ((uint8_t)0x00) /*!< Anti-alias filter bandwidth = 773 Hz */
#define LSM303D_ACC_BW_194_HZ                ((uint8_t)0x40) /*!< Anti-alias filter bandwidth = 194 Hz */
#define LSM303D_ACC_BW_362_HZ                ((uint8_t)0x80) /*!< Anti-alias filter bandwidth = 362 Hz */
#define LSM303D_ACC_BW_50_HZ                 ((uint8_t)0xC0) /*!< Anti-alias filter bandwidth = 50 Hz */
/**
  * @}
  */

/** @defgroup Acc_Full_Scale_Selection (CTRL2: AFS[2:0])
  * @{
  */
#define LSM303D_FULLSCALE_2G                 ((uint8_t)0x00) /*!< ±2 g */
#define LSM303D_FULLSCALE_4G                 ((uint8_t)0x08) /*!< ±4 g */
#define LSM303D_FULLSCALE_6G                 ((uint8_t)0x10) /*!< ±6 g */
#define LSM303D_FULLSCALE_8G                 ((uint8_t)0x18) /*!< ±8 g */
#define LSM303D_FULLSCALE_16G                ((uint8_t)0x20) /*!< ±16 g */
/**
  * @}
  */

/** @defgroup Acc_Sensitivity (Table 3: LA_So [mg/LSB])
  * @{
  */
#define LSM303D_ACC_SENSITIVITY_2G           0.061f /*!< accelerometer sensitivity with ±2 g full scale [mg/LSB] */
#define LSM303D_ACC_SENSITIVITY_4G           0.122f /*!< accelerometer sensitivity with ±4 g full scale [mg/LSB] */
#define LSM303D_ACC_SENSITIVITY_6G           0.183f /*!< accelerometer sensitivity with ±6 g full scale [mg/LSB] */
#define LSM303D_ACC_SENSITIVITY_8G           0.244f /*!< accelerometer sensitivity with ±8 g full scale [mg/LSB] */
#define LSM303D_ACC_SENSITIVITY_16G          0.732f /*!< accelerometer sensitivity with ±16 g full scale [mg/LSB] */
/**
  * @}
  */

/** @defgroup Acc_Self_Test_And_SPI_Mode (CTRL2: AST, SIM)
  * @{
  */
#define LSM303D_ACC_SELFTEST_DISABLE         ((uint8_t)0x00)
#define LSM303D_ACC_SELFTEST_ENABLE          ((uint8_t)0x02)

#define LSM303D_SPI_4WIRE                    ((uint8_t)0x00) /*!< 4-wire SPI interface */
#define LSM303D_SPI_3WIRE                    ((uint8_t)0x01) /*!< 3-wire SPI interface */
/**
  * @}
  */

/** @defgroup CTRL0_Configuration_definition (CTRL0: 0x1F)
  * @{
  */
#define LSM303D_BOOT_NORMALMODE              ((uint8_t)0x00)
#define LSM303D_BOOT_REBOOTMEMORY            ((uint8_t)0x80)
#define LSM303D_FIFO_DISABLE                 ((uint8_t)0x00)
#define LSM303D_FIFO_ENABLE                  ((uint8_t)0x40)
#define LSM303D_FTH_DISABLE                  ((uint8_t)0x00)
#define LSM303D_FTH_ENABLE                   ((uint8_t)0x20)
#define LSM303D_HPF_CLICK_DISABLE            ((uint8_t)0x00)
#define LSM303D_HPF_CLICK_ENABLE             ((uint8_t)0x04)
#define LSM303D_HPF_IG1_DISABLE              ((uint8_t)0x00)
#define LSM303D_HPF_IG1_ENABLE               ((uint8_t)0x02)
#define LSM303D_HPF_IG2_DISABLE              ((uint8_t)0x00)
#define LSM303D_HPF_IG2_ENABLE               ((uint8_t)0x01)
/**
  * @}
  */

/** @defgroup Acc_High_Pass_Filter_Mode (CTRL7: AHPM[1:0], AFDS)
  * @{
  */
#define LSM303D_HPM_NORMAL_MODE_RES          ((uint8_t)0x00) /*!< Normal mode (reset by reading REFERENCE_X/Y/Z) */
#define LSM303D_HPM_REF_SIGNAL               ((uint8_t)0x40) /*!< Reference signal for filtering */
#define LSM303D_HPM_NORMAL_MODE              ((uint8_t)0x80) /*!< Normal mode */
#define LSM303D_HPM_AUTORESET_INT            ((uint8_t)0xC0) /*!< Auto-reset on interrupt event */

#define LSM303D_HIGHPASSFILTER_DISABLE       ((uint8_t)0x00) /*!< AFDS = 0: internal filter bypassed */
#define LSM303D_HIGHPASSFILTER_ENABLE        ((uint8_t)0x20) /*!< AFDS = 1: filtered data sent to output reg & FIFO */
/**
  * @}
  */

/** @defgroup Interrupt1_Pin_Configuration (CTRL3: 0x22)
  * @{
  */
#define LSM303D_IT1_BOOT                     ((uint8_t)0x80)
#define LSM303D_IT1_CLICK                    ((uint8_t)0x40)
#define LSM303D_IT1_IG1                      ((uint8_t)0x20)
#define LSM303D_IT1_IG2                      ((uint8_t)0x10)
#define LSM303D_IT1_IGM                      ((uint8_t)0x08)
#define LSM303D_IT1_DRDY_A                   ((uint8_t)0x04)
#define LSM303D_IT1_DRDY_M                   ((uint8_t)0x02)
#define LSM303D_IT1_EMPTY                    ((uint8_t)0x01)
/**
  * @}
  */

/** @defgroup Interrupt2_Pin_Configuration (CTRL4: 0x23)
  * @{
  */
#define LSM303D_IT2_CLICK                    ((uint8_t)0x80)
#define LSM303D_IT2_IG1                      ((uint8_t)0x40)
#define LSM303D_IT2_IG2                      ((uint8_t)0x20)
#define LSM303D_IT2_IGM                      ((uint8_t)0x10)
#define LSM303D_IT2_DRDY_A                   ((uint8_t)0x08)
#define LSM303D_IT2_DRDY_M                   ((uint8_t)0x04)
#define LSM303D_IT2_OVERRUN                  ((uint8_t)0x02)
#define LSM303D_IT2_FTH                      ((uint8_t)0x01)
/**
  * @}
  */

/** @defgroup Inertial_INT_Combination_Status (IG_CFG1 / IG_CFG2)
  * @{
  */
#define LSM303D_OR_COMBINATION               ((uint8_t)0x00) /*!< OR combination of interrupt events */
#define LSM303D_AND_COMBINATION              ((uint8_t)0x80) /*!< AND combination of interrupt events */
#define LSM303D_MOV_RECOGNITION              ((uint8_t)0x40) /*!< 6-direction movement recognition */
#define LSM303D_POS_RECOGNITION              ((uint8_t)0xC0) /*!< 6-direction position recognition */
/**
  * @}
  */

/** @defgroup Inertial_INT_Axes (IG_CFG1 / IG_CFG2)
  * @{
  */
#define LSM303D_Z_HIGH                       ((uint8_t)0x20) /*!< Z High enabled IRQs */
#define LSM303D_Z_LOW                        ((uint8_t)0x10) /*!< Z Low enabled IRQs */
#define LSM303D_Y_HIGH                       ((uint8_t)0x08) /*!< Y High enabled IRQs */
#define LSM303D_Y_LOW                        ((uint8_t)0x04) /*!< Y Low enabled IRQs */
#define LSM303D_X_HIGH                       ((uint8_t)0x02) /*!< X High enabled IRQs */
#define LSM303D_X_LOW                        ((uint8_t)0x01) /*!< X Low enabled IRQs */
/**
  * @}
  */

/** @defgroup Acc_INT_Click (CLICK_CFG: 0x38)
  * @{
  */
#define LSM303D_Z_DOUBLE_CLICK               ((uint8_t)0x20) /*!< Z double click IRQs */
#define LSM303D_Z_SINGLE_CLICK               ((uint8_t)0x10) /*!< Z single click IRQs */
#define LSM303D_Y_DOUBLE_CLICK               ((uint8_t)0x08) /*!< Y double click IRQs */
#define LSM303D_Y_SINGLE_CLICK               ((uint8_t)0x04) /*!< Y single click IRQs */
#define LSM303D_X_DOUBLE_CLICK               ((uint8_t)0x02) /*!< X double click IRQs */
#define LSM303D_X_SINGLE_CLICK               ((uint8_t)0x01) /*!< X single click IRQs */
/**
  * @}
  */

/** @defgroup Mag_Resolution_And_Data_Rate (CTRL5: 0x24)
  * @{
  */
#define LSM303D_MAG_RES_LOW                  ((uint8_t)0x00) /*!< Magnetic low resolution */
#define LSM303D_MAG_RES_HIGH                 ((uint8_t)0x60) /*!< Magnetic high resolution */

#define LSM303D_MAG_ODR_3_125_HZ             ((uint8_t)0x00) /*!< Output Data Rate = 3.125 Hz */
#define LSM303D_MAG_ODR_6_25_HZ              ((uint8_t)0x04) /*!< Output Data Rate = 6.25 Hz */
#define LSM303D_MAG_ODR_12_5_HZ              ((uint8_t)0x08) /*!< Output Data Rate = 12.5 Hz */
#define LSM303D_MAG_ODR_25_HZ                ((uint8_t)0x0C) /*!< Output Data Rate = 25 Hz */
#define LSM303D_MAG_ODR_50_HZ                ((uint8_t)0x10) /*!< Output Data Rate = 50 Hz */
#define LSM303D_MAG_ODR_100_HZ               ((uint8_t)0x14) /*!< Output Data Rate = 100 Hz (valid if AODR > 50Hz or Acc PD) */

#define LSM303D_LIR2_ENABLE                  ((uint8_t)0x02) /*!< Latch interrupt request on IG_SRC2 */
#define LSM303D_LIR1_ENABLE                  ((uint8_t)0x01) /*!< Latch interrupt request on IG_SRC1 */
/**
  * @}
  */

/** @defgroup Mag_Full_Scale (CTRL6: MFS[1:0])
  * @{
  */
#define LSM303D_MAG_FS_2_GA                  ((uint8_t)0x00) /*!< Full scale = ±2 gauss */
#define LSM303D_MAG_FS_4_GA                  ((uint8_t)0x20) /*!< Full scale = ±4 gauss */
#define LSM303D_MAG_FS_8_GA                  ((uint8_t)0x40) /*!< Full scale = ±8 gauss */
#define LSM303D_MAG_FS_12_GA                 ((uint8_t)0x60) /*!< Full scale = ±12 gauss */
/**
  * @}
  */

/** @defgroup Magnetometer_Sensitivity (Table 3: M_So [mgauss/LSB])
  * @{
  */
#define LSM303D_M_SENSITIVITY_2Ga            0.080f /*!< magnetometer sensitivity for ±2 Ga full scale [mgauss/LSB] */
#define LSM303D_M_SENSITIVITY_4Ga            0.160f /*!< magnetometer sensitivity for ±4 Ga full scale [mgauss/LSB] */
#define LSM303D_M_SENSITIVITY_8Ga            0.320f /*!< magnetometer sensitivity for ±8 Ga full scale [mgauss/LSB] */
#define LSM303D_M_SENSITIVITY_12Ga           0.479f /*!< magnetometer sensitivity for ±12 Ga full scale [mgauss/LSB] */
/**
  * @}
  */

/** @defgroup Mag_Working_Mode (CTRL7: MD[1:0], MLP)
  * @{
  */
#define LSM303D_MAG_CONTINUOUS_MODE          ((uint8_t)0x00) /*!< Continuous-conversion mode */
#define LSM303D_MAG_SINGLE_MODE              ((uint8_t)0x01) /*!< Single-conversion mode */
#define LSM303D_MAG_POWER_DOWN_MODE          ((uint8_t)0x02) /*!< Power-down mode */
#define LSM303D_MAG_LOW_POWER_ENABLE         ((uint8_t)0x04) /*!< Forces Mag ODR to 3.125 Hz */
/**
  * @}
  */

/** @defgroup Mag_Temperature_Sensor (CTRL5: TEMP_EN, CTRL7: T_ONLY)
  * @{
  */
#define LSM303D_TEMPSENSOR_ENABLE            ((uint8_t)0x80) /*!< CTRL5: Temp sensor Enable */
#define LSM303D_TEMPSENSOR_DISABLE           ((uint8_t)0x00) /*!< CTRL5: Temp sensor Disable */
#define LSM303D_TEMP_ONLY_ENABLE             ((uint8_t)0x10) /*!< CTRL7: Temp sensor on while Mag sensor off */
/**
  * @}
  */

/** @defgroup LSM303D_Exported_Functions
  * @{
  */
/* ACC functions */
void    LSM303D_AccInit(uint16_t InitStruct);
void    LSM303D_AccDeInit(void);
uint8_t LSM303D_ReadID(void);
void    LSM303D_RebootCmd(void);
void    LSM303D_AccFilterConfig(uint8_t FilterStruct);
void    LSM303D_AccFilterCmd(uint8_t HighPassFilterState);
void    LSM303D_AccReadXYZ(int16_t* pData);
void    LSM303D_AccFilterClickCmd(uint8_t HighPassFilterClickState);
void    LSM303D_IT1Enable(uint8_t LSM303D_IT);
void    LSM303D_IT1Disable(uint8_t LSM303D_IT);
void    LSM303D_IT2Enable(uint8_t LSM303D_IT);
void    LSM303D_IT2Disable(uint8_t LSM303D_IT);
void    LSM303D_AccIG1InterruptEnable(uint8_t ITCombination, uint8_t ITAxes);
void    LSM303D_AccIG1InterruptDisable(uint8_t ITCombination, uint8_t ITAxes);
void    LSM303D_AccIG2InterruptEnable(uint8_t ITCombination, uint8_t ITAxes);
void    LSM303D_AccIG2InterruptDisable(uint8_t ITCombination, uint8_t ITAxes);
void    LSM303D_AccClickITEnable(uint8_t ITClick);
void    LSM303D_AccClickITDisable(uint8_t ITClick);
void    LSM303D_AccZClickITConfig(void);

/* MAG & TEMP functions (now share the same SPI interface & register map) */
void    LSM303D_MagInit(uint16_t InitStruct);
void    LSM303D_MagDeInit(void);
void    LSM303D_MagReadXYZ(int16_t* pData);
int16_t LSM303D_TempRead(void);

/* COMPASS / ACCELERO SPI IO functions (zgodne z stm32f429i_discovery.c) */
void    ACCL_IO_Init(void);
void    ACCL_IO_Write(uint8_t* pBuffer, uint8_t WriteAddr, uint16_t NumByteToWrite);
void    ACCL_IO_Read(uint8_t* pBuffer, uint8_t ReadAddr, uint16_t NumByteToRead);

/* ACC driver structure */
extern ACCELERO_DrvTypeDef Lsm303dDrv;

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __LSM303D_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
