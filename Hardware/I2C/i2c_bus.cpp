#include "i2c_bus.hpp"
#include "stm32l4xx_hal_def.h"
#include "stm32l4xx_hal_i2c.h"


I2cBus::I2cBus(I2C_HandleTypeDef* hi2c) : hi2c(hi2c) {}

bool I2cBus::write_register(uint8_t dev_address, uint8_t reg_address, uint8_t data)
{
    uint16_t hal_address = dev_address << 1;

    HAL_StatusTypeDef status = HAL_I2C_Mem_Write(hi2c, hal_address, reg_address, I2C_MEMADD_SIZE_8BIT, &data, 1, 100);

    return status == HAL_OK;
}

bool I2cBus::write_buffer(uint8_t dev_address, uint8_t reg_address, uint8_t* data, uint16_t length)
{
    uint16_t hal_address = dev_address << 1;

    HAL_StatusTypeDef status = HAL_I2C_Mem_Write(hi2c, hal_address, reg_address, I2C_MEMADD_SIZE_8BIT, data, length, 100);

    return status == HAL_OK;
}