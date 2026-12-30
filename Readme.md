
# Custom MPU6050 C++ Driver Library

A custom, lightweight and reusable C++ driver for the **MPU6050 6-axis motion tracking sensor**, developed from the sensor's register map and I2C communication protocol.

This project aims to provide a deeper understanding of embedded systems programming, hardware abstraction, device drivers, I2C communication and inertial measurement systems without depending on third-party MPU6050 libraries.

## 1. Project Overview

The MPU6050 is an integrated 6-axis motion tracking device combining:

- 3-axis accelerometer.
- 3-axis gyroscope.
- Temperature sensor.
- Digital Motion Processor (DMP).
- I2C communication interface.

This library implements a custom interface for configuring the sensor, accessing its internal registers, acquiring raw measurements and converting them into meaningful engineering units.

### Project Objectives

1. Develop an MPU6050 driver from scratch.
2. Understand register-level sensor communication.
3. Implement I2C read and write operations.
4. Configure accelerometer and gyroscope measurement ranges.
5. Convert raw sensor measurements into engineering units.
6. Implement structured and reusable C++ interfaces.
7. Establish a foundation for advanced inertial measurement and sensor fusion applications.

## 2. Hardware Specifications

| Parameter               | Specification                     |
| ----------------------- | --------------------------------- |
| Sensor                  | MPU6050                           |
| Accelerometer           | 3-axis                            |
| Gyroscope               | 3-axis                            |
| Temperature sensor      | Integrated                        |
| Communication           | I2C                               |
| Default I2C address     | 0x68                              |
| Alternative I2C address | 0x69                              |
| Supply voltage (IC)     | 2.375–3.46 V                     |
| Accelerometer ranges    | ±2g, ±4g, ±8g, ±16g           |
| Gyroscope ranges        | ±250, ±500, ±1000, ±2000 °/s |

**Note:** Breakout-board supply voltage compatibility depends on its onboard regulator and circuitry. Check the specific module before connecting it.

## 3. System Architecture

The library follows a modular architecture that separates register definitions, data structures, hardware communication and application-level functionality.

```text
                 APPLICATION
                      |
                      |
              MPU6050 C++ API
                      |
             -------------------
             |                 |
        Configuration     Data Acquisition
             |                 |
             -------------------
                      |
               I2C Interface
                      |
                MPU6050 Sensor
                      |
             -------------------
             |        |        |
        Accelerometer Gyroscope Temperature
```

## 4. Project Structure

```text
MPU6050_Custom/
│
├── include/
│   ├── MPU6050.h
│   ├── MPU6050_Registers.h
│   └── MPU6050_Types.h
│
├── src/
│   └── MPU6050.cpp
│
├── examples/
│   └── BasicReading/
│       └── main.cpp
│
├── library.properties
│
├── README.md
│
└── LICENSE
```

### File Responsibilities

| File                | Description                             |
| ------------------- | --------------------------------------- |
| MPU6050.h           | Public driver interface                 |
| MPU6050.cpp         | Driver implementation                   |
| MPU6050_Registers.h | MPU6050 register definitions            |
| MPU6050_Types.h     | Sensor data structures and enumerations |
| main.cpp            | Basic sensor reading example            |
| library.properties  | Arduino library metadata                |

## 5. MPU6050 Register Map

The driver interacts directly with the MPU6050 internal registers.

| Register     | Address | Description                 |
| ------------ | ------- | --------------------------- |
| SMPLRT_DIV   | 0x19    | Sample rate divider         |
| CONFIG       | 0x1A    | Digital low-pass filter     |
| GYRO_CONFIG  | 0x1B    | Gyroscope configuration     |
| ACCEL_CONFIG | 0x1C    | Accelerometer configuration |
| ACCEL_XOUT_H | 0x3B    | Accelerometer output        |
| TEMP_OUT_H   | 0x41    | Temperature output          |
| GYRO_XOUT_H  | 0x43    | Gyroscope output            |
| PWR_MGMT_1   | 0x6B    | Power management            |
| WHO_AM_I     | 0x75    | Device identification       |

The sensor provides measurement data as signed 16-bit integers using two's-complement representation.

The driver combines the high and low bytes before converting measurements into engineering units.

## 6. Measurement Configuration

### Accelerometer

| Range | Sensitivity |
| ----- | ----------: |
| ±2g  | 16384 LSB/g |
| ±4g  |  8192 LSB/g |
| ±8g  |  4096 LSB/g |
| ±16g |  2048 LSB/g |

### Gyroscope

| Range       |     Sensitivity |
| ----------- | --------------: |
| ±250 °/s  |  131 LSB/(°/s) |
| ±500 °/s  | 65.5 LSB/(°/s) |
| ±1000 °/s | 32.8 LSB/(°/s) |
| ±2000 °/s | 16.4 LSB/(°/s) |

Conversion:

**Acceleration:**

\[
a=\frac{a_{\text{raw}}}{S_a}
\]

**Angular velocity:**

\[
\omega=\frac{\omega_{\text{raw}}}{S_g}
\]

Where:

- \(S_a\) is accelerometer sensitivity.
- \(S_g\) is gyroscope sensitivity.

Temperature conversion:

\[
T=\frac{\text{TEMP\_OUT}}{340}+36.53
\]

Temperature is expressed in degrees Celsius.

## 7. Hardware Connections

Example connection using an ESP32 development board.

| MPU6050 | ESP32   |
| ------- | ------- |
| VCC     | 3.3V    |
| GND     | GND     |
| SDA     | GPIO 21 |
| SCL     | GPIO 22 |
| AD0     | GND     |

The AD0 pin determines the I2C address:

- AD0 LOW: 0x68
- AD0 HIGH: 0x69

## 8. Installation

### Arduino IDE

1. Clone or download this repository.
2. Copy the project folder into your Arduino libraries directory.
3. Restart Arduino IDE.
4. Include the driver header in your application.

### PlatformIO

Place the library inside the project's `lib` directory:

```text
project/
│
├── lib/
│   └── MPU6050_Custom/
│       ├── include/
│       └── src/
│
├── src/
│   └── main.cpp
│
└── platformio.ini
```

Example `platformio.ini`:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
```

## 9. Basic Usage

The following example demonstrates the intended public API.

```cpp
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

    Serial.println("MPU6050 initialized successfully");
}

void loop()
{
    if (sensor.readSensor(data))
    {
        Serial.print("Acceleration X: ");
        Serial.println(data.acceleration.x);

        Serial.print("Acceleration Y: ");
        Serial.println(data.acceleration.y);

        Serial.print("Acceleration Z: ");
        Serial.println(data.acceleration.z);

        Serial.print("Gyroscope X: ");
        Serial.println(data.angular_velocity.x);

        Serial.print("Gyroscope Y: ");
        Serial.println(data.angular_velocity.y);

        Serial.print("Gyroscope Z: ");
        Serial.println(data.angular_velocity.z);

        Serial.print("Temperature: ");
        Serial.println(data.temperature);
    }

    delay(100);
}
```

*The example represents the intended interface. Ensure all declared driver methods have been implemented before compiling.*

## 10. Implemented Driver Interfaces

| Function           | Purpose                       |
| ------------------ | ----------------------------- |
| begin()            | Initialize the sensor         |
| testConnection()   | Verify device identity        |
| configure()        | Configure measurement ranges  |
| readSensor()       | Read all sensor measurements  |
| readAcceleration() | Read accelerometer data       |
| readGyroscope()    | Read gyroscope data           |
| readTemperature()  | Read temperature              |
| writeRegister()    | Write to an internal register |
| readRegisters()    | Read internal registers       |

## 11. Development Roadmap

The project is intended to evolve beyond basic sensor communication.

- [X] Define sensor register addresses.
- [X] Define sensor data structures.
- [X] Design the C++ driver interface.
- [X] Design I2C register read/write operations.
- [ ] Complete all driver implementations.
- [ ] Implement configurable I2C addresses.
- [ ] Implement sample-rate configuration.
- [ ] Implement digital low-pass filter configuration.
- [ ] Implement robust communication error handling.
- [ ] Implement accelerometer calibration.
- [ ] Implement gyroscope bias calibration.
- [ ] Implement non-blocking measurement acquisition.
- [ ] Implement complementary filtering.
- [ ] Implement orientation estimation.
- [ ] Add unit tests and hardware validation.

## 12. Engineering Concepts

This project explores several important embedded systems concepts:

**Embedded C++**

- Object-oriented programming.
- Encapsulation and abstraction.
- Classes and constructors.
- Structures and enumerations.
- Header and source file separation.

**Digital Communication**

- I2C protocol.
- Register addressing.
- ACK/NACK handling.
- Repeated-start conditions.
- Burst data acquisition.

**Sensor Engineering**

- Sensor configuration.
- Signal acquisition.
- Digital measurement conversion.
- Calibration.
- Noise filtering.

**Software Engineering**

- Modular architecture.
- Reusable drivers.
- API design.
- Error handling.
- Documentation and testing.

## 13. Future Applications

The driver can serve as a foundation for:

- Inertial Measurement Units (IMUs).
- Robotics and motion tracking.
- Drone flight controllers.
- Self-balancing robots.
- Attitude and orientation estimation.
- Sensor fusion systems.
- Embedded navigation systems.

## 14. References

1. [MPU-6000/MPU-6050 Product Specification – TDK InvenSense](https://invensense.tdk.com/wp-content/uploads/2015/02/MPU-6000-Datasheet1.pdf)
2. [MPU-6000/MPU-6050 Register Map](https://invensense.tdk.com/wp-content/uploads/2015/02/MPU-6000-Register-Map1.pdf)
3. [Arduino Wire Library Documentation](https://docs.arduino.cc/language-reference/en/functions/communication/wire/)

## 15. Author

**Odari K. Charles**

Electrical and Electronics Engineering | Embedded Systems | Robotics | IoT

GitHub: [ODARI-CHARLES1](https://github.com/ODARI-CHARLES1)

---

*Developed as an embedded systems engineering exercise to understand sensor interfacing, register-level programming and reusable C++ device driver development.*
