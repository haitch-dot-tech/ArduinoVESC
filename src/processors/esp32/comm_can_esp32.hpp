#pragma once

#include <Arduino.h>

#include <esp_twai.h>
#include <esp_twai_onchip.h>

inline bool can_control_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud)
{
    twai_node_handle_t node_hdl = NULL;
    twai_onchip_node_config_t node_config;
    
    node_config.io_cfg.tx = gpio_num_t(tx_pin);               // TWAI TX GPIO pin
    node_config.io_cfg.rx = gpio_num_t(rx_pin);               // TWAI RX GPIO pin
    node_config.bit_timing.bitrate = baud;
    node_config.tx_queue_depth = 5;          // Transmit queue depth set to 5
    node_config.intr_priority = 1;           // Interrupt priority set to 1

    // Create a new TWAI controller driver instance
    if (twai_new_node_onchip(&node_config, &node_hdl) != ESP_OK) 
    {
        return false;
    }

    // Enable the TWAI controller
    if (twai_node_enable(node_hdl) != ESP_OK) 
    {
        return false;
    }
    return true;
}
