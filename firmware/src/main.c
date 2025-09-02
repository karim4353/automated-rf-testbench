#include "config.h"
#include "rf_comm_protocol.h"
#include "measurements.h"
#include <stm32f1xx_hal.h>
#include <stdio.h>
#include <string.h>

SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart1;

void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}

void SPI1_Init(void) {
    hspi1.Instance = SPI1;
    hspi1.Init.Mode = SPI_MODE_MASTER;
    hspi1.Init.Direction = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi1.Init.NSS = SPI_NSS_SOFT;
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
    HAL_SPI_Init(&hspi1);
}

void UART1_Init(void) {
    huart1.Instance = USART1;
    huart1.Init.BaudRate = 115200;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    HAL_UART_Init(&huart1);
}

void process_command(char *cmd) {
    if (strncmp(cmd, "SET_TX_POWER:", 13) == 0) {
        uint8_t power = atoi(cmd + 13);
        printf("Set TX Power: %d dBm\n", power);
    } else if (strncmp(cmd, "SET_FREQ:", 9) == 0) {
        uint32_t freq = atol(cmd + 9);
        printf("Set Frequency: %ld Hz\n", freq);
    } else if (strncmp(cmd, "SET_ATTENUATION:", 16) == 0) {
        uint8_t att = atoi(cmd + 16);
        printf("Set Attenuation: %d dB\n", att);
    } else if (strncmp(cmd, "SET_INTERFERENCE:", 17) == 0) {
        uint8_t level = atoi(cmd + 17);
        printf("Set Interference Level: %d\n", level);
    } else if (strncmp(cmd, "SET_PACKET_COUNT:", 17) == 0) {
        uint32_t count = atol(cmd + 17);
        printf("Set Packet Count: %ld\n", count);
        rf_set_packet_count(count);
    }
}

int main(void) {
    HAL_Init();
    SystemClock_Config();
    SPI1_Init();
    UART1_Init();

    rf_init();
    char rx_buffer[64];
    uint8_t rx_idx = 0;

    while (1) {
        // Check for serial commands
        uint8_t byte;
        if (HAL_UART_Receive(&huart1, &byte, 1, 0) == HAL_OK) {
            if (byte == '\n' && rx_idx > 0) {
                rx_buffer[rx_idx] = '\0';
                process_command(rx_buffer);
                rx_idx = 0;
            } else if (rx_idx < sizeof(rx_buffer) - 1) {
                rx_buffer[rx_idx++] = byte;
            }
        }

        // Send packet and measure
        rf_send_packet("TEST", 4);
        float rssi = measure_rssi();
        float snr = measure_snr();
        uint32_t packets_sent = rf_get_packets_sent();
        uint32_t packets_received = rf_get_packets_received();
        uint32_t bit_errors = rf_get_bit_errors();
        char msg[128];
        snprintf(msg, sizeof(msg), "RSSI: %.2f dBm, SNR: %.2f dB, Sent: %lu, Received: %lu, BitErrors: %lu\n",
                 rssi, snr, packets_sent, packets_received, bit_errors);
        HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), 100);
        HAL_Delay(TX_INTERVAL_MS);
    }
}
// #include "config.h"
// #include "rf_comm_protocol.h"
// #include "measurements.h"
// #include <stm32f1xx_hal.h>
// #include <stdio.h>
// #include <string.h>

// SPI_HandleTypeDef hspi1;
// UART_HandleTypeDef huart1;

// void SystemClock_Config(void) {
//     RCC_OscInitTypeDef RCC_OscInitStruct = {0};
//     RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

//     RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
//     RCC_OscInitStruct.HSEState = RCC_HSE_ON;
//     HAL_RCC_OscConfig(&RCC_OscInitStruct);

//     RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
//                                   RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
//     RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
//     HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
// }

// void SPI1_Init(void) {
//     hspi1.Instance = SPI1;
//     hspi1.Init.Mode = SPI_MODE_MASTER;
//     hspi1.Init.Direction = SPI_DIRECTION_2LINES;
//     hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
//     hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
//     hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
//     hspi1.Init.NSS = SPI_NSS_SOFT;
//     hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
//     hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
//     HAL_SPI_Init(&hspi1);
// }

// void UART1_Init(void) {
//     huart1.Instance = USART1;
//     huart1.Init.BaudRate = 115200;
//     huart1.Init.WordLength = UART_WORDLENGTH_8B;
//     huart1.Init.StopBits = UART_STOPBITS_1;
//     huart1.Init.Parity = UART_PARITY_NONE;
//     huart1.Init.Mode = UART_MODE_TX_RX;
//     HAL_UART_Init(&huart1);
// }

// void process_command(char *cmd) {
//     if (strncmp(cmd, "SET_TX_POWER:", 13) == 0) {
//         uint8_t power = atoi(cmd + 13);
//         // Update TX power (simplified)
//         printf("Set TX Power: %d dBm\n", power);
//     } else if (strncmp(cmd, "SET_FREQ:", 9) == 0) {
//         uint32_t freq = atol(cmd + 9);
//         // Update frequency (simplified)
//         printf("Set Frequency: %ld Hz\n", freq);
//     }
// }

// int main(void) {
//     HAL_Init();
//     SystemClock_Config();
//     SPI1_Init();
//     UART1_Init();

//     rf_init();
//     char rx_buffer[64];
//     uint8_t rx_idx = 0;

//     while (1) {
//         // Check for serial commands
//         uint8_t byte;
//         if (HAL_UART_Receive(&huart1, &byte, 1, 0) == HAL_OK) {
//             if (byte == '\n' && rx_idx > 0) {
//                 rx_buffer[rx_idx] = '\0';
//                 process_command(rx_buffer);
//                 rx_idx = 0;
//             } else if (rx_idx < sizeof(rx_buffer) - 1) {
//                 rx_buffer[rx_idx++] = byte;
//             }
//         }

//         // Send packet and measure
//         rf_send_packet("TEST", 4);
//         float rssi = measure_rssi();
//         float snr = measure_snr();
//         char msg[64];
//         snprintf(msg, sizeof(msg), "RSSI: %.2f dBm, SNR: %.2f dB\n", rssi, snr);
//         HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), 100);
//         HAL_Delay(TX_INTERVAL_MS);
//     }
// }
// #include "config.h"
// #include "rf_comm_protocol.h"
// #include "measurements.h"
// #include <stm32f1xx_hal.h>
// #include <stdio.h>

// SPI_HandleTypeDef hspi1;

// void SystemClock_Config(void) {
//     // Basic STM32 clock setup (assumes 8 MHz HSE)
//     RCC_OscInitTypeDef RCC_OscInitStruct = {0};
//     RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

//     RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
//     RCC_OscInitStruct.HSEState = RCC_HSE_ON;
//     HAL_RCC_OscConfig(&RCC_OscInitStruct);

//     RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
//                                   RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
//     RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
//     HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
// }

// void SPI1_Init(void) {
//     hspi1.Instance = SPI1;
//     hspi1.Init.Mode = SPI_MODE_MASTER;
//     hspi1.Init.Direction = SPI_DIRECTION_2LINES;
//     hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
//     hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
//     hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
//     hspi1.Init.NSS = SPI_NSS_SOFT;
//     hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
//     hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
//     HAL_SPI_Init(&hspi1);
// }

// int main(void) {
//     HAL_Init();
//     SystemClock_Config();
//     SPI1_Init();

//     rf_init(); // Initialize SX1276
//     while (1) {
//         rf_send_packet("TEST", 4); // Send test packet
//         float rssi = measure_rssi();
//         float snr = measure_snr();
//         printf("RSSI: %.2f dBm, SNR: %.2f dB\n", rssi, snr);
//         HAL_Delay(TX_INTERVAL_MS);
//     }
// }