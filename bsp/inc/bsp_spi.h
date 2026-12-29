#ifndef BSP_SPI_H
#define BSP_SPI_H

#include <stdint.h>
#include "bsp_err.h"

bsp_err_t bsp_spi_init(void);

bsp_err_t bsp_spi_transmit(const uint8_t *data,
                           uint16_t len,
                           uint32_t timeout);

bsp_err_t bsp_spi_receive(uint8_t *data,
                          uint16_t len,
                          uint32_t timeout);

bsp_err_t bsp_spi_transmit_receive(const uint8_t *tx_data,
                                   uint8_t *rx_data,
                                   uint16_t len,
                                   uint32_t timeout);

bsp_err_t bsp_spi_transmit_dma(const uint8_t *data,
                               uint16_t len);

bsp_err_t bsp_spi_transmit_receive_dma(const uint8_t *tx_data,
                                       uint8_t *rx_data,
                                       uint16_t len);

#endif
