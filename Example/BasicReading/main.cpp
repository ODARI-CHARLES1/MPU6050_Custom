#include <Arduino.h>
#include "MPU6050.h"

MPU6050 sensor;

MPU6050_Data data;

void setup()
{
    Serial.begin(115200);

    if (!sensor.begin())
    {
        Serial.println("MPU6050 initialization failed");

        while (1);
    }

    Serial.println("MPU6050 initialized");
}

void loop()
{
    if (sensor.readSensor(data))
    {
        Serial.print("Acceleration X: ");
        Serial.println(data.acceleration.x);

        Serial.print("Gyroscope X: ");
        Serial.println(data.angular_velocity.x);

        Serial.print("Temperature: ");
        Serial.println(data.temperature);
    }

    delay(100);
}