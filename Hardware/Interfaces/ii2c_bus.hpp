#pragma once

#include <cstdint>

class II2cBus
{
    public:
        virtual ~II2cBus() = default;

        // virtual bool write(uint16_t dev_address, uint8_t* data, uint16_t size) = 0;

        // virtual bool read(uint16_t dev_address, uint8_t* data, uint16_t size) = 0;

        virtual bool write_register(uint8_t dev_address, uint8_t reg_address, uint8_t data) = 0;
        virtual bool write_buffer(uint8_t dev_address, uint8_t reg_address, uint8_t* data, uint16_t length) = 0;
};
// II2C_BUS_HPP