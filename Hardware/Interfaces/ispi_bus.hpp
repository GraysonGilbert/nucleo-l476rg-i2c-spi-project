#pragma once

#include <cstdint>

class ISpiBus
{
    public:
        virtual ~ISpiBus() = default;

        // virtual bool transmit(uint8_t* data, uint16_t size) = 0;

        // virtual bool receive(uint8_t* data, uint16_t size) = 0;

        virtual bool transmit_receive(uint8_t* tx_data, uint8_t* rx_data, uint16_t size) = 0;
        
};
// ISPI_BUS_HPP