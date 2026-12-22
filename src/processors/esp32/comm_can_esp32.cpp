#include "comm_can_esp32.hpp"
#include <status_parse.hpp>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

twai_node_handle_t node_hdl = NULL;
static QueueHandle_t rx_queue = NULL;

static bool can_rx_cb(twai_node_handle_t handle, const twai_rx_done_event_data_t *edata, void *user_ctx)
{
    (void)edata;
    (void)user_ctx;
    can_rx_callback_count = can_rx_callback_count + 1;

    uint8_t recv_buff[8];
    twai_frame_t rx_frame = {
        .buffer = recv_buff,
        .buffer_len = sizeof(recv_buff),
    };
    if (twai_node_receive_from_isr(handle, &rx_frame) == ESP_OK) {
        can_rx_count = can_rx_count + 1;

        if (rx_frame.header.fdf || rx_frame.header.dlc > TWAI_FRAME_MAX_DLC) {
            can_rx_error_count = can_rx_error_count + 1;
            return false;
        }

        can_message message = {};
        message.id = rx_frame.header.id;
        message.dlc = rx_frame.header.dlc;
        for (size_t index = 0; index < rx_frame.header.dlc; ++index) {
            message.data[index] = rx_frame.buffer[index];
        }

        BaseType_t higher_priority_task_woken = pdFALSE;
        if (xQueueSendFromISR(rx_queue, &message, &higher_priority_task_woken) != pdTRUE) {
            can_rx_error_count = can_rx_error_count + 1;
        }
        return higher_priority_task_woken == pdTRUE;
    }
    can_rx_error_count = can_rx_error_count + 1;
    return false;
}

bool can_control_process_rx(void)
{
    bool parsed_status = false;
    can_message message = {};

    while (rx_queue != NULL && xQueueReceive(rx_queue, &message, 0) == pdTRUE) {
        if (status_parse(message)) {
            can_status_count = can_status_count + 1;
            parsed_status = true;
        }
    }

    return parsed_status;
}

bool can_control_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud)
{
    if (node_hdl != NULL || rx_queue != NULL) {
        return false;
    }

    twai_onchip_node_config_t node_config = {};
    
    node_config.io_cfg.tx = gpio_num_t(tx_pin);               // TWAI TX GPIO pin
    node_config.io_cfg.rx = gpio_num_t(rx_pin);               // TWAI RX GPIO pin
    node_config.io_cfg.quanta_clk_out = GPIO_NUM_NC;
    node_config.io_cfg.bus_off_indicator = GPIO_NUM_NC;
    node_config.bit_timing.bitrate = baud;
    node_config.tx_queue_depth = 5;          // Transmit queue depth set to 5
    node_config.intr_priority = 3;           // Interrupt priority set to 3

    rx_queue = xQueueCreate(32, sizeof(can_message));
    if (rx_queue == NULL) {
        return false;
    }

    // Create a new TWAI controller driver instance
    if (twai_new_node_onchip(&node_config, &node_hdl) != ESP_OK) 
    {
        vQueueDelete(rx_queue);
        rx_queue = NULL;
        return false;
    }

    // Set callbacks
    twai_event_callbacks_t user_cbs = {
        .on_rx_done = can_rx_cb,
    };

    if (twai_node_register_event_callbacks(node_hdl, &user_cbs, NULL) != ESP_OK)
    {
        twai_node_delete(node_hdl);
        node_hdl = NULL;
        vQueueDelete(rx_queue);
        rx_queue = NULL;
        return false;
    }

    // Enable the TWAI controller
    if (twai_node_enable(node_hdl) != ESP_OK) 
    {
        twai_node_delete(node_hdl);
        node_hdl = NULL;
        vQueueDelete(rx_queue);
        rx_queue = NULL;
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
        vQueueDelete(rx_queue);
        rx_queue = NULL;
        
        return true;
    }
    return false;
}
