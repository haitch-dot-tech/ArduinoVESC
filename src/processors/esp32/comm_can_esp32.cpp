#include "comm_can_esp32.hpp"

twai_node_handle_t node_hdl = NULL;

static bool can_rx_cb(twai_node_handle_t handle, const twai_rx_done_event_data_t *edata, void *user_ctx)
{
    uint8_t recv_buff[8];
    twai_frame_t rx_frame = {
        .buffer = recv_buff,
        .buffer_len = sizeof(recv_buff),
    };
    if (ESP_OK == twai_node_receive_from_isr(handle, &rx_frame)) {
        add_data({rx_frame.header.id, {recv_buff[0], recv_buff[1], recv_buff[2], recv_buff[3], recv_buff[4], recv_buff[5], recv_buff[6], recv_buff[7]}, rx_frame.header.dlc});
    }
    return false;
}

bool can_control_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud)
{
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

    // Set callbacks
    twai_event_callbacks_t user_cbs = {
        .on_rx_done = can_rx_cb,
    };

    if (twai_node_register_event_callbacks(node_hdl, &user_cbs, NULL) != ESP_OK)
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

bool can_control_deinit(void)
{
    if (node_hdl)
    {
        if (twai_node_disable(node_hdl) != ESP_OK)
        {
            return false;
        }
        if (twai_node_delete(node_hdl) != ESP_OK)
        {
            return false;
        }

        node_hdl = NULL;
        
        return true;
    }
    return false;
}

can_message can_control_receive(void)
{
    return read_data();
}
