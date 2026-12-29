#ifndef MOD_MOTOR_H
#define MOD_MOTOR_H

#include <stdint.h>
#include "bsp_err.h"

typedef enum
{
    MOD_MOTOR_A = 0,
    MOD_MOTOR_B,
    MOD_MOTOR_COUNT
} mod_motor_id_t;

bsp_err_t mod_motor_init(void);
void mod_motor_enable(uint8_t enable);
bsp_err_t mod_motor_set_duty(mod_motor_id_t motor, int16_t duty);
bsp_err_t mod_motor_stop(mod_motor_id_t motor);

#endif
