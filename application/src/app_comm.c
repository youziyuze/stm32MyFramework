#include "app.h"
#include "app_internal.h"
#include "bsp_can.h"
#include "bsp_check.h"
#include "mod_encoder.h"
#include "mod_gray.h"

bsp_err_t app_comm_100ms(void)
{
    uint8_t data[8];
    int16_t count = mod_encoder_get_count();
    int16_t speed = (int16_t)mod_encoder_get_speed_cps();
    int32_t position = 0;
    uint8_t position_valid =
        (mod_gray_get_position(&position) == BSP_OK) ? 1u : 0u;
    uint16_t raw_position = (uint16_t)(int16_t)position;

    data[0] = (uint8_t)app_get_state();
    data[1] = (uint8_t)((uint16_t)count & 0xFFu);
    data[2] = (uint8_t)(((uint16_t)count >> 8) & 0xFFu);
    data[3] = (uint8_t)((uint16_t)speed & 0xFFu);
    data[4] = (uint8_t)(((uint16_t)speed >> 8) & 0xFFu);
    data[5] = (uint8_t)(raw_position & 0xFFu);
    data[6] = (uint8_t)((raw_position >> 8) & 0xFFu);
    data[7] = position_valid;

    {
        bsp_err_t err = bsp_can_send(0x100u, data, 8);
        uint16_t crc;
        uint8_t crc_data[2];

        if (err != BSP_OK)
        {
            return err;
        }

        crc = bsp_check_crc16(data, 8);
        crc_data[0] = (uint8_t)(crc & 0xFFu);
        crc_data[1] = (uint8_t)((crc >> 8) & 0xFFu);

        return bsp_can_send(0x101u, crc_data, 2);
    }
}
