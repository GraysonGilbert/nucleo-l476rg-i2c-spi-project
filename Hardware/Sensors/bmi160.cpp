#include "bmi160.hpp"
#include "spi_bus.hpp"
#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include <cstdint>
#include <cstdio>

Bmi160::Bmi160(SpiBus& spi_bus, GPIO_TypeDef* cs_port, uint16_t cs_pin) : _spi_bus(spi_bus), _cs_port(cs_port), _cs_pin(cs_pin)
{
    deselect();
}

void Bmi160::select()
{
    HAL_GPIO_WritePin(_cs_port, _cs_pin, GPIO_PIN_RESET);
}

void Bmi160::deselect()
{
    HAL_GPIO_WritePin(_cs_port, _cs_pin, GPIO_PIN_SET);
}

uint8_t Bmi160::read_register(uint8_t reg_adress)
{
    uint8_t tx_data[2];
    uint8_t rx_data[2] = {0, 0};

    tx_data[0] = reg_adress | 0x80;
    tx_data[1] = 0x00;

    select();
    _spi_bus.transmit_receive(tx_data, rx_data, 2);
    deselect();

    return rx_data[1];
}

void Bmi160::write_register(uint8_t reg_address, uint8_t data)
{
    uint8_t tx_data[2];
    uint8_t rx_data[2];

    tx_data[0] = reg_address & 0x7F;
    tx_data[1] = data;

    select();
    _spi_bus.transmit_receive(tx_data, rx_data, 2);
    deselect();
}

bool Bmi160::test_connection()
{
    read_register(0x7F);
    HAL_Delay(1);

    uint8_t chip_id = read_register(0x00);
    printf("BMI160 CHIP_ID: 0x%02X\r\n", chip_id);

    return (chip_id == 0xD1);
}

void Bmi160::init()
{
    write_register(0x7E, 0x11);
    HAL_Delay(50);

    write_register(0x7E, 0x15);
    HAL_Delay(100);
}
    
void Bmi160::read_motion_data(int16_t* accel, int16_t* gyro)
{
    // 1 byte for register + 12 bytes for data
    uint8_t tx_data[13] = {0};
    uint8_t rx_data[13] = {0};

    tx_data[0] = 0x0C | 0x80;

    select();
    _spi_bus.transmit_receive(tx_data, rx_data, 13);
    deselect();

    // Merge two 8 bit values into a 16 bit value
    //gyro data
    gyro[0] = (int16_t)((rx_data[2] << 8) | rx_data[1]);
    gyro[1] = (int16_t)((rx_data[4] << 8) | rx_data[3]);
    gyro[2] = (int16_t)((rx_data[6] << 8) | rx_data[5]);

    // acceleration data
    accel[0] = (int16_t)((rx_data[8] << 8) | rx_data[7]);
    accel[1] = (int16_t)((rx_data[10] << 8) | rx_data[9]);
    accel[2] = (int16_t)((rx_data[12] << 8) | rx_data[11]);
}