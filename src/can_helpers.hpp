#pragma once

#include <Arduino.h>
#include <deque>

#define CAN_BUFFER_SIZE 10

struct can_message
{
    uint32_t id;     // CAN message identifier
    uint8_t data[8]; // Data payload (up to 8 bytes)
    uint16_t dlc;     // Length of the data payload (0-8)
};

void add_data(const can_message &packet);
can_message read_data(void);
