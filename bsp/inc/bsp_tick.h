#ifndef BSP_TICK_H
#define BSP_TICK_H

#include <stdint.h>
#include "bsp_err.h"

bsp_err_t bsp_tick_init(void);
uint32_t bsp_tick_get(void);

#endif
