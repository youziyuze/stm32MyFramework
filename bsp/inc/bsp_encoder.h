#ifndef BSP_ENCODER_H
#define BSP_ENCODER_H

#include <stdint.h>
#include "bsp_err.h"

bsp_err_t bsp_encoder_init(void);
int16_t bsp_encoder_get_count(void);
void bsp_encoder_reset(void);

#endif
