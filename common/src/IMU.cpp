#include "IMU.h"
#include "pico/stdlib.h"  // from pico sdk
#include "hardware/i2c.h" // from pico sdk
#include "hardware/gpio.h"

IMU::IMU(uint16_t sda, uint16_t scl, i2c_bus i2c_bus_id, imu_address address)
{

    _address = 0x68 ? address == imu_address::ADDR_0X68 : 0x69;
    _sda = sda;
    _scl = scl;
    _is_initialized = false;
    _detected_type = imu_type::UNKNOWN;

    _i2c = (i2c_bus_id == i2c_bus::BUS0) ? i2c0 : i2c1;

    i2c_init(_i2c, 400000);
    gpio_set_function(_sda, GPIO_FUNC_I2C);
    gpio_set_function(_scl, GPIO_FUNC_I2C);
    gpio_pull_up(_sda);
    gpio_pull_up(_scl);

    sleep_ms(10);

    // query who_am_i register(0x75)  to recognize the model variant
    uint8_t who_am_i_reg = 0x75;
    uint8_t chip_id = 0x00;

    int write_rc = i2c_write_blocking(_i2c, _address, &who_am_i_reg, 1, true);

    int read_rc = i2c_read_blocking(_i2c, _address, &chip_id, 1, false);

    if (write_rc < 0 || read_rc < 0)
    {
        return; // breakout if sensor is not connected or responding
    }

    if (chip_id == 0x68)
    {
        _detected_type = imu_type::MPU6050;
    }
    else if (chip_id == 0x70)
    {
        _detected_type = imu_type::MPU6050;
    }
    else if (chip_id == 0x71 || chip_id == 0x73)
    {
        _detected_type = imu_type::MPU9250;
    }
    else
    {
        return; // unrecognized deviceauto
    };

    // send 2bytes to wake up the IMU device by clearing the PWR_MGMT_1 register(0x6B)
    _write_reg(0x6B, 0x00);
    sleep_ms(10);

  
        _is_initialized = true;
    
}

data_format IMU::read()
{
    if (!_is_initialized)
        return data_format{};
    _raw_ax = _readWord(0x3B);
    _raw_ay = _readWord(0x3D);
    _raw_az = _readWord(0x3F);
    _raw_temp = _readWord(0x41);
    _raw_gx = _readWord(0x43);
    _raw_gy = _readWord(0x45);
    _raw_gz = _readWord(0x47);

    data_format data;

    data.accel.x = (float)_raw_ax / 16384.0f;
    data.accel.y = (float)_raw_ay / 16384.0f;
    data.accel.z = (float)_raw_az / 16384.0f;

    data.gyro.x = (float)_raw_gx / 131.0f;
    data.gyro.y = (float)_raw_gy / 131.0f;
    data.gyro.z = (float)_raw_gz / 131.0f;

    // adjust temp based on the device spec formula
    if (_detected_type == imu_type::MPU6050)
    {
        // MPU6050 datasheet specification formula
        data.temp = ((float)_raw_temp / 340.0f) + 36.53f;
    }
    else
    {
        // MPU6500 & MPU9250 datasheet specification formula
        data.temp = ((float)_raw_temp - 21.0f) / 333.87f + 21.0f;
    }

    return data;
};

void IMU::_write_reg(uint8_t reg, uint8_t value)
{
    uint8_t buf[] = {reg, value};
    i2c_write_blocking(_i2c, _address, buf, 2, false);
};

void IMU::enableHardwareMotionInterrupt(uint16_t interrupt_gpio, uint16_t threshold_2mg_lsb, uint8_t duration_ms, gpio_irq_callback_t callback)
{

    if (!_is_initialized)
        return;
    _int_pin = interrupt_gpio;

    // 1. Reset physical paths to clean inner registers
    _write_reg(0x68, 0x07);

    // 2. INT_PIN_CFG (0x37): Set to 0x20 to latch the INT pin HIGH until manually cleared
    _write_reg(0x37, 0x20);

    // 3. ACCEL_CONFIG (0x1C): Enable internal High Pass Filter (set bits 2:0 to 0x01)
    // This allows the hardware to calculate changes relative to gravity
    _write_reg(0x1C, 0x01);

    // 4. Set Threshold (0x1F) and Duration (0x20) limits for the hardware comparator
    _write_reg(0x1F, threshold_2mg_lsb);
    _write_reg(0x20, duration_ms);

    // 5. MOT_DETECT_CTRL (0x69): Configure motion detection decrements
    _write_reg(0x69, 0x15);

    // 6. INT_ENABLE (0x38): Enable bit 6 (0x40) for MOTION DETECTION INTERRUPT ONLY
    _write_reg(0x38, 0x40);

    // Configure the Pico to handle the hardware pin transitions
    gpio_init(_int_pin);
    gpio_set_dir(_int_pin, GPIO_IN);
    gpio_pull_down(_int_pin);
    gpio_set_irq_enabled_with_callback(_int_pin, GPIO_IRQ_EDGE_RISE, true, callback);
}

void IMU::clearInterruptFlag()
{

    if (!_is_initialized)
        return;
    // Reading register 0x3A (INT_STATUS) automatically tells the MPU to pull its INT pin back to LOW
    uint8_t reg = 0x3A;
    uint8_t dummy = 0;
    i2c_write_blocking(_i2c, _address, &reg, 1, true);
    i2c_read_blocking(_i2c, _address, &dummy, 1, false);
};

int16_t IMU::_readWord(uint8_t reg)
{
    if (!_is_initialized)
    {
        return 0;
    }

    // write the register  addrress we will read from (with nostart = true)
    int write_status = i2c_write_blocking(_i2c, _address, &reg, 1, true);
    if (write_status < 0)
        return 0;

    // read two sequential bytes (High then Low)
    uint8_t buffer[2] = {0, 0};
    int read_status = i2c_read_blocking(_i2c, _address, buffer, 2, false);
    if (read_status < 0)
        return 0;

    return (int16_t)((buffer[0] << 8) | buffer[1]);
};