#pragma once

#include <Arduino.h>
#include <deque>

struct can_message
{
    uint32_t id;     // CAN message identifier
    uint8_t data[8]; // Data payload (up to 8 bytes)
    uint16_t dlc;     // Length of the data payload (0-8)
    bool extended = false;
};
