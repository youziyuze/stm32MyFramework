#ifndef BSP_CHECK_H
#define BSP_CHECK_H

#include <stdint.h>
#include "bsp_err.h"

uint16_t bsp_check_crc16(const uint8_t *data, uint16_t len);
bsp_err_t bsp_check_crc16_verify(const uint8_t *data,
                                 uint16_t len,
                                 uint16_t expected);

#endif
