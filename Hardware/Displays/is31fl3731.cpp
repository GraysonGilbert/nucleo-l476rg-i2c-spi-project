#include "is31fl3731.hpp"
#include "i2c_bus.hpp"
#include <cstdint>
#include <system_error>
#include <type_traits>


// Register definitions
constexpr uint8_t COMMAND_REG = 0xFD; // COMMAND_REGISTER
constexpr uint8_t PAGE_FUNCTION = 0x0B; // FUNCTION_REGISTER
constexpr uint8_t REG_CONFIG = 0x00;
constexpr uint8_t REG_PICTURE_FRAME = 0x01; // FRAME_ONE
constexpr uint8_t REG_SHUTDOWN = 0x0A;

Is31fl3731::Is31fl3731(I2cBus& i2c_bus, uint8_t i2c_address) : i2c(i2c_bus), address(i2c_address) {}

void Is31fl3731::select_page(uint8_t page)
{
    // Now the chip will accept the page change
    i2c.write_register(address, COMMAND_REG, page);
}

bool Is31fl3731::init()
{
    // Switch to the function registers page
    select_page(PAGE_FUNCTION);

    // Bring the chip out of shutdown mode (0x01 = normal operation)
    i2c.write_register(address, REG_SHUTDOWN, 0x01);

    // Set to "Picture Mode" (0x00) instead of Auto-Play mode
    i2c.write_register(address, REG_CONFIG, 0x00);

    for (uint8_t frame = 0; frame < 8; frame++)
    {
        select_page(frame);
        for (uint8_t i = 0; i < 18; i++)
        {
            i2c.write_register(address, i, 0xFF); // Enable all LEDs
        }
        // Clear out the PWM registers so the LEDs start blank
        for (uint8_t i = 0x24; i <= 0xB3; i++)
        {
            i2c.write_register(address, i, 0x00);
        }
    }
    return true;
}

void Is31fl3731::set_led_pwn(uint8_t frame, uint8_t led_index, uint8_t pwm)
{
    if (led_index > 143 || frame > 7)
    {
        return;
    }

    select_page(frame);
    i2c.write_register(address, 0x24 + led_index, pwm);
}

void Is31fl3731::display_frame(uint8_t frame)
{
    if (frame > 7)
    {
        return;
    }
    select_page(PAGE_FUNCTION);
    i2c.write_register(address, REG_PICTURE_FRAME, frame);
}