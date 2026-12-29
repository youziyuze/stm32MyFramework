#ifndef MOD_ENCODER_H
#define MOD_ENCODER_H

#include <stdint.h>
#include "bsp_err.h"

bsp_err_t mod_encoder_init(void);
void mod_encoder_update(void);
int16_t mod_encoder_get_count(void);
int32_t mod_encoder_get_speed_cps(void);
void mod_encoder_reset(void);

#endif
