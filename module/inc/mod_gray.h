#ifndef MOD_GRAY_H
#define MOD_GRAY_H

#include <stdint.h>
#include "bsp_err.h"

#define MOD_GRAY_CHANNELS 8u

bsp_err_t mod_gray_init(void);
bsp_err_t mod_gray_process(void);
bsp_err_t mod_gray_get(uint16_t raw[MOD_GRAY_CHANNELS]);
bsp_err_t mod_gray_get_position(int32_t *position);
void mod_gray_set_invert(uint8_t enable);
void mod_gray_invalidate(void);

#endif
