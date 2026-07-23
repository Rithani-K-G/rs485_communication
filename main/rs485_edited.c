static void echo_task(void *arg)
{
    const int uart_num = ECHO_UART_PORT;

    uart_config_t uart_config = {
        .baud_rate = BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .rx_flow_ctrl_thresh = 122,
        .source_clk = UART_SCLK_DEFAULT,
    };

    esp_log_level_set(TAG, ESP_LOG_INFO);

    ESP_LOGI(TAG, "Start RS485 Master-Slave Communication");

    // Install UART driver
    ESP_ERROR_CHECK(uart_driver_install(uart_num, BUF_SIZE * 2, 0, 0, NULL, 0));

    // Configure UART
    ESP_ERROR_CHECK(uart_param_config(uart_num, &uart_config));

#if CONFIG_IDF_TARGET_ESP32
    ESP_ERROR_CHECK(uart_set_pin(uart_num, ECHO_TEST_TXD, ECHO_TEST_RXD, ECHO_TEST_RTS, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
#else
    ESP_ERROR_CHECK(uart_set_pin(uart_num, ECHO_TEST_TXD, ECHO_TEST_RXD, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, ECHO_TEST_DTR, UART_PIN_NO_CHANGE));
#endif

    // RS485 mode
    ESP_ERROR_CHECK(uart_set_mode(uart_num, UART_MODE_RS485_HALF_DUPLEX));

    // Timeout config
    ESP_ERROR_CHECK(uart_set_rx_timeout(uart_num, ECHO_READ_TOUT));

    // Allocate buffer
    uint8_t* data = (uint8_t*) malloc(BUF_SIZE);
    assert(data);

    ESP_LOGI(TAG, "Ready to receive commands...");

    while (1) {

        // 🔹 Step 1: Read incoming data from Pi (Master)
        int len = uart_read_bytes(uart_num, data, BUF_SIZE - 1, PACKET_READ_TICS);

        if (len > 0) {

    data[len] = '\0';   // make it string

    ESP_LOGI(TAG, "Message from Pi: %s", data);

    // OPTIONAL: send reply (chat-like)
    echo_send(uart_num, "ESP32 received: ", 16);
    echo_send(uart_num, (char*)data, len);
}

        // 🔹 No "else" → DO NOTHING when idle
        // This is important in RS485 (avoid unnecessary transmission)
    }

    vTaskDelete(NULL);
}