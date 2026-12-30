#include "MPU6050.h"

MPU6050::MPU6050(TworWire &wire){
    _wire=&wire;
    _address=MPU6050_REG::ADDRESS;
    _accelRange=AccelRange::G2;
    _gryoRange=GryoRange::DPS250;
}

bool MPU6050::writeRegister(
    uint8_t reg,
    uint8_t value
)
{
    _wire->beginTransmission(_address);
    _wire->write(reg);
    _wire->write(value);
    return _wire->endTransmission()==0
}

bool MPU6050::readRegisters(
    uint8_t reg,
    uint8_t *buffer,
    uint8_t lenght
)
{
    _wire->beginTransmission(_address);
    _wire->write(reg);

    if(_wire->endTransmission(false)!=0)
        return false;
    
    uint8_t received=
            _wire->requestFrom(_address,true);

    if(received!=lenght)
        return false;
    
    
    for (uint8_t i=0;i<lenght;i++){
        buffer[i]=_wire->read();
    }

    return true
}

bool MPU6050::begin()
{
    _wire->begin();

    delay(100);

    if (!testConnection())
        return false;

    // Wake up the MPU6050.
    if (!writeRegister(
        MPU6050_REG::PWR_MGMT_1,
        0x00
    ))
        return false;

    delay(100);

    return configure(
        AccelRange::G2,
        GyroRange::DPS250
    );
}


int16_t MPU6050::combineBytes(
    uint8_t high,
    uint8_t low
)
{
    return static_cast<int16_t>(
        (static_cast<uint16_t>(high) << 8) | low
    );
}