#include "FSR.h"
#include "pico/stdio.h"
#include "hardware/adc.h"

FSR::FSR(uint16_t gpio_pin, float fixed_resistor_ohm, fsr_type fsr_type)
{
    _pin = gpio_pin;
    _fsr_type = fsr_type;
    // pull down external resistor connected in a Voltage divider way
    _resistance_fixed = fixed_resistor_ohm;
    _is_initialized = false;

    // check and validate the chosen pin is valid ADC hardware input
    if (_pin < 26 || _pin > 28)
    {
        return;
    }

    _adc_channel = _pin - 26; // pin 26 is channel 0, 27, 28-> 1, 2

    adc_init();
    adc_gpio_init(_pin);
    _is_initialized = true;
}

uint16_t FSR::readRawDigital()
{
    if (_is_initialized)
        return 0;

    // let ADC internal multiplexer listen to this channel
    adc_select_input(_adc_channel);

    // digital value = (input voltage / reference voltage) * 4095
    return adc_read();
}

float FSR::readVoltage()
{
    // more force on the  sensor, more voltage
    uint16_t raw_digital = readRawDigital();
    return ((float)raw_digital * V_REF) / (float)ADC_MAX;
}

float FSR::getFSRResistance()
{
    // more force on the sensor, less resistance
    float v_out = readVoltage();

    // if output is near zero, sensor is completely unpressed
    if (v_out < 0.05f)
    {
        return -1.0f; // open circuit/infinite resistance state
    };

    float r_fsr = _resistance_fixed * ((V_REF / v_out) - 1.0f);
    return r_fsr;
}

force_format FSR::readForce()
{
    force_format output{0.0f, 0.0f};

    float fsr_resistance = getFSRResistance();

    // if resistance is negative (open circuit) or very high(no weight applied)
    if (fsr_resistance <= 0.0f || fsr_resistance > 600000.0f)
    {
        return output;
    }

    float fsr_conductance = 1.0f / fsr_resistance; // returns in Siemens (S)

    // low range (<= 1000g): Force(g) = Conductance(S)  * 14,000,000    Conductance is in siements(S)
    // high range (> 1000g): Force(g) = Conductance(S) * 43,000,000 + 400

    float force_g = 0.0f;
    // 1000/14,000,000
    if (fsr_conductance <= 0.0000714f)
    { // light pressure
        force_g = fsr_conductance * 14000000.0f;
    }
    else
    {
        force_g = (fsr_conductance * 43000000.0f) + 400.0f;
    }

    // the fsr is only active sensing optimally for 200g to 2000g
    if (force_g < 20.0f)
        force_g = 0.0f;
    if (force_g > 2500.0f)
        force_g = 2500.0f;

    output.grams = force_g;
    output.newtons = force_g * GRAMS_TO_NEWTONS;

    if (_fsr_type == fsr_type::FSR400)
    {
        // scaledown
        output.grams = force_g * 0.45f;
    }
    else if (_fsr_type == fsr_type::FSR402)
    {
        // default
        output.grams = force_g;
    }
    else if (_fsr_type == fsr_type::FSR406)
    {
        output.grams = force_g * 2.1f;
    }

    output.newtons = force_g * GRAMS_TO_NEWTONS;

    return output;
}