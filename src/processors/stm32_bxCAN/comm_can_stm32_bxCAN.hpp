#pragma once

#include <Arduino.h>

#if defined(STM32F1)
    #include "stm32f1xx_hal.h"
    #include "stm32f1xx_hal_can.h"
#elif defined(STM32F2)
    #include "stm32f2xx_hal.h"
    #include "stm32f2xx_hal_can.h"
#elif defined(STM32F3)
    #include "stm32f3xx_hal.h"
    #include "stm32f3xx_hal_can.h"
#elif defined(STM32F4)
    #include "stm32f4xx_hal.h"
    #include "stm32f4xx_hal_can.h"
#endif

extern CAN_HandleTypeDef hcan1;

inline bool can_control_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud)
{
    // This implementation uses CAN1 on PB9 TX / PB8 RX; pin arguments are ignored.
    (void)tx_pin;
    (void)rx_pin;

    constexpr unsigned int time_quanta_per_bit = 14;
    const unsigned int can_clock_hz = HAL_RCC_GetPCLK1Freq();
    const unsigned long long clock_per_bit =
        static_cast<unsigned long long>(baud) * time_quanta_per_bit;

    if (baud == 0 || clock_per_bit == 0 || can_clock_hz % clock_per_bit != 0)
    {
        // unsupported baud/clock combination
        return false;
    }

    const unsigned long long prescaler = can_clock_hz / clock_per_bit;
    if (prescaler < 1 || prescaler > 1024)
    {
        // prescaler out of range
        return false;
    }

    hcan1.Instance = CAN1;

    // Bit timing
    hcan1.Init.Prescaler = static_cast<unsigned int>(prescaler);

    hcan1.Init.Mode = CAN_MODE_NORMAL;

    hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;

    hcan1.Init.TimeSeg1 = CAN_BS1_11TQ;

    hcan1.Init.TimeSeg2 = CAN_BS2_2TQ;

    // Operating configuration
    hcan1.Init.TimeTriggeredMode = DISABLE;

    hcan1.Init.AutoBusOff = ENABLE;

    hcan1.Init.AutoWakeUp = DISABLE;

    hcan1.Init.AutoRetransmission = ENABLE;

    hcan1.Init.ReceiveFifoLocked = DISABLE;

    hcan1.Init.TransmitFifoPriority = DISABLE;

    if (HAL_CAN_Init(&hcan1) != HAL_OK)
    {
        return false;
    }

    CAN_FilterTypeDef filter = {};

    filter.FilterBank = 0;

    filter.FilterMode = CAN_FILTERMODE_IDMASK;

    filter.FilterScale = CAN_FILTERSCALE_32BIT;

    filter.FilterIdHigh = 0x0000;
    filter.FilterIdLow = 0x0000;

    filter.FilterMaskIdHigh = 0x0000;
    filter.FilterMaskIdLow = 0x0000;

    filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;

    filter.FilterActivation = ENABLE;

    // CAN1 owns filter banks 0-13
    filter.SlaveStartFilterBank = 14;

    if (HAL_CAN_ConfigFilter(&hcan1, &filter) != HAL_OK)
    {
        return false;
    }

    if (HAL_CAN_Start(&hcan1) != HAL_OK)
    {
        return false;
    }

    return true;
}
