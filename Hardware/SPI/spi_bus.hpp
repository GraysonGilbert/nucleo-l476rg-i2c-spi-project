#pragma once

#include "ispi_bus.hpp"
#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_spi.h"
#include "ispi_bus.hpp"
#include <cstdint>

class SpiBus : public ISpiBus
{
    private:
        SPI_HandleTypeDef* _hspi;

    public:
        SpiBus(SPI_HandleTypeDef* hspi);
        bool transmit_receive(uint8_t* tx_data, uint8_t* rx_data, uint16_t size) override;

};
// SPI_BUS_HPP