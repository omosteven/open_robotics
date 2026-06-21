#include "Servo.h"
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

/* * * Brief Note
 * The pico 2350 has 12 slices, 24 channels
 * Each slice has two channels ( A, B)
 * Each slice splits its PWM into two (A, B)
 * Each slice shares its PWM across all pins on same slice
 * Multiple pin on same slice, same channel have same PWM
 * Multiple pins on same slice, different channel have different PWM signals
 * Each slice is a PWM generator (having its own counter. clock divider and config registers)
 * The system clock runs at 150 MHz
 * The system clock signal feeds into all 12 PWM slices. So each slice gets 150 MHz
 * Each channel gets full freq (150MHz)
 * The counter is 16 bit
 * */
 
Servo::Servo(uint16_t pin, float max_angle, uint16_t min_us, uint16_t max_us)
{
    _pin = pin;
    _max_angle = (max_angle <= 0.0f) ? 270.0f : max_angle;
    _min_us = min_us;
    _max_us = max_us;

    _current_angle = 0.0f;
    _initialized = false;

    _start_pulse = (float)_min_us;
    _target_pulse = (float)_min_us;
    _transition_duration = 0.0f;
    _start_time_ms = 0;
    _is_moving = false;
    _current_mode = TransitionMode::NONE;

    if (_pin >= NUM_BANK0_GPIOS)
        return;

    gpio_set_function(_pin, GPIO_FUNC_PWM);
    _slice = pwm_gpio_to_slice_num(_pin);
    _channel = pwm_gpio_to_channel(_pin);

    _initialized = true;

    // writeHardwarePulse(_start_pulse);
}

void Servo::writeHardwarePulse(float pulse_us)
{
    if (!_initialized)
        return;
    if (pulse_us < (float)_min_us)
        pulse_us = (float)_min_us;
    if (pulse_us > (float)_max_us)
        pulse_us = (float)_max_us;

    // Modifies only the individual channel compare level register safely
    pwm_set_chan_level(_slice, _channel, static_cast<uint16_t>(pulse_us));
    _current_angle = ((pulse_us - _min_us) / (_max_us - _min_us)) * _max_angle;
}

void Servo::setAngle(float angle, float duration_sec, TransitionMode mode)
{
    if (!_initialized)
        return;
    if (_is_moving && _target_angle == angle)
        return;

    float computed_target_pulse = _min_us + ((_max_us - _min_us) * (angle / _max_angle));

    if (duration_sec <= 0.0f || mode == TransitionMode::NONE)
    {
        _is_moving = false;
        writeHardwarePulse(computed_target_pulse);
        _start_pulse = computed_target_pulse;
        return;
    }

    _start_pulse = _min_us + ((_max_us - _min_us) * (_current_angle / _max_angle));
    _target_pulse = computed_target_pulse;
    _transition_duration = duration_sec;
    _current_mode = mode;
    _start_time_ms = to_ms_since_boot(get_absolute_time());
    _is_moving = true;

    uint32_t current_time_ms = to_ms_since_boot(get_absolute_time());
    uint32_t elapsed_time_ms = current_time_ms - _start_time_ms;
    float duration_ms = _transition_duration * 1000.0f;

    while (_is_moving)
    {
        current_time_ms = to_ms_since_boot(get_absolute_time());
        elapsed_time_ms = current_time_ms - _start_time_ms;

        if (elapsed_time_ms >= duration_ms)
        {
            _is_moving = false;
            writeHardwarePulse(_target_pulse);
            break;
        }

        float progress = (float)elapsed_time_ms / duration_ms;
        if (progress > 1.0f)
            progress = 1.0f;
        if (progress < 0.0f)
            progress = 0.0f;

        float mix_factor = progress;
        if (_current_mode == TransitionMode::SMOOTH)
        {
            mix_factor = progress * progress * (3.0f - 2.0f * progress);
        }

        float next_pulse = _start_pulse + (_target_pulse - _start_pulse) * mix_factor;
        writeHardwarePulse(next_pulse);

        sleep_ms(10);
    }
}

void Servo::middle() { setAngle(_max_angle / 2.0f); }
void Servo::release()
{
    if (!_initialized)
        return;
    _is_moving = false;
    pwm_set_chan_level(_slice, _channel, 0);
}
float Servo::getCurrentAngle() const { return _current_angle; }
bool Servo::isInitialized() const { return _initialized; }
