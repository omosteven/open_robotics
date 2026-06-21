#ifndef IMU_H
#define IMU_H

#include "pico/stdio.h"   // from pico sdk
#include "hardware/i2c.h" // from pico sdk
#include "hardware/gpio.h"

// Innertial Measurement Unit Sensor
// MPU6050
// MPU9250
// MPU6500

enum class imu_address
{
    ADDR_0X68,
    ADDR_0X69
};

struct unit_format
{
    float x;
    float y;
    float z;
};

struct data_format
{
    unit_format accel{0.0f, 0.0f, 0.0f};
    unit_format gyro{0.0f, 0.0f, 0.0f};
    float temp;
};

enum class i2c_bus
{
    BUS0 = 0,
    BUS1 = 1
};

enum class imu_type
{
    UNKNOWN,
    MPU6050,
    MPU6500,
    MPU9250
};

class IMU
{

public:
    IMU(uint16_t sda, uint16_t scl, i2c_bus i2c_bus_id = i2c_bus::BUS0, imu_address address = imu_address::ADDR_0X68);

    void enableHardwareMotionInterrupt(uint16_t interrupt_gpio, uint16_t threshold_2mg_lsb, uint8_t duration_ms, gpio_irq_callback_t callback);
    void clearInterruptFlag();

    data_format read();
    bool isReady() const { return _is_initialized; };

    imu_type getType() const { return _detected_type; };
    uint16_t getInterruptPin() const { return _int_pin; };

private:
    int16_t _raw_ax;
    int16_t _raw_ay;
    int16_t _raw_az;
    int16_t _raw_temp;
    int16_t _raw_gx;
    int16_t _raw_gy;
    int16_t _raw_gz;

    uint16_t _address;
    i2c_inst_t *_i2c;
    i2c_bus _i2c_bus_id;
    uint16_t _scl;
    uint16_t _sda;
    uint16_t _int_pin;

    imu_type _detected_type;
    int16_t _readWord(uint8_t reg);
    void _write_reg(uint8_t reg, uint8_t value);

    bool _is_initialized;
};

#endif