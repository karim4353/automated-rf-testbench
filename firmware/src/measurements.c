#include "measurements.h"
#include <stm32f1xx_hal.h>

#define REG_RSSI_VALUE 0x1A
#define REG_SNR_VALUE 0x19

extern SPI_HandleTypeDef hspi1;

float measure_rssi(void) {
    uint8_t rssi_reg;
    HAL_SPI_Receive(&hspi1, &rssi_reg, 1, 100);
    return -rssi_reg / 2.0;
}

float measure_snr(void) {
    uint8_t snr_reg;
    HAL_SPI_Receive(&hspi1, &snr_reg, 1, 100);
    return snr_reg / 4.0;
}

float measure_frequency_drift(void) {
    // Placeholder: Read frequency offset register (not implemented)
    return 0.0;
}
// #include "measurements.h"
// #include <stm32f1xx_hal.h>

// // SX1276 registers (simplified)
// #define REG_RSSI_VALUE 0x1A
// #define REG_SNR_VALUE 0x19

// extern SPI_HandleTypeDef hspi1;

// float measure_rssi(void) {
//     uint8_t rssi_reg;
//     HAL_SPI_Receive(&hspi1, &rssi_reg, 1, 100);
//     return -rssi_reg / 2.0; // Simplified conversion
// }

// float measure_snr(void) {
//     uint8_t snr_reg;
//     HAL_SPI_Receive(&hspi1, &snr_reg, 1, 100);
//     return snr_reg / 4.0; // Simplified conversion
// }