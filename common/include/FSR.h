#ifndef FSR_H
#define FSR_H

#include "pico/stdio.h"
#include "hardware/adc.h"

struct force_format
{
    float grams;
    float newtons;
};

enum class fsr_type
{
    FSR400,
    FSR402,
    FSR406
};

class FSR
{
public:
    FSR(uint16_t gpio_pin, float fixed_resistor_ohm = 10000.0f, fsr_type fsr_type = fsr_type::FSR402);
    uint16_t readRawDigital();

    float readVoltage();

    float getFSRResistance();

    force_format readForce();

    bool isReady() const { return _is_initialized; };

private:
    uint16_t _pin;
    uint16_t _adc_channel;
    fsr_type _fsr_type;

    float _resistance_fixed;
    bool _is_initialized;

    static constexpr float V_REF = 3.3f;      // adc ref voltage for pico
    static constexpr uint16_t ADC_MAX = 4095; // 12-bit ADC max digital value: 2^12
    static constexpr float GRAMS_TO_NEWTONS = 0.00980665f;
};

#endif