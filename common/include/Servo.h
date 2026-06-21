#ifndef SERVO_H
#define SERVO_H

#include "pico/stdlib.h" // from pico sdk

enum class TransitionMode
{
    NONE,   // Snaps immediately to the target angle
    LINEAR, // Moves at a constant speed over time
    SMOOTH  // Uses S-Curve / Smoothstep to dampen vibrations
};

class Servo
{
public:
    Servo(uint16_t pin, float max_angle = 270.0f, uint16_t min_us = 500, uint16_t max_us = 2500);

    // Updated signature with a default transition mode parameter
    void setAngle(float angle, float duration_sec = 0.0f, TransitionMode mode = TransitionMode::SMOOTH);

    // void update();
    void middle();
    void release();
    float getCurrentAngle() const;
    bool isInitialized() const;

private:
    uint16_t usToLevel(float us);
    void writeHardwarePulse(float pulse_us);
    // void writeHardwareAngle(float angle);

    uint16_t _pin;
    float _max_angle;
    float _current_angle;
    uint16_t _min_us;
    uint16_t _max_us;

    uint16_t _start_pulse;
    uint16_t _target_pulse;

    uint _slice;
    uint _channel;
    bool _initialized;

    float _start_angle;
    float _target_angle;
    float _transition_duration;
    uint32_t _start_time_ms;
    bool _is_moving;

    bool _is_clockwise;
    TransitionMode _current_mode; // Tracks active profiling style

    static constexpr uint16_t PM_WRAP = 20000;
};

#endif
