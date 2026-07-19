#pragma once

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_spi.h"
#include <cstdint>

class SpiBus
{
    private:
        SPI_HandleTypeDef* _hspi;

    public:
        SpiBus(SPI_HandleTypeDef* hspi);
        bool transmit_receive(uint8_t* tx_data, uint8_t* rx_data, uint16_t size);

};
// SPI_BUS_HPP