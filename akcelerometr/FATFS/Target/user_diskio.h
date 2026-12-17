/* USER CODE BEGIN Header */
/**
 ******************************************************************************
  * @file    user_diskio.h
  * @brief   This file contains the common defines and functions prototypes for
  *          the user_diskio driver.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
 /* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USER_DISKIO_H
#define __USER_DISKIO_H

#ifdef __cplusplus
 extern "C" {
#endif

/* USER CODE BEGIN 0 */

/* Includes ------------------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
extern Diskio_drvTypeDef  USER_Driver;
extern SPI_HandleTypeDef  hspi5;

// pin od spi
#define SD_CS_PIN                             GPIO_PIN_5                  /* PA.05 */
#define SD_CS_GPIO_PORT                       GPIOA                       /* GPIOA */
#define SD_CS_GPIO_CLK_ENABLE()               __HAL_RCC_GPIOA_CLK_ENABLE()
#define SD_CS_GPIO_CLK_DISABLE()              __HAL_RCC_GPIOA_CLK_DISABLE()

// makra do spi
#define SD_CS_LOW()       HAL_GPIO_WritePin(SD_CS_GPIO_PORT, SD_CS_PIN, GPIO_PIN_RESET)
#define SD_CS_HIGH()      HAL_GPIO_WritePin(SD_CS_GPIO_PORT, SD_CS_PIN, GPIO_PIN_SET)

// funkcje pomocnicze
static uint8_t SD_SPI_ReadWrite(uint8_t txByte);
static uint8_t SD_SPI_TransmitDMA(const uint8_t *buf, uint16_t len, uint32_t timeout_ms);
static uint8_t SP_SPI_ReceiveDMA(uint8_t *buf, uint16_t len, uint32_t timeout_ms);
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_RxCpltCalback(SPI_HandleTypeDef *hspi);

// komendy do przesyłania po spi **SD Physical Layer Simplified Specification**
#define SD_CMD0		0x40U /*GO_IDLE_STATE - reset/wejscie do spi */
#define SD_CMD8		0x48U /* SEND_IF_COND - sprawdzenie zasilania */
#define SD_CMD12	0x4CU /* STOP_TRANSMISSION - przerwania wielobkowowego odczytu */
#define SD_CMD17	0x51U /* READ_SINGLE_BLOCK - odczyt 1 sektora (512 B) */
#define SD_CMD18	0x52U /* READ_MULTIPLE_BLOCK - odczyt wielu sektorów */
#define SD_CMD24	0x58U /* WRITE_BLOCK - zapis 1 sektora */
#define SD_CMD25	0x59U /* WRITE_MULTIPLE_BLOCK - zapis wielu sektorów */
#define SD_ACMD41	0x69U /* SD_SEND_OP_COND - inicjalizacja karty (po CMD55) */
#define SD_CMD55	0x77U /* APP_CMD - zapowiedź komendy ACMD */
#define SD_CMD58	0x7AU /* READ_OCR - odczyt rejestru OCR (SDSC vs SDHC/SDXC) */
/* USER CODE END 0 */

#ifdef __cplusplus
}
#endif

#endif /* __USER_DISKIO_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
