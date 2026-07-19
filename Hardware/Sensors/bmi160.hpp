#pragma once

#include "spi_bus.hpp"
#include "stm32l476xx.h"
#include "stm32l4xx_hal.h"
#include <cstdint>

class Bmi160
{
    private:
        SpiBus& _spi_bus;
        GPIO_TypeDef* _cs_port;
        uint16_t _cs_pin;

        void select();
        void deselect();

        void write_register(uint8_t reg_address, uint8_t data);

    public:

    Bmi160(SpiBus& spi_bus, GPIO_TypeDef* cs_port, uint16_t cs_pin);

    bool test_connection();

    void init();
    void read_motion_data(int16_t* accel, int16_t* gyro);

    uint8_t read_register(uint8_t reg_address);
};

// BMI160_HPP