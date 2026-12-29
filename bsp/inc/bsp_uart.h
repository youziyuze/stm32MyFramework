#ifndef BSP_UART_H
#define BSP_UART_H

#include <stdint.h>
#include <stddef.h>
#include "bsp_err.h"

bsp_err_t bsp_uart_write(const uint8_t *data, size_t len);
bsp_err_t bsp_uart2_start_receive(void);
uint16_t bsp_uart2_read(uint8_t *data, uint16_t max_len);

#endif
