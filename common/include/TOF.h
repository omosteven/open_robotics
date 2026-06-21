// #ifndef TOF_H
// #define TOF_H

// #include "pico/stdio.h"
// #include "hardware/i2c.h"
// // Time Of Flight Distance Sensor Header

// // VL53L0 by STM

// // Registers: System Start, Data Ready  Status, Result Range

// enum class tof_type
// {
//     UNKNOWN,
//     VL53L0X, // 8-bit
//     VL53L1X  // 16-bit
// };

// enum class tof_address
// {
//     ADDR0X00,
//     ADDR0X0000
// };

// enum class i2c_bus
// {
//     BUS0 = 0,
//     BUS1 = 1
// };

// class TOF
// {
// public:
//     TOF(uint16_t sda, uint16_t scl, i2c_bus i2c_bus_id = i2c_bus::BUS0, tof_address address = tof_address::ADDR0X00);
//     bool isReady() const { return _is_initialized; };
//     uint16_t read();

// private:
//     uint16_t _address;
//     i2c_inst_t *_i2c;
//     i2c_bus _i2c_bus_id;
//     uint16_t _scl;
//     uint16_t _sda;

//     tof_type _detected_type;
//     int16_t _readWord(uint8_t reg);

//     bool _is_initialized;
// };