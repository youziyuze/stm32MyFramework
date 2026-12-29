#include "mod_oled.h"
#include "bsp_i2c.h"

#include <stddef.h>
#include <string.h>

#define MOD_OLED_DATA_MAX 128
#define MOD_OLED_PAGES 8
#define MOD_OLED_WIDTH 128

static const uint8_t s_init_cmds[] =
{
    0xAE,
    0xD5, 0x80,
    0xA8, 0x3F,
    0xD3, 0x00,
    0x40,
    0x8D, 0x14,
    0x20, 0x02,
    0xA1,
    0xC8,
    0xDA, 0x12,
    0x81, 0xCF,
    0xD9, 0xF1,
    0xDB, 0x40,
    0xA4,
    0xA6,
    0x2E,
    0xAF
};

static uint8_t s_framebuffer[MOD_OLED_PAGES][MOD_OLED_WIDTH];

static const uint8_t s_font_digits[10][5] =
{
    {0x3E, 0x51, 0x49, 0x45, 0x3E},
    {0x00, 0x42, 0x7F, 0x40, 0x00},
    {0x42, 0x61, 0x51, 0x49, 0x46},
    {0x21, 0x41, 0x45, 0x4B, 0x31},
    {0x18, 0x14, 0x12, 0x7F, 0x10},
    {0x27, 0x45, 0x45, 0x45, 0x39},
    {0x3C, 0x4A, 0x49, 0x49, 0x30},
    {0x01, 0x71, 0x09, 0x05, 0x03},
    {0x36, 0x49, 0x49, 0x49, 0x36},
    {0x06, 0x49, 0x49, 0x29, 0x1E}
};

static const uint8_t s_font_upper[26][5] =
{
    {0x7E, 0x11, 0x11, 0x11, 0x7E},
    {0x7F, 0x49, 0x49, 0x49, 0x36},
    {0x3E, 0x41, 0x41, 0x41, 0x22},
    {0x7F, 0x41, 0x41, 0x22, 0x1C},
    {0x7F, 0x49, 0x49, 0x49, 0x41},
    {0x7F, 0x09, 0x09, 0x09, 0x01},
    {0x3E, 0x41, 0x49, 0x49, 0x7A},
    {0x7F, 0x08, 0x08, 0x08, 0x7F},
    {0x00, 0x41, 0x7F, 0x41, 0x00},
    {0x20, 0x40, 0x41, 0x3F, 0x01},
    {0x7F, 0x08, 0x14, 0x22, 0x41},
    {0x7F, 0x40, 0x40, 0x40, 0x40},
    {0x7F, 0x02, 0x0C, 0x02, 0x7F},
    {0x7F, 0x04, 0x08, 0x10, 0x7F},
    {0x3E, 0x41, 0x41, 0x41, 0x3E},
    {0x7F, 0x09, 0x09, 0x09, 0x06},
    {0x3E, 0x41, 0x51, 0x21, 0x5E},
    {0x7F, 0x09, 0x19, 0x29, 0x46},
    {0x46, 0x49, 0x49, 0x49, 0x31},
    {0x01, 0x01, 0x7F, 0x01, 0x01},
    {0x3F, 0x40, 0x40, 0x40, 0x3F},
    {0x1F, 0x20, 0x40, 0x20, 0x1F},
    {0x3F, 0x40, 0x38, 0x40, 0x3F},
    {0x63, 0x14, 0x08, 0x14, 0x63},
    {0x07, 0x08, 0x70, 0x08, 0x07},
    {0x61, 0x51, 0x49, 0x45, 0x43}
};

static const uint8_t s_font_space[5] = {0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8_t s_font_dash[5] = {0x08, 0x08, 0x08, 0x08, 0x08};
static const uint8_t s_font_dot[5] = {0x00, 0x60, 0x60, 0x00, 0x00};
static const uint8_t s_font_colon[5] = {0x00, 0x36, 0x36, 0x00, 0x00};
static const uint8_t s_font_slash[5] = {0x20, 0x10, 0x08, 0x04, 0x02};
static const uint8_t s_font_percent[5] = {0x23, 0x13, 0x08, 0x64, 0x62};

static const uint8_t *mod_oled_get_glyph(char ch)
{
    if (ch >= 'a' && ch <= 'z')
    {
        ch = (char)(ch - 32);
    }

    if (ch >= '0' && ch <= '9')
    {
        return s_font_digits[ch - '0'];
    }

    if (ch >= 'A' && ch <= 'Z')
    {
        return s_font_upper[ch - 'A'];
    }

    switch (ch)
    {
    case '-':
        return s_font_dash;
    case '.':
        return s_font_dot;
    case ':':
        return s_font_colon;
    case '/':
        return s_font_slash;
    case '%':
        return s_font_percent;
    default:
        return s_font_space;
    }
}

bsp_err_t mod_oled_write_command(uint8_t command)
{
    uint8_t data[2];

    data[0] = 0x00;
    data[1] = command;

    return bsp_i2c_write(MOD_OLED_I2C_ADDR, data, 2, 100);
}

bsp_err_t mod_oled_write_data(const uint8_t *data, uint16_t len)
{
    uint8_t buffer[MOD_OLED_DATA_MAX + 1];

    if (data == NULL || len == 0 || len > MOD_OLED_DATA_MAX)
    {
        return BSP_ERR_PARAM;
    }

    buffer[0] = 0x40;
    memcpy(&buffer[1], data, len);

    return bsp_i2c_write(MOD_OLED_I2C_ADDR, buffer, (uint16_t)(len + 1), 100);
}

bsp_err_t mod_oled_flush(void)
{
    uint8_t page;
    bsp_err_t status;

    for (page = 0; page < MOD_OLED_PAGES; page++)
    {
        status = mod_oled_write_command((uint8_t)(0xB0 | page));
        if (status != BSP_OK)
        {
            return status;
        }

        status = mod_oled_write_command(0x00);
        if (status != BSP_OK)
        {
            return status;
        }

        status = mod_oled_write_command(0x10);
        if (status != BSP_OK)
        {
            return status;
        }

        status = mod_oled_write_data(s_framebuffer[page], MOD_OLED_WIDTH);
        if (status != BSP_OK)
        {
            return status;
        }
    }

    return BSP_OK;
}

bsp_err_t mod_oled_clear(void)
{
    memset(s_framebuffer, 0, sizeof(s_framebuffer));

    return mod_oled_flush();
}

bsp_err_t mod_oled_show_char(uint8_t page, uint8_t column, char ch)
{
    const uint8_t *glyph;
    uint8_t i;

    if (page >= MOD_OLED_PAGES)
    {
        return BSP_ERR_PARAM;
    }

    if ((uint16_t)column + 6u > MOD_OLED_WIDTH)
    {
        return BSP_ERR_PARAM;
    }

    glyph = mod_oled_get_glyph(ch);

    for (i = 0; i < 5u; i++)
    {
        s_framebuffer[page][column + i] = glyph[i];
    }

    s_framebuffer[page][column + 5u] = 0x00;

    return BSP_OK;
}

bsp_err_t mod_oled_show_string(uint8_t page,
                                       uint8_t column,
                                       const char *text)
{
    if (page >= MOD_OLED_PAGES || text == NULL)
    {
        return BSP_ERR_PARAM;
    }

    while (*text != '\0')
    {
        if ((uint16_t)column + 6u > MOD_OLED_WIDTH)
        {
            break;
        }

        if (mod_oled_show_char(page, column, *text) != BSP_OK)
        {
            return BSP_ERR_PARAM;
        }

        column = (uint8_t)(column + 6u);
        text++;
    }

    return mod_oled_flush();
}

bsp_err_t mod_oled_init(void)
{
    uint32_t i;
    bsp_err_t status;

    for (i = 0; i < sizeof(s_init_cmds); i++)
    {
        status = mod_oled_write_command(s_init_cmds[i]);
        if (status != BSP_OK)
        {
            return status;
        }
    }

    return mod_oled_clear();
}
