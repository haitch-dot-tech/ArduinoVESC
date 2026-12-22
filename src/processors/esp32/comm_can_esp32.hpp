#pragma once

#include <Arduino.h>

#include <esp_twai.h>
#include <esp_twai_onchip.h>

#include <can_helpers.hpp>

extern volatile unsigned int can_rx_callback_count;
extern volatile unsigned int can_rx_error_count;
extern volatile unsigned int can_status_count;

bool can_control_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud);
bool can_control_deinit(void);
bool can_control_process_rx(void);
bool can_control_transmit(const can_message &message, int timeout_ms = 0);
