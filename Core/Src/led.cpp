#include "led.hpp"

Led::Led(GPIO_TypeDef* port, uint16_t pin) : port(port), pin(pin) {}

void Led::turn_on()
{
    HAL_GPIO_WritePin(port, pin, GPIO_PIN_SET);
}

void Led::turn_off()
{
    HAL_GPIO_WritePin(port, pin, GPIO_PIN_RESET);
}

void Led::toggle()
{
    HAL_GPIO_TogglePin(port, pin);
}