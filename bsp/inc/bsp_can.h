#ifndef BSP_CAN_H
#define BSP_CAN_H

#include <stdint.h>
#include "bsp_err.h"

#define BSP_CAN_RX_QUEUE_SIZE 16u

bsp_err_t bsp_can_init(void);

bsp_err_t bsp_can_send(uint32_t std_id,
                       const uint8_t *data,
                       uint8_t len);

bsp_err_t bsp_can_send_blocking(uint32_t std_id,
                                const uint8_t *data,
                                uint8_t len,
                                uint32_t timeout);

bsp_err_t bsp_can_receive(uint32_t *std_id,
                          uint8_t *data,
                          uint8_t *len);

bsp_err_t bsp_can_read_received(uint32_t *std_id,
                                uint8_t *data,
                                uint8_t *len);

uint8_t bsp_can_rx_available(void);

#endif
