/* Core/Src/app_main.cpp */
#include "app_main.hpp"
#include "main.h" // Gives you access to the STM32 HAL
#include "led.hpp"
#include "i2c_bus.hpp"
#include "is31fl3731.hpp"
#include "stm32l4xx_hal_i2c.h"

extern I2C_HandleTypeDef hi2c1;


void app_main(void) {
    // Put any one-time C++ setup code here (e.g., instantiating classes)
    HAL_Delay(50);
    
    Led statusLed(GPIOA, GPIO_PIN_8);

    // uint16_t halAddress = 0x74 << 1;
    uint16_t halAddress = 0x77 << 1;

    // Ping the I2C bus up to 3 times, with a 100ms timeout
    HAL_StatusTypeDef result = HAL_I2C_IsDeviceReady(&hi2c1, halAddress, 3, 100);

    if (result == HAL_OK) {
    //     // SUCCESS: The matrix is wired correctly and responding.
    //     // Turn the onboard LED ON solid.
        statusLed.turn_on();

    I2cBus bus(&hi2c1);

    Is31fl3731 matrix(bus, 0x77);
    matrix.init();

    // Turn on every possible LED the chip can address
    for (uint8_t i = 0; i < 144; i++) {
        matrix.set_led_pwn(0, i, 20);
    }

    // Explicitly command the chip to display the frame
    // matrix.display_frame(0);
    matrix.display_frame(0); // <--- Add this to explicitly push the frame to the LEDs

    // Take over the infinite loop
    while (1) {
        statusLed.toggle();
        HAL_Delay(1000);
    }
    }
    else {
        // ERROR: The STM32 cannot find the matrix on the I2C bus!
        // Blink the onboard LED rapidly in an infinite loop to warn us.
        while (1) {
            statusLed.toggle();
            HAL_Delay(100); 
        }
    }
}
