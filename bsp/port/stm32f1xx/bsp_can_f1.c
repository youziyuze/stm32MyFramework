#include "bsp_can.h"
#include "can.h"

#include <stddef.h>
#include <string.h>

typedef struct
{
    uint32_t std_id;
    uint8_t data[8];
    uint8_t len;
} bsp_can_frame_t;

static bsp_can_frame_t s_rx_queue[BSP_CAN_RX_QUEUE_SIZE];
static volatile uint8_t s_rx_head = 0;
static volatile uint8_t s_rx_tail = 0;

bsp_err_t bsp_can_init(void)
{
    CAN_FilterTypeDef filter = {0};
    HAL_StatusTypeDef status;

    filter.FilterBank = 0;
    filter.FilterMode = CAN_FILTERMODE_IDMASK;
    filter.FilterScale = CAN_FILTERSCALE_32BIT;
    filter.FilterIdHigh = 0;
    filter.FilterIdLow = 0;
    filter.FilterMaskIdHigh = 0;
    filter.FilterMaskIdLow = 0;
    filter.FilterFIFOAssignment = CAN_RX_FIFO0;
    filter.FilterActivation = ENABLE;
    filter.SlaveStartFilterBank = 14;

    status = HAL_CAN_ConfigFilter(&hcan, &filter);
    if (status != HAL_OK)
    {
        return bsp_err_from_hal_status((int)status);
    }

    status = HAL_CAN_Start(&hcan);
    if (status != HAL_OK)
    {
        return bsp_err_from_hal_status((int)status);
    }

    status = HAL_CAN_ActivateNotification(&hcan,
                                          CAN_IT_RX_FIFO0_MSG_PENDING);
    if (status != HAL_OK)
    {
        return bsp_err_from_hal_status((int)status);
    }

    return BSP_OK;
}

bsp_err_t bsp_can_send(uint32_t std_id,
                       const uint8_t *data,
                       uint8_t len)
{
    CAN_TxHeaderTypeDef header = {0};
    uint32_t mailbox;
    HAL_StatusTypeDef status;

    if (data == NULL || len > 8)
    {
        return BSP_ERR_PARAM;
    }

    header.StdId = std_id;
    header.ExtId = 0;
    header.IDE = CAN_ID_STD;
    header.RTR = CAN_RTR_DATA;
    header.DLC = len;
    header.TransmitGlobalTime = DISABLE;

    status = HAL_CAN_AddTxMessage(&hcan, &header, (uint8_t *)data, &mailbox);
    return bsp_err_from_hal_status((int)status);
}

bsp_err_t bsp_can_send_blocking(uint32_t std_id,
                                const uint8_t *data,
                                uint8_t len,
                                uint32_t timeout)
{
    uint32_t start_tick;

    if (data == NULL || len > 8)
    {
        return BSP_ERR_PARAM;
    }

    start_tick = HAL_GetTick();

    while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan) == 0)
    {
        if ((uint32_t)(HAL_GetTick() - start_tick) >= timeout)
        {
            return BSP_ERR_TIMEOUT;
        }
    }

    return bsp_can_send(std_id, data, len);
}

bsp_err_t bsp_can_receive(uint32_t *std_id,
                          uint8_t *data,
                          uint8_t *len)
{
    CAN_RxHeaderTypeDef header = {0};
    HAL_StatusTypeDef status;

    if (std_id == NULL || data == NULL || len == NULL)
    {
        return BSP_ERR_PARAM;
    }

    if (HAL_CAN_GetRxFifoFillLevel(&hcan, CAN_RX_FIFO0) == 0)
    {
        return BSP_ERR_EMPTY;
    }

    status = HAL_CAN_GetRxMessage(&hcan, CAN_RX_FIFO0, &header, data);
    if (status != HAL_OK)
    {
        return bsp_err_from_hal_status((int)status);
    }

    *std_id = header.StdId;
    *len = (uint8_t)header.DLC;

    return BSP_OK;
}

bsp_err_t bsp_can_read_received(uint32_t *std_id,
                                uint8_t *data,
                                uint8_t *len)
{
    if (std_id == NULL || data == NULL || len == NULL)
    {
        return BSP_ERR_PARAM;
    }

    if (s_rx_tail == s_rx_head)
    {
        return BSP_ERR_EMPTY;
    }

    *std_id = s_rx_queue[s_rx_tail].std_id;
    *len = s_rx_queue[s_rx_tail].len;
    memcpy(data, s_rx_queue[s_rx_tail].data, *len);

    s_rx_tail = (uint8_t)((s_rx_tail + 1u) % BSP_CAN_RX_QUEUE_SIZE);

    return BSP_OK;
}

uint8_t bsp_can_rx_available(void)
{
    return (uint8_t)(s_rx_tail != s_rx_head);
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *can)
{
    CAN_RxHeaderTypeDef header = {0};
    uint8_t data[8];
    uint8_t next;

    if (can->Instance != CAN1)
    {
        return;
    }

    if (HAL_CAN_GetRxMessage(can, CAN_RX_FIFO0, &header, data) != HAL_OK)
    {
        return;
    }

    next = (uint8_t)((s_rx_head + 1u) % BSP_CAN_RX_QUEUE_SIZE);

    if (next != s_rx_tail)
    {
        s_rx_queue[s_rx_head].std_id = header.StdId;
        s_rx_queue[s_rx_head].len = (uint8_t)header.DLC;
        memcpy(s_rx_queue[s_rx_head].data, data, 8u);
        s_rx_head = next;
    }
}
