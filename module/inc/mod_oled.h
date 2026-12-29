#ifndef MOD_OLED_H
#define MOD_OLED_H

#include <stdint.h>
#include "bsp_err.h"

#define MOD_OLED_I2C_ADDR 0x3C

bsp_err_t mod_oled_init(void);
bsp_err_t mod_oled_write_command(uint8_t command);
bsp_err_t mod_oled_write_data(const uint8_t *data, uint16_t len);
bsp_err_t mod_oled_clear(void);
bsp_err_t mod_oled_flush(void);
bsp_err_t mod_oled_show_char(uint8_t page, uint8_t column, char ch);
bsp_err_t mod_oled_show_string(uint8_t page, uint8_t column,
                               const char *text);

#endif
