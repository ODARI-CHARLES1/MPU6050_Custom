#ifndef  MPU605_TYPES_H
#define  MPU605_TYPES_H
    
#include <stdint.h>

typedef struct Vector3{
    float x;
    float y;
    float z;
}Vector3;

struct MPU6050_Data{
    Vector3 acceleration;
    Vector3 angular_velocity;

    float temperature;
};

enum class AccelRange:uint8_t {
    G2=0x00,
    G4=0x08,
    G8=0x10,
    G16=0x18
};

enum class GryoRange:uint8_t
{
    DPS250=0x00,
    DPS500=0x08,
    DPS1000=0x10,
    DPS2000=0x18
};


#endif
