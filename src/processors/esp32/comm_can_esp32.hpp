#pragma once

#include <Arduino.h>

#include <esp_twai.h>
#include <esp_twai_onchip.h>

#include <can_helpers.hpp>

bool can_control_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud);
bool can_control_deinit(void);

can_message can_control_receive(void);
