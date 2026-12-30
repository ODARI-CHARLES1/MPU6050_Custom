#ifndef MPU6050_REGISTERS_H
#define MPU6050_REGISTERS_H

#include <stdint.h>

namespace MPU6050_REG{
    constexpr uint8_t ADDRESS=0x68;

    constexpr uint8_t SMPLRT_DIV=0x19;
    constexpr uint8_t CONFIG =0x1A;
    constexpr uint8_t GRYO_CONFIG=0x1B;
    constexpr uint8_t ACCEL_CONFIG=0x1C;

    constexpr uint8_t ACCEL_XOUT_H=0x3B;
    constexpr uint8_t TEMP_OUT_H=0x41;
    constexpr uint8_t GRYO_XOUT_H=0x43;

    constexpr uint8_t PWR_MGMT_1=0x6B;
    constexpr uint8_t WHO_AM_I=0x75;


}



#endif
