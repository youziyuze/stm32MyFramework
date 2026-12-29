#include "bsp_check.h"

#include <stddef.h>

uint16_t bsp_check_crc16(const uint8_t *data, uint16_t len)
{
    uint16_t crc = 0xFFFFu;
    uint16_t i;
    uint8_t bit;

    if (data == NULL)
    {
        return 0;
    }

    for (i = 0; i < len; i++)
    {
        crc ^= (uint16_t)data[i] << 8;

        for (bit = 0; bit < 8u; bit++)
        {
            if ((crc & 0x8000u) != 0u)
            {
                crc = (uint16_t)((crc << 1) ^ 0x1021u);
            }
            else
            {
                crc = (uint16_t)(crc << 1);
            }
        }
    }

    return crc;
}

bsp_err_t bsp_check_crc16_verify(const uint8_t *data,
                                 uint16_t len,
                                 uint16_t expected)
{
    if (data == NULL)
    {
        return BSP_ERR_PARAM;
    }

    if (bsp_check_crc16(data, len) != expected)
    {
        return BSP_ERR_DATA;
    }

    return BSP_OK;
}
