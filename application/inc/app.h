#ifndef APP_H
#define APP_H

#include "bsp_err.h"

typedef enum
{
    APP_STATE_IDLE = 0,
    APP_STATE_RUN,
    APP_STATE_FAULT
} app_state_t;

bsp_err_t app_init(void);
void app_loop(void);
void app_set_state(app_state_t state);
app_state_t app_get_state(void);

#endif
