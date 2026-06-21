// #include "TOF.h"
// #include "pico/stdlib.h"  // from pico sdk
// #include "hardware/i2c.h" 


// TOF::TOF(uint16_t sda, uint16_t scl, i2c_bus i2c_bus_id, tof_address address){
// _address = 0x00 ? address == tof_address::ADDR0X00 : 0x0000;
// _sda = sda;
// _scl = scl;
// _is_initialized = false;
// _detected_type = tof_type::UNKNOWN;

// _i2c = (i2c_bus_id == i2c_bus::BUS0) ? i2c0:i2c1;
// }