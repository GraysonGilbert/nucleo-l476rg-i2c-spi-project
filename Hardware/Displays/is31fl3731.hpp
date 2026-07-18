#pragma once

#include "i2c_bus.hpp"
#include <cstdint>

class Is31fl3731
{
    private:
        I2cBus& i2c;
        uint8_t address;

        /**
         * @brief Helper to switch memory pages on the chip
         * 
         * @param page 
         */
        void select_page(uint8_t page);

    public:

        Is31fl3731(I2cBus& i2c_bus, uint8_t i2c_address = 0x74);

        /**
         * @brief Wake up chip and configure it
         * 
         * @return true 
         * @return false 
         */
        bool init();

        /**
         * @brief Set led brightness (0-255) for a specific led_index
         * 
         * @param frame 
         * @param led_index 
         * @param pwm 
         */
        void set_led_pwn(uint8_t frame, uint8_t led_index, uint8_t pwm);

        /**
         * @brief Display active frame
         * 
         * @param frame 
         */
        void display_frame(uint8_t frame);
};
// IS31FL3731_HPP