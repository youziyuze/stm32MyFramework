#include "bsp_uart.h"
#include "usart.h"

#include <stddef.h>

bsp_err_t bsp_uart_write(const uint8_t *data, size_t len)
{
    if (data == NULL)
    {
        return BSP_ERR_PARAM;
    }

    if (len == 0)
    {
        return BSP_OK;
    }

    return bsp_err_from_hal_status((int)HAL_UART_Transmit(&huart6,
                                                         (uint8_t *)data,
                                                         (uint16_t)len,
                                                         100));
}

bsp_err_t bsp_uart2_start_receive(void)
{
    return BSP_ERR_UNSUPPORTED;
}

uint16_t bsp_uart2_read(uint8_t *data, uint16_t max_len)
{
    (void)data;
    (void)max_len;
    return 0;
}
