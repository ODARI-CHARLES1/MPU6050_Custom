#ifndef MPU6050_H
#define  MPU6050_H
    
#include<Arduino.h>
#include <Wire.h>
#include <cstdint>

#include "MPU6050_Registers.h"
#include "MPU6050_Types.h"

class MPU6050{

    public:
        explicit MPU6050(TwoWire &wire =Wire);
        bool begin();
        bool testConnection();
        bool configure(
                AccelRange accel,
                GryoRange gryo 
                );

        bool readSensor(MPU6050_Data &data);
        bool readAcceleration(Vector3 &accel);
        bool readGryscope(Vector3 &gryo);
        bool readTemperature(float &temperature);

    private:
        TwoWire *_wire;
        uint8_t _address;
        AccelRange _accelRange;
        GryoRange _gryoRange;

        bool writeRegister(
                uint8_t reg,
                uint8_t value
                );

        bool readRegisters(
                uint8_t reg,
                uint8_t *buffer,
                uint8_t length
                );

        uint16_t combineBytes(
                uint8_t high,
                uint8_t low
                );
        float accelSensitivity();
        float gryoSensitivity();
};
