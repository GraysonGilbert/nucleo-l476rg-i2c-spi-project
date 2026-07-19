#pragma once

#include "ii2c_bus.hpp"
#include "main.h"
#include "stm32l4xx_hal_i2c.h"
#include "ii2c_bus.hpp"

class I2cBus : public II2cBus
{
    private:
        I2C_HandleTypeDef* hi2c;

    public:
        I2cBus(I2C_HandleTypeDef* hi2c);

        /**
         * @brief Write a single byte to a specific register on the device
         * 
         * @param dev_address 
         * @param reg_address 
         * @param data 
         * @return true 
         * @return false 
         */
        bool write_register(uint8_t dev_address, uint8_t reg_address, uint8_t data) override;

        /**
         * @brief Write an array of bytes starting at a specific register
         * 
         * @param dev_address 
         * @param reg_address 
         * @param data 
         * @param length 
         * @return true 
         * @return false 
         */
        bool write_buffer(uint8_t dev_address, uint8_t reg_address, uint8_t* data, uint16_t length) override; 
};

// I2C_BUS_HPP