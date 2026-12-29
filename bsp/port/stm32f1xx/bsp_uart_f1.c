#include "bsp_uart.h"
#include "usart.h"

#define BSP_UART2_RX_BUFFER_SIZE 256u

static uint8_t s_uart2_rx_byte = 0;
static uint8_t s_uart2_rx_buffer[BSP_UART2_RX_BUFFER_SIZE];
static volatile uint16_t s_uart2_rx_head = 0;
static volatile uint16_t s_uart2_rx_tail = 0;
static uint8_t s_uart2_rx_started = 0;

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

    return bsp_err_from_hal_status((int)HAL_UART_Transmit(&huart1,
                                                         (uint8_t *)data,
                                                         (uint16_t)len,
                                                         100));
}

bsp_err_t bsp_uart2_start_receive(void)
{
    HAL_StatusTypeDef status;

    if (s_uart2_rx_started != 0)
    {
        return BSP_OK;
    }

    status = HAL_UART_Receive_IT(&huart2, &s_uart2_rx_byte, 1);
    if (status != HAL_OK)
    {
        return bsp_err_from_hal_status((int)status);
    }

    s_uart2_rx_started = 1;

    return BSP_OK;
}

uint16_t bsp_uart2_read(uint8_t *data, uint16_t max_len)
{
    uint16_t count = 0;

    if (data == NULL)
    {
        return 0;
    }

    while (count < max_len && s_uart2_rx_tail != s_uart2_rx_head)
    {
        data[count] = s_uart2_rx_buffer[s_uart2_rx_tail];
        s_uart2_rx_tail = (uint16_t)((s_uart2_rx_tail + 1u) % BSP_UART2_RX_BUFFER_SIZE);
        count++;
    }

    return count;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        uint16_t next = (uint16_t)((s_uart2_rx_head + 1u) % BSP_UART2_RX_BUFFER_SIZE);

        if (next != s_uart2_rx_tail)
        {
            s_uart2_rx_buffer[s_uart2_rx_head] = s_uart2_rx_byte;
            s_uart2_rx_head = next;
        }

        if (HAL_UART_Receive_IT(&huart2, &s_uart2_rx_byte, 1) != HAL_OK)
        {
            s_uart2_rx_started = 0;
        }
    }
}
