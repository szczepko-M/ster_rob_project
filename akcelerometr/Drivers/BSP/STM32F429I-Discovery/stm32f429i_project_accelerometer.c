/*
 * stm32f429i_project_ACCELEROmeter.c
 *
 *  Created on: Dec 6, 2026
 *      Author: Maciej Chodowiec
 */

#include "stm32f429i_project_accelerometer.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32F429I_PROJECT
  * @{
  */

/** @defgroup STM32F429I_PROJECT_ACCELEROMETER
  * @{
  */

/** @defgroup STM32F429I_PROJECT_ACCELEROMETER_Private_Variables
  * @{
  */
static ACCELERO_DrvTypeDef *ACCELEROmeterDrv;
/**
  * @}
  */

/** @defgroup STM32F429I_PROJECT_ACCELEROMETER_Private_Functions
  * @{
  */

/**
  * @brief  Set ACCELEROmeter Initialization.
  * @retval ACCELERO_OK if no problem during initialization
  */
uint8_t BSP_ACCELERO_Init(void)
{
  uint8_t ret = ACCELERO_ERROR;
  uint16_t ctrl = 0x0000;
  ACCELERO_InitTypeDef LSM303D_InitStructure;
  ACCELERO_FilterConfigTypeDef LSM303D_FilterStructure = {0, 0, 0, 0};

  if (Lsm303dDrv.ReadID() == I_AM_LSM303D)
  {
    /* Initialize the ACCELEROmeter driver structure */
    ACCELEROmeterDrv = &Lsm303dDrv;

    /* MEMS configuration ----------------------------------------------------*/
    /* Fill the ACCELEROmeter structure */
    LSM303D_InitStructure.Power_Mode       = LSM303D_ACC_ODR_100_HZ;
    LSM303D_InitStructure.AccOutput_DataRate = LSM303D_ACC_ODR_100_HZ;
    LSM303D_InitStructure.Axes_Enable      = LSM303D_AXES_ENABLE;
    LSM303D_InitStructure.High_Resolution  = LSM303D_ACC_BW_773_HZ;
    LSM303D_InitStructure.BlockData_Update = LSM303D_BlockUpdate_Single;
    LSM303D_InitStructure.Endianness       = LSM303D_SPI_4WIRE;
    LSM303D_InitStructure.AccFull_Scale    = LSM303D_FULLSCALE_16G;

    /* Configure MEMS:
       Low byte  -> CTRL1 (AODR, BDU, Axes enable)
       High byte -> CTRL2 (ABW, AFS, AST, SIM) */
    ctrl = (uint16_t)(LSM303D_InitStructure.AccOutput_DataRate |
                      LSM303D_InitStructure.BlockData_Update |
                      LSM303D_InitStructure.Axes_Enable);

    ctrl |= (uint16_t)((LSM303D_InitStructure.High_Resolution |
                        LSM303D_InitStructure.AccFull_Scale |
                        LSM303D_InitStructure.Endianness) << 8);

    /* Configure the ACCELEROmeter main parameters */
    ACCELEROmeterDrv->Init(ctrl);

    /* Configure High Pass Filter (optional, bypassed by default on output) */
    LSM303D_FilterStructure.HighPassFilter_Mode_Selection = LSM303D_HPM_NORMAL_MODE;
    ctrl = (uint8_t)(LSM303D_FilterStructure.HighPassFilter_Mode_Selection);

    ACCELEROmeterDrv->FilterConfig(ctrl);
    ACCELEROmeterDrv->FilterCmd(LSM303D_HIGHPASSFILTER_DISABLE);

    ret = ACCELERO_OK;
  }
  else
  {
    ret = ACCELERO_ERROR;
  }

  return ret;
}

/**
  * @brief  De-initialize ACCELEROmeter.
  * @retval None
  */
void BSP_ACCELERO_DeInit(void)
{
  if (ACCELEROmeterDrv != NULL)
  {
    if (ACCELEROmeterDrv->DeInit != NULL)
    {
      ACCELEROmeterDrv->DeInit();
    }
  }
}

/**
  * @brief  Read ID of ACCELEROmeter component.
  * @retval ID (expected 0x49)
  */
uint8_t BSP_ACCELERO_ReadID(void)
{
  uint8_t id = 0x00;

  if (ACCELEROmeterDrv != NULL)
  {
    if (ACCELEROmeterDrv->ReadID != NULL)
    {
      id = ACCELEROmeterDrv->ReadID();
    }
  }
  else
  {
    id = Lsm303dDrv.ReadID();
  }

  return id;
}

/**
  * @brief  Reboot memory content of ACCELEROmeter.
  * @retval None
  */
void BSP_ACCELERO_Reset(void)
{
  if (ACCELEROmeterDrv != NULL)
  {
    if (ACCELEROmeterDrv->Reset != NULL)
    {
      ACCELEROmeterDrv->Reset();
    }
  }
}

/**
  * @brief  Configures INT1 click interrupt on Z axis.
  * @retval None
  */
void BSP_ACCELERO_Click_ITConfig(void)
{
  if (ACCELEROmeterDrv != NULL)
  {
    if (ACCELEROmeterDrv->ConfigIT != NULL)
    {
      ACCELEROmeterDrv->ConfigIT();
    }
  }
}

/**
  * @brief  Get XYZ acceleration values [mg].
  * @param  pDataXYZ: Pointer to 3-element int16_t array
  * @retval None
  */
void BSP_ACCELERO_GetXYZ(int16_t *pDataXYZ)
{
  if (ACCELEROmeterDrv != NULL)
  {
    if (ACCELEROmeterDrv->GetXYZ != NULL)
    {
      ACCELEROmeterDrv->GetXYZ(pDataXYZ);
    }
  }
}

/**
  * @brief  Initialize Magnetometer & Temperature sensor in Continuous Mode.
  * @retval None
  */
void BSP_MAGNETO_Init(void)
{
  uint16_t ctrl = 0x0000;

  /* Low byte -> CTRL5 (Temp enable, High resolution, ODR = 50 Hz) */
  ctrl = (uint16_t)(LSM303D_TEMPSENSOR_ENABLE |
                    LSM303D_MAG_RES_HIGH |
                    LSM303D_MAG_ODR_50_HZ);

  /* High byte -> CTRL6 (Full scale = ±4 gauss) */
  ctrl |= (uint16_t)(LSM303D_MAG_FS_4_GA << 8);

  LSM303D_MagInit(ctrl);
}

/**
  * @brief  Get XYZ magnetic field values [mgauss].
  * @param  pDataXYZ: Pointer to 3-element int16_t array
  * @retval None
  */
void BSP_MAGNETO_GetXYZ(int16_t *pDataXYZ)
{
  LSM303D_MagReadXYZ(pDataXYZ);
}

/**
  * @brief  Get raw temperature value (12-bit signed, 8 LSB/°C).
  * @retval Raw temperature value
  */
int16_t BSP_TEMP_GetRaw(void)
{
  return LSM303D_TempRead();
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
