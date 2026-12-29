#include <stdio.h>
#include <string.h>

#include "bsp_check.h"
#include "bsp_err.h"
#include "bsp_log.h"
#include "bsp_uart.h"
#include "bsp_tick.h"
#include "mod_gray.h"

static char s_log_buffer[512];
static size_t s_log_len = 0;

static uint32_t s_tick = 0;
static uint8_t s_rx_data[256];
static size_t s_rx_len = 0;
static size_t s_rx_pos = 0;

static int s_failures = 0;
static int s_checks = 0;

#define CHECK(condition) \
    do { \
        s_checks++; \
        if (!(condition)) { \
            printf("FAIL line %d: %s\n", __LINE__, #condition); \
            s_failures++; \
        } \
    } while (0)

bsp_err_t bsp_uart_write(const uint8_t *data, size_t len)
{
    if (data == NULL)
    {
        return BSP_ERR_PARAM;
    }

    if (s_log_len + len >= sizeof(s_log_buffer))
    {
        return BSP_ERR_FULL;
    }

    memcpy(s_log_buffer + s_log_len, data, len);
    s_log_len += len;
    s_log_buffer[s_log_len] = '\0';
    return BSP_OK;
}

bsp_err_t bsp_uart2_start_receive(void)
{
    return BSP_OK;
}

uint16_t bsp_uart2_read(uint8_t *data, uint16_t max_len)
{
    uint16_t count = 0;

    if (data == NULL || s_rx_pos >= s_rx_len)
    {
        return 0;
    }

    while (count < max_len && s_rx_pos < s_rx_len)
    {
        data[count++] = s_rx_data[s_rx_pos++];
    }

    return count;
}

uint32_t bsp_tick_get(void)
{
    return s_tick;
}

static void reset_log(void)
{
    s_log_len = 0;
    s_log_buffer[0] = '\0';
}

static void feed_rx(const char *text)
{
    s_rx_len = strlen(text);
    s_rx_pos = 0;
    memcpy(s_rx_data, text, s_rx_len);
}

static void test_err(void)
{
    CHECK(strcmp(bsp_err_str(BSP_OK), "BSP_OK") == 0);
    CHECK(strcmp(bsp_err_str(BSP_ERR_TIMEOUT), "BSP_ERR_TIMEOUT") == 0);
    CHECK(strcmp(bsp_err_str(BSP_ERR_DATA), "BSP_ERR_DATA") == 0);
    CHECK(bsp_err_from_hal_status(0) == BSP_OK);
    CHECK(bsp_err_from_hal_status(1) == BSP_ERR_IO);
    CHECK(bsp_err_from_hal_status(2) == BSP_ERR_BUSY);
    CHECK(bsp_err_from_hal_status(3) == BSP_ERR_TIMEOUT);
}

static void test_crc(void)
{
    static const uint8_t text[] = "123456789";
    uint16_t crc = bsp_check_crc16(text, 9);

    CHECK(crc == 0x29B1u);
    CHECK(bsp_check_crc16_verify(text, 9, 0x29B1u) == BSP_OK);
    CHECK(bsp_check_crc16_verify(text, 9, 0x0000u) == BSP_ERR_DATA);
    CHECK(bsp_check_crc16_verify(NULL, 9, 0x29B1u) == BSP_ERR_PARAM);
}

static void test_log(void)
{
    reset_log();

    bsp_log_info("TAG", "hello");
    CHECK(strstr(s_log_buffer, "[TAG] hello") != NULL);

    reset_log();
    bsp_log_error("APP", BSP_ERR_TIMEOUT, "file.c", 42);
    CHECK(strstr(s_log_buffer, "[APP]") != NULL);
    CHECK(strstr(s_log_buffer, "BSP_ERR_TIMEOUT") != NULL);
    CHECK(strstr(s_log_buffer, "file.c:42") != NULL);
    CHECK(strstr(s_log_buffer, "\r\n") != NULL);
}

static void test_gray(void)
{
    uint16_t raw[8];
    int32_t position = 0;
    bsp_err_t err;

    s_tick = 0;
    feed_rx("$A,x1:0,x2:1,x3:2,x4:3,x5:4,x6:5,x7:6,x8:7#");
    mod_gray_init();

    err = mod_gray_process();
    CHECK(err == BSP_OK);

    err = mod_gray_get(raw);
    CHECK(err == BSP_OK);
    CHECK(raw[0] == 0);
    CHECK(raw[1] == 1);
    CHECK(raw[2] == 2);
    CHECK(raw[3] == 3);
    CHECK(raw[4] == 4);
    CHECK(raw[5] == 5);
    CHECK(raw[6] == 6);
    CHECK(raw[7] == 7);

    err = mod_gray_get_position(&position);
    CHECK(err == BSP_OK);
    CHECK(position == 3000);

    s_tick = 201;
    err = mod_gray_get(raw);
    CHECK(err == BSP_ERR_TIMEOUT);

    s_tick = 0;
    feed_rx("$A,x1:0,x2:1#");
    err = mod_gray_process();
    CHECK(err == BSP_ERR_DATA);
}

int main(void)
{
    test_err();
    test_crc();
    test_log();
    test_gray();

    printf("checks=%d failures=%d\n", s_checks, s_failures);

    return (s_failures == 0) ? 0 : 1;
}
