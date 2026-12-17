/* USER CODE BEGIN Header */
/**
 ******************************************************************************
  * @file    user_diskio.c
  * @brief   This file includes a diskio driver skeleton to be completed by the user.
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

#ifdef USE_OBSOLETE_USER_CODE_SECTION_0
/*
 * Warning: the user section 0 is no more in use (starting from CubeMx version 4.16.0)
 * To be suppressed in the future.
 * Kept to ensure backward compatibility with previous CubeMx versions when
 * migrating projects.
 * User code previously added there should be copied in the new user sections before
 * the section contents can be deleted.
 */
/* USER CODE BEGIN 0 */
/* USER CODE END 0 */
#endif

/* USER CODE BEGIN DECL */

/* Includes ------------------------------------------------------------------*/
#include <string.h>
#include "ff_gen_drv.h"
#include "spi.h"
#include "user_diskio.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static volatile uint8_t sd_tx_zrobione = 0;
static volatile uint8_t sd_rx_zrobione = 0;
static volatile uint8_t sd_block_addressed = 0; /* 1 dla SDHC/SDXC (adres w sektorach), 0 dla SDSC (adres w bajtach) */


/* Disk status */
static volatile DSTATUS Stat = STA_NOINIT;

/* prywatne funkcje */
static uint8_t SD_SPI_ReadWrite(uint8_t txByte) {
	uint8_t rxByte = 0xFF;
	if(HAL_SPI_TransmitReceive(&hspi5, &txByte, &rxByte, 1, 100) != HAL_OK) {
		return 0xFF;
	}
	return rxByte;
}
static uint8_t SD_SPI_TransmitDMA(const uint8_t *buf, uint16_t len, uint32_t timeout_ms) {
	uint32_t start = HAL_GetTick(); //czas do timeoutu
	sd_tx_zrobione = 0;
	if(HAL_SPI_Transmit_DMA(&hspi5, (uint8_t *)buf, len) != HAL_OK) { return 1; }

	while (!sd_tx_zrobione) {
		if((HAL_GetTick() - start) > timeout_ms) {
			HAL_SPI_Abort(&hspi5);
			return 1;
		}
	}
	return 0;
}
static uint8_t SD_SPI_ReceiveDMA(uint8_t *buf, uint16_t len, uint32_t timeout_ms) {
	uint32_t start = HAL_GetTick();
	sd_rx_zrobione = 0;
	if(HAL_SPI_Receive_DMA(&hspi5, buf, len) != HAL_OK) { return 1; }

	while(!sd_rx_zrobione) {
		if((HAL_GetTick() - start) > timeout_ms) {
			HAL_SPI_Abort(&hspi5);
			return 1;
		}
	}
	return 0;
}
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi) {
	if(hspi->Instance == hspi5.Instance) {
		sd_tx_zrobione = 1;
	}
}
void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi) {
	if(hspi->Instance == hspi5.Instance) {
		sd_rx_zrobione = 1;
	}
}
/* USER CODE END DECL */

/* Private function prototypes -----------------------------------------------*/
DSTATUS USER_initialize (BYTE pdrv);
DSTATUS USER_status (BYTE pdrv);
DRESULT USER_read (BYTE pdrv, BYTE *buff, DWORD sector, UINT count);
#if _USE_WRITE == 1
  DRESULT USER_write (BYTE pdrv, const BYTE *buff, DWORD sector, UINT count);
#endif /* _USE_WRITE == 1 */
#if _USE_IOCTL == 1
  DRESULT USER_ioctl (BYTE pdrv, BYTE cmd, void *buff);
#endif /* _USE_IOCTL == 1 */

Diskio_drvTypeDef  USER_Driver =
{
  USER_initialize,
  USER_status,
  USER_read,
#if  _USE_WRITE
  USER_write,
#endif  /* _USE_WRITE == 1 */
#if  _USE_IOCTL == 1
  USER_ioctl,
#endif /* _USE_IOCTL == 1 */
};

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Initializes a Drive
  * @param  pdrv: Physical drive number (0..)
  * @retval DSTATUS: Operation status
  */
DSTATUS USER_initialize (
	BYTE pdrv           /* Physical drive nmuber to identify the drive */
)
{
  /* USER CODE BEGIN INIT */
	uint8_t reciveByte = 0xFF;
	uint8_t ocr[4] = {0}; //ocr - rejestr ocr
	uint8_t is_sdv2 = 0;
	uint32_t tickstart;

	if (pdrv != 0) {
		Stat = STA_NOINIT;
		return Stat;
	}

	Stat = STA_NOINIT;

	/* 1. zapisanie ok. 80 tików zegara na CS HIGH */
	SD_CS_HIGH();
	for(int i = 0; i < 10; i++) {
		SD_SPI_ReadWrite(0xFF);
	}
	/* 2. próba wejścia w tryb spi CMD0 */
	SD_CS_LOW();
	const uint8_t cmd0[6] = {SD_CMD0, 0x00, 0x00, 0x00, 0x00, 0x95};
	for (uint8_t i = 0; i < 6U; i++) {
		SD_SPI_ReadWrite(cmd0[i]);
	}
	for(int retry = 0; retry < 20; retry++) {
		reciveByte = SD_SPI_ReadWrite(0xFF);
		if ((reciveByte & 0x80) == 0) {
			break;
		}
	}
	SD_CS_HIGH();
	SD_SPI_ReadWrite(0xFFU);
	if (reciveByte != 0x01U) {
	    return Stat;
	}
	/* 3. sprawdzenie SDv2 i zakresu napięć */
	uint8_t r7[4] = {0};
	SD_CS_LOW();
	const uint8_t cmd8[6] = {SD_CMD8, 0x00, 0x00, 0x01, 0xAA, 0x87};
	for (uint8_t i = 0; i < 6U; i++) {
		SD_SPI_ReadWrite(cmd8[i]);
	}
	for (uint16_t retry = 0; retry < 20U; retry++) {
	    reciveByte = SD_SPI_ReadWrite(0xFF);
	    if ((reciveByte & 0x80U) == 0U) {
	        break;
	    }
	}
	if(reciveByte == 0x01) {
		for(int i=0; i<4; i++) {
			r7[i] = SD_SPI_ReadWrite(0xFF);
		}
		if(r7[3] == 0xAA) {
			is_sdv2 = 1;
		}
	}
	SD_CS_HIGH();
	SD_SPI_ReadWrite(0xFF);

	/* 4. ACMD41 (CMD55 + CMD41) do wyjścia z IDLE (timeout ok. 1000 ms) */
	tickstart = HAL_GetTick();
    do
    {
        /* CMD55 */
    	SD_CS_LOW();
        /* Wyślij SD_CMD55, 0x00, 0x00, 0x00, 0x00, 0xFF i odbierz reciveByte */
    	SD_CS_HIGH();
        SD_SPI_ReadWrite(0xFFU);

        /* ACMD41: bit HCS (0x40000000) dla SD v2, 0x00000000 dla SD v1 */
        SD_CS_LOW();
        /* Wyślij SD_ACMD41, (is_sdv2 ? 0x40U : 0x00U), 0x00, 0x00, 0x00, 0xFF */
        SD_CS_HIGH();
        SD_SPI_ReadWrite(0xFFU);

        if ((HAL_GetTick() - tickstart) > 1000U) {
            return Stat;
        }
    } while (reciveByte != 0x00U);

    /* 5. CMD58: odczyt OCR dla SD v2 (sprawdzenie CCS - blokowe vs bajtowe) */
    if (is_sdv2 != 0U) {
    	SD_CS_LOW();
        /* Wyślij SD_CMD58, 0x00, 0x00, 0x00, 0x00, 0xFF */
        /* Odbierz reciveByte == 0x00 oraz 4 bajty OCR */
    	SD_CS_HIGH();
        SD_SPI_ReadWrite(0xFFU);
    }

    Stat &= (DSTATUS)(~STA_NOINIT);
    return Stat;
  /* USER CODE END INIT */
}

/**
  * @brief  Gets Disk Status
  * @param  pdrv: Physical drive number (0..)
  * @retval DSTATUS: Operation status
  */
DSTATUS USER_status (
	BYTE pdrv       /* Physical drive number to identify the drive */
)
{
  /* USER CODE BEGIN STATUS */
	if(pdrv != 0) {
		Stat = STA_NOINIT;
    	return Stat;
	}
	return Stat;
  /* USER CODE END STATUS */
}

/**
  * @brief  Reads Sector(s)
  * @param  pdrv: Physical drive number (0..)
  * @param  *buff: Data buffer to store read data
  * @param  sector: Sector address (LBA)
  * @param  count: Number of sectors to read (1..128)
  * @retval DRESULT: Operation result
  */
DRESULT USER_read (
	BYTE pdrv,      /* Physical drive nmuber to identify the drive */
	BYTE *buff,     /* Data buffer to store read data */
	DWORD sector,   /* Sector address in LBA */
	UINT count      /* Number of sectors to read */
)
{
  /* USER CODE BEGIN READ */
	uint8_t reciveByte = 0xFF;
	uint8_t token = 0xFF;
    uint32_t addr = sd_block_addressed ? sector : (sector * 512);
    uint8_t cmd = (count > 1) ? SD_CMD18 : SD_CMD17;

    if ((pdrv != 0) || (count == 0) || (buff == NULL)) {
        return RES_PARERR;
    }
    if ((Stat & STA_NOINIT) != 0) {
        return RES_NOTRDY;
    }

    SD_CS_LOW();
    {
        const uint8_t frame[6] = {
            cmd,
            (uint8_t)(addr >> 24),
            (uint8_t)(addr >> 16),
            (uint8_t)(addr >> 8),
            (uint8_t)(addr),
            0xFFU
        };
        for (uint8_t i = 0; i < 6; i++)
        {
            SD_SPI_ReadWrite(frame[i]);
        }
    }
	    for (uint16_t retry = 0; retry < 20; retry++)
    {
        reciveByte = SD_SPI_ReadWrite(0xFF);
        if ((reciveByte & 0x80) == 0)
        {
            break;
        }
    }

	if (reciveByte != 0x00)
    {
        SD_CS_HIGH();
        SD_SPI_ReadWrite(0xFF);
        return RES_ERROR;
    }

    for (UINT s = 0; s < count; s++)
    {
        uint32_t start = HAL_GetTick();
        token = 0xFF;
	        while (token == 0xFF)
        {
            token = SD_SPI_ReadWrite(0xFF);
            if ((HAL_GetTick() - start) > 200)
            {
                if (count > 1)
                {
                    const uint8_t stop_cmd[6] = {SD_CMD12, 0, 0, 0, 0, 0xFF};
                    for (uint8_t i = 0; i < 6U; i++)
                    {
                        SD_SPI_ReadWrite(stop_cmd[i]);
                    }
                    SD_SPI_ReadWrite(0xFF);
                }
                SD_CS_HIGH();
                SD_SPI_ReadWrite(0xFF);
                return RES_ERROR;
            }
        }

        if (token != 0xFE)
        {
            SD_CS_HIGH();
            SD_SPI_ReadWrite(0xFF);
            return RES_ERROR;
        }

        if (!SD_SPI_ReceiveDMA(&buff[s * 512], 512, 200))
        {
            SD_CS_HIGH();
            SD_SPI_ReadWrite(0xFF);
            return RES_ERROR;
        }

        /* 2 bajty CRC na końcu bloku danych */
        SD_SPI_ReadWrite(0xFF);
        SD_SPI_ReadWrite(0xFF);
    }

    if (count > 1)
    {
        const uint8_t stop_cmd[6] = {SD_CMD12, 0, 0, 0, 0, 0xFF};
        for (uint8_t i = 0; i < 6U; i++)
        {
            SD_SPI_ReadWrite(stop_cmd[i]);
        }
        SD_SPI_ReadWrite(0xFF);
    }

    SD_CS_HIGH();
    SD_SPI_ReadWrite(0xFF);
    return RES_OK;
 /* USER CODE END READ */
}

/**
  * @brief  Writes Sector(s)
  * @param  pdrv: Physical drive number (0..)
  * @param  *buff: Data to be written
  * @param  sector: Sector address (LBA)
  * @param  count: Number of sectors to write (1..128)
  * @retval DRESULT: Operation result
  */
#if _USE_WRITE == 1
DRESULT USER_write (
	BYTE pdrv,          /* Physical drive nmuber to identify the drive */
	const BYTE *buff,   /* Data to be written */
	DWORD sector,       /* Sector address in LBA */
	UINT count          /* Number of sectors to write */
)
{
  /* USER CODE BEGIN WRITE */
  /* USER CODE HERE */
	uint8_t r1 = 0xFF;
    uint8_t resp = 0xFF;
    uint32_t addr = sd_block_addressed ? sector : (sector * 512);
    uint8_t multi = (count > 1) ? 1 : 0;
    uint8_t cmd = multi ? SD_CMD25 : SD_CMD24;
    uint8_t data_token = multi ? 0xFC : 0xFE;

    if ((pdrv != 0) || (count == 0) || (buff == NULL))
    {
        return RES_PARERR;
    }
    if ((Stat & STA_NOINIT) != 0)
    {
        return RES_NOTRDY;
    }

    SD_CS_LOW();
    {
        const uint8_t frame[6] = {
            cmd,
            (uint8_t)(addr >> 24),
            (uint8_t)(addr >> 16),
            (uint8_t)(addr >> 8),
            (uint8_t)(addr),
            0xFFU
        };
        for (uint8_t i = 0; i < 6; i++)
        {
            SD_SPI_ReadWrite(frame[i]);
        }
    }

    for (uint16_t retry = 0; retry < 20U; retry++)
    {
        r1 = SD_SPI_ReadWrite(0xFF);
        if ((r1 & 0x80) == 0U)
        {
            break;
        }
    }

    if (r1 != 0x00)
    {
        SD_CS_HIGH();
        SD_SPI_ReadWrite(0xFF);
        return RES_ERROR;
    }

    for (UINT s = 0; s < count; s++)
    {
        uint32_t start;
        SD_SPI_ReadWrite(0xFF);
        SD_SPI_ReadWrite(data_token);
        if (!SD_SPI_TransmitDMA(&buff[s * 512], 512, 200))
        {
            SD_CS_HIGH();
            SD_SPI_ReadWrite(0xFF);
            return RES_ERROR;
        }

        /* 2 bajty dummy CRC */
        SD_SPI_ReadWrite(0xFF);
        SD_SPI_ReadWrite(0xFF);

        /* Data response token: bity [4:1] == 0101 (0x05) oznaczają akceptację danych */
        resp = SD_SPI_ReadWrite(0xFF);
        if ((resp & 0x1F) != 0x05)
        {
            SD_CS_HIGH();
            SD_SPI_ReadWrite(0xFF);
            return RES_ERROR;
        }

        /* Oczekiwanie aż karta zakończy programowanie sektora (linia != 0x00) */
        start = HAL_GetTick();
        while (SD_SPI_ReadWrite(0xFF) == 0x00)
        {
            if ((HAL_GetTick() - start) > 500)
            {
                SD_CS_HIGH();
                SD_SPI_ReadWrite(0xFF);
                return RES_ERROR;
            }
        }
    }

    if (multi)
    {
        uint32_t start;
        SD_SPI_ReadWrite(0xFD); /* Stop Tran token dla CMD25 */
        SD_SPI_ReadWrite(0xFF);
        start = HAL_GetTick();
        while (SD_SPI_ReadWrite(0xFF) == 0x00)
        {
            if ((HAL_GetTick() - start) > 500)
            {
                SD_CS_HIGH();
                SD_SPI_ReadWrite(0xFF);
                return RES_ERROR;
            }
        }
    }

    SD_CS_HIGH();
    SD_SPI_ReadWrite(0xFF);
    return RES_OK;
  /* USER CODE END WRITE */
}
#endif /* _USE_WRITE == 1 */

/**
  * @brief  I/O control operation
  * @param  pdrv: Physical drive number (0..)
  * @param  cmd: Control code
  * @param  *buff: Buffer to send/receive control data
  * @retval DRESULT: Operation result
  */
#if _USE_IOCTL == 1
DRESULT USER_ioctl (
	BYTE pdrv,      /* Physical drive nmuber (0..) */
	BYTE cmd,       /* Control code */
	void *buff      /* Buffer to send/receive control data */
)
{
  /* USER CODE BEGIN IOCTL */
	DRESULT res = RES_ERROR;

    if (pdrv != 0)
    {
        return RES_PARERR;
    }
    if ((Stat & STA_NOINIT) != 0)
    {
        return RES_NOTRDY;
    }

    switch (cmd)
    {
        case CTRL_SYNC:
        {
            uint32_t start = HAL_GetTick();
            SD_CS_LOW();
            SD_SPI_ReadWrite(0xFF);
            res = RES_ERROR;
            while ((HAL_GetTick() - start) <= 500)
            {
                if (SD_SPI_ReadWrite(0xFF) == 0xFF)
                {
                    res = RES_OK;
                    break;
                }
            }
            SD_CS_HIGH();
            SD_SPI_ReadWrite(0xFF);
            break;
        }

        case GET_SECTOR_SIZE:
            if (buff != NULL)
            {
                *(WORD *)buff = 512;
                res = RES_OK;
            }
            break;

        case GET_BLOCK_SIZE:
            if (buff != NULL)
            {
                *(DWORD *)buff = 1;
                res = RES_OK;
            }
            break;

        case GET_SECTOR_COUNT:
            /* Opcjonalnie można tu odczytać rejestr CSD (CMD9) i policzyć liczbę sektorów */
            res = RES_ERROR;
            break;

        default:
            res = RES_PARERR;
            break;
    }

    return res;
  /* USER CODE END IOCTL */
}
#endif /* _USE_IOCTL == 1 */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
