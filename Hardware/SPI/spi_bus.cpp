#include "spi_bus.hpp"
#include "stm32l4xx_hal_def.h"
#include "stm32l4xx_hal_spi.h"

SpiBus::SpiBus(SPI_HandleTypeDef* hspi) : _hspi(hspi) {}

bool SpiBus::transmit_receive(uint8_t* tx_data, uint8_t* rx_data, uint16_t size)
{
    HAL_StatusTypeDef status = HAL_SPI_TransmitReceive(_hspi, tx_data, rx_data, size, HAL_MAX_DELAY);
    return status == HAL_OK;
}