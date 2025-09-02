#include "rf_comm_protocol.h"
#include <stm32f1xx_hal.h>
#include <string.h>

#define REG_OP_MODE 0x01
#define REG_FIFO 0x00
#define REG_PA_CONFIG 0x09

extern SPI_HandleTypeDef hspi1;

static uint32_t packets_sent = 0;
static uint32_t packets_received = 0;
static uint32_t packet_count = 100;
static uint32_t bit_errors = 0;

void rf_init(void) {
    uint8_t data;
    data = 0x80; // LoRa mode, sleep
    HAL_SPI_Transmit(&hspi1, &data, 1, 100);
    data = 0x7F; // PA_BOOST, max power
    HAL_SPI_Transmit(&hspi1, &data, 1, 100);
}

void rf_send_packet(const char *data, uint8_t len) {
    HAL_SPI_Transmit(&hspi1, (uint8_t *)data, len, 100);
    uint8_t mode = 0x83; // LoRa mode, TX
    HAL_SPI_Transmit(&hspi1, &mode, 1, 100);
    packets_sent++;
}

void rf_receive_packet(char *buffer, uint8_t *len) {
    uint8_t mode = 0x81; // LoRa mode, RX
    HAL_SPI_Transmit(&hspi1, &mode, 1, 100);
    HAL_SPI_Receive(&hspi1, (uint8_t *)buffer, *len, 100);
    if (strncmp(buffer, "TEST", 4) == 0 || strncmp(buffer, "OTA:", 4) == 0) {
        packets_received++;
        if (strncmp(buffer, "OTA:", 4) == 0) {
            process_ota_command(buffer + 4);
        }
    } else {
        bit_errors += 4;
    }
}

void process_ota_command(const char *cmd) {
    if (strncmp(cmd, "SET_TX_POWER:", 13) == 0) {
        uint8_t power = atoi(cmd + 13);
        // Update TX power (simplified)
    } else if (strncmp(cmd, "SET_FREQ:", 9) == 0) {
        uint32_t freq = atol(cmd + 9);
        // Update frequency (simplified)
    }
}

void rf_set_packet_count(uint32_t count) {
    packet_count = count;
}

uint32_t rf_get_packets_sent(void) {
    return packets_sent;
}

uint32_t rf_get_packets_received(void) {
    return packets_received;
}

uint32_t rf_get_bit_errors(void) {
    return bit_errors;
}
// #include "rf_comm_protocol.h"
// #include <stm32f1xx_hal.h>
// #include <string.h>

// #define REG_OP_MODE 0x01
// #define REG_FIFO 0x00
// #define REG_PA_CONFIG 0x09

// extern SPI_HandleTypeDef hspi1;

// static uint32_t packets_sent = 0;
// static uint32_t packets_received = 0;
// static uint32_t packet_count = 100;
// static uint32_t bit_errors = 0;

// void rf_init(void) {
//     uint8_t data;
//     data = 0x80; // LoRa mode, sleep
//     HAL_SPI_Transmit(&hspi1, &data, 1, 100);
//     data = 0x7F; // PA_BOOST, max power
//     HAL_SPI_Transmit(&hspi1, &data, 1, 100);
// }

// void rf_send_packet(const char *data, uint8_t len) {
//     HAL_SPI_Transmit(&hspi1, (uint8_t *)data, len, 100);
//     uint8_t mode = 0x83; // LoRa mode, TX
//     HAL_SPI_Transmit(&hspi1, &mode, 1, 100);
//     packets_sent++;
// }

// void rf_receive_packet(char *buffer, uint8_t *len) {
//     uint8_t mode = 0x81; // LoRa mode, RX
//     HAL_SPI_Transmit(&hspi1, &mode, 1, 100);
//     HAL_SPI_Receive(&hspi1, (uint8_t *)buffer, *len, 100);
//     if (strncmp(buffer, "TEST", 4) == 0) {
//         packets_received++;
//     } else {
//         bit_errors += 4; // Simplified: count all bytes as errors if packet incorrect
//     }
// }

// void rf_set_packet_count(uint32_t count) {
//     packet_count = count;
// }

// uint32_t rf_get_packets_sent(void) {
//     return packets_sent;
// }

// uint32_t rf_get_packets_received(void) {
//     return packets_received;
// }

// uint32_t rf_get_bit_errors(void) {
//     return bit_errors;
// }
// #include "rf_comm_protocol.h"
// #include <stm32f1xx_hal.h>
// #include <string.h>

// // SX1276 registers (simplified)
// #define REG_OP_MODE 0x01
// #define REG_FIFO 0x00
// #define REG_PA_CONFIG 0x09

// extern SPI_HandleTypeDef hspi1;

// void rf_init(void) {
//     uint8_t data;
//     // Set LoRa mode
//     data = 0x80; // LoRa mode, sleep
//     HAL_SPI_Transmit(&hspi1, &data, 1, 100);
//     // Configure PA (example: max power)
//     data = 0x7F; // PA_BOOST, max power
//     HAL_SPI_Transmit(&hspi1, &data, 1, 100);
// }

// void rf_send_packet(const char *data, uint8_t len) {
//     // Write to FIFO
//     HAL_SPI_Transmit(&hspi1, (uint8_t *)data, len, 100);
//     // Set TX mode
//     uint8_t mode = 0x83; // LoRa mode, TX
//     HAL_SPI_Transmit(&hspi1, &mode, 1, 100);
// }