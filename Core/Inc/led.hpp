#pragma once

#include "main.h"



class Led
{
    private:
        GPIO_TypeDef* port;
        uint16_t pin;
    
    public:
        // Constructor
        Led(GPIO_TypeDef* port, uint16_t pin);

        // Behaviors
        void turn_on();
        void turn_off();
        void toggle();

};