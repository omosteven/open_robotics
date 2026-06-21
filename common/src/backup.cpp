




// #include "Servo.h"
// #include "pico/stdlib.h"
// #include "hardware/pwm.h"
// #include "hardware/clocks.h"

// Servo::Servo(uint16_t pin, float max_angle, uint16_t min_us, uint16_t max_us)
// {
//     _pin = pin;
//     _max_angle = (max_angle <= 0.0f) ? 180.0f : max_angle;
//     _min_us = min_us;
//     _max_us = max_us;

//     _current_angle = 0.0f;
//     _initialized = false;

//     _start_angle = _current_angle;
//     _target_angle = _current_angle;
//     _transition_duration = 0.0f;
//     _start_time_ms = 0;
//     _is_moving = false;
//     _current_mode = TransitionMode::NONE;

//     if (_pin >= NUM_BANK0_GPIOS)
//         return;

//     gpio_set_function(_pin, GPIO_FUNC_PWM);
//     _slice = pwm_gpio_to_slice_num(_pin);
//     _channel = pwm_gpio_to_channel(_pin);

//     pwm_config config = pwm_get_default_config();
//     float clk_div = (float)clock_get_hz(clk_sys) / 1000000.0f;
//     pwm_config_set_clkdiv(&config, clk_div);
//     pwm_config_set_wrap(&config, PM_WRAP);
//     pwm_init(_slice, &config, true);

//     _initialized = true;
//     writeHardwareAngle(_current_angle);
// }

// uint16_t Servo::usToLevel(float us)
// {
//     return static_cast<uint16_t>(us);
// }

// void Servo::writeHardwareAngle(float angle)
// {
//     if (!_initialized)
//         return;

//     if (angle < -_max_angle)
//         angle = -_max_angle;
//     if (angle > _max_angle)
//         angle = _max_angle;

//     float mid_us = _min_us + ((_max_us - _min_us) / 2.0f);

//     // 2. Map the positive/negative angle parameter cleanly away from the center point
//     float pulse_width_us = mid_us;
//     if (angle >= 0.0f)
//     {
//         // Positive values scale toward max_us (Clockwise)
//         pulse_width_us = mid_us + ((_max_us - mid_us) * (angle / _max_angle));
//     }
//     else
//     {
//         // Negative values scale down toward min_us (Counter-Clockwise)
//         pulse_width_us = mid_us - ((mid_us - _min_us) * (-angle / _max_angle));
//     }

//     pwm_set_chan_level(_slice, _channel, usToLevel(pulse_width_us));
//     _current_angle = angle;
// }

// void Servo::setAngle(float angle, float duration_sec, TransitionMode mode)
// {
//     if (!_initialized)
//         return;

//     if (angle < 0.0f)
//         angle = 0.0f;
//     if (angle > _max_angle)
//         angle = _max_angle;

//     if (_is_moving && _target_angle == angle)
//     {
//         return;
//     }

//     // Force snap action if time is 0 or user chose TransitionMode::NONE
//     if (duration_sec <= 0.0f || mode == TransitionMode::NONE)
//     {
//         _is_moving = false;
//         writeHardwareAngle(angle);
//         return;
//     }

//     _start_angle = _current_angle;
//     _target_angle = angle;
//     _transition_duration = duration_sec;
//     _current_mode = mode; // Save option selection locally
//     _start_time_ms = to_ms_since_boot(get_absolute_time());
//     _is_moving = true;
// }

// void Servo::update()
// {
//     if (!_initialized || !_is_moving)
//         return;

//     uint32_t current_time_ms = to_ms_since_boot(get_absolute_time());
//     uint32_t elapsed_time_ms = current_time_ms - _start_time_ms;
//     float duration_ms = _transition_duration * 1000.0f;

//     if (elapsed_time_ms >= duration_ms)
//     {
//         _is_moving = false;
//         writeHardwareAngle(_target_angle);
//         return;
//     }

//     float progress = (float)elapsed_time_ms / duration_ms;
//     if (progress > 1.0f)
//         progress = 1.0f;
//     if (progress < 0.0f)
//         progress = 0.0f;

//     // Determine curve factor to multiply step tracking increments
//     float mix_factor = progress;
//     if (_current_mode == TransitionMode::SMOOTH)
//     {
//         // Evaluate S-Curve profile math equation
//         mix_factor = progress * progress * (3.0f - 2.0f * progress);
//     }

//     float next_angle = _start_angle + (_target_angle - _start_angle) * mix_factor;
//     writeHardwareAngle(next_angle);
// }

// void Servo::middle()
// {
//     setAngle(0.0f);
// }

// void Servo::release()
// {
//     if (!_initialized)
//         return;
//     _is_moving = false;
//     pwm_set_chan_level(_slice, _channel, 0);
// }

// float Servo::getCurrentAngle() const { return _current_angle; }
// bool Servo::isInitialized() const { return _initialized; }
