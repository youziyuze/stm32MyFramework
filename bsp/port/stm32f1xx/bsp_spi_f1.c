#include "bsp_spi.h"
#include "spi.h"

#include <stddef.h>

static void bsp_spi_cs_low(void)
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
}

static void bsp_spi_cs_high(void)
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

bsp_err_t bsp_spi_init(void)
{
    bsp_spi_cs_high();
    return BSP_OK;
}

bsp_err_t bsp_spi_transmit(const uint8_t *data,
                           uint16_t len,
                           uint32_t timeout)
{
    HAL_StatusTypeDef status;

    if (data == NULL || len == 0)
    {
        return BSP_ERR_PARAM;
    }

    bsp_spi_cs_low();
    status = HAL_SPI_Transmit(&hspi1, (uint8_t *)data, len, timeout);
    bsp_spi_cs_high();

    return bsp_err_from_hal_status((int)status);
}

bsp_err_t bsp_spi_receive(uint8_t *data,
                          uint16_t len,
                          uint32_t timeout)
{
    HAL_StatusTypeDef status;

    if (data == NULL || len == 0)
    {
        return BSP_ERR_PARAM;
    }

    bsp_spi_cs_low();
    status = HAL_SPI_Receive(&hspi1, data, len, timeout);
    bsp_spi_cs_high();

    return bsp_err_from_hal_status((int)status);
}

bsp_err_t bsp_spi_transmit_receive(const uint8_t *tx_data,
                                   uint8_t *rx_data,
                                   uint16_t len,
                                   uint32_t timeout)
{
    HAL_StatusTypeDef status;

    if (tx_data == NULL || rx_data == NULL || len == 0)
    {
        return BSP_ERR_PARAM;
    }

    bsp_spi_cs_low();
    status = HAL_SPI_TransmitReceive(&hspi1,
                                     (uint8_t *)tx_data,
                                     rx_data,
                                     len,
                                     timeout);
    bsp_spi_cs_high();

    return bsp_err_from_hal_status((int)status);
}

bsp_err_t bsp_spi_transmit_dma(const uint8_t *data,
                               uint16_t len)
{
    HAL_StatusTypeDef status;

    if (data == NULL || len == 0)
    {
        return BSP_ERR_PARAM;
    }

    bsp_spi_cs_low();
    status = HAL_SPI_Transmit_DMA(&hspi1, (uint8_t *)data, len);
    if (status != HAL_OK)
    {
        bsp_spi_cs_high();
    }

    return bsp_err_from_hal_status((int)status);
}

bsp_err_t bsp_spi_transmit_receive_dma(const uint8_t *tx_data,
                                       uint8_t *rx_data,
                                       uint16_t len)
{
    HAL_StatusTypeDef status;

    if (tx_data == NULL || rx_data == NULL || len == 0)
    {
        return BSP_ERR_PARAM;
    }

    bsp_spi_cs_low();
    status = HAL_SPI_TransmitReceive_DMA(&hspi1,
                                         (uint8_t *)tx_data,
                                         rx_data,
                                         len);
    if (status != HAL_OK)
    {
        bsp_spi_cs_high();
    }

    return bsp_err_from_hal_status((int)status);
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        bsp_spi_cs_high();
    }
}

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        bsp_spi_cs_high();
    }
}

void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        bsp_spi_cs_high();
    }
}
