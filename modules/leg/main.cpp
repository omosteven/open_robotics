#include "pico/stdlib.h"
#include "leg/pins.h"
#include "Servo.h"
#include "IMU.h"
#include <iostream>
#include "hardware/pwm.h"
#include "hardware/clocks.h"

const float STEP_DURATION_SEC = 0.6f;
const uint32_t STEP_INTERVAL_MS = 500;

#define SERVO_PIN 15
#define SERVO_PIN2 0

struct joint
{
    float centre;
    float max_angle;
    float min_angle;

    bool inverted;
};

enum class LEG_ACTIONS
{
    WEIGHT_SHIFT,
    LEG_LIFT,
    SWING
};

void walk_leg(bool isForward, Servo &kneel, Servo &ankle, Servo &hipPitch, Servo &hipRoll, Servo &test, bool isInvese = false)
{
    const float jointAngleDifferential = 30;

    const float ankle_forward = 180.0f; // max forward FREE counter-clockwise dir
    const float ankle_backward = 0.0f;  // max FREE clockwise dir
    const float anke_centre = 150.0f;   // 90deg vertical

    joint ankle_joint{
        .centre = 150.0f,
        .max_angle = 180.0f,
        .min_angle = 120.0f,
        .inverted = false,
    };

    joint kneel_joint{
        .centre = 155.0f,
        .max_angle = 180.0f,
        .min_angle = 120.0f,
        .inverted = false};

    joint hip_pitch{
        .centre = 28.0f,
        .max_angle = 46.25f,
        .min_angle = -41.5f,
        .inverted = false};

    joint hip_roll{
        .centre = 15.0f,
        .max_angle = 25.0f,
        .min_angle = -10,

        .inverted = false,
    };

    const float kneel_forward = 120.0f;  // max forward FREE counter-clockwise dir
    const float kneel_backward = 180.0f; // max clockwise dir
    const float kneel_centre = 155.0f;

    const float hip_pitch_forward = 74.25f;
    const float hip_pitch_backward = -13.5f;
    const float hip_pitch_centre = 28.0f;

    const float hip_roll_upwards = 25.0f; // max upwards
    const float hip_roll_downwards = -10; // max downwards
    const float hip_roll_centre = 15.0f;

    // ankle.setAngle(!isForward ? ankle_backward : ankle_forward, STEP_DURATION_SEC, TransitionMode::SMOOTH);
    // kneel.setAngle(!isForward ? kneel_forward : kneel_backward, STEP_DURATION_SEC, TransitionMode::SMOOTH);
    // hipPitch.setAngle(isForward ? hip_pitch_forward : hip_pitch_backward, STEP_DURATION_SEC, TransitionMode::SMOOTH);
    // hipRoll.setAngle(25.0f, STEP_DURATION_SEC, TransitionMode::SMOOTH);

    if (isInvese)
    {

        ankle.setAngle(anke_centre, STEP_DURATION_SEC, TransitionMode::SMOOTH);
        kneel.setAngle(kneel_centre, STEP_DURATION_SEC, TransitionMode::SMOOTH);
        hipPitch.setAngle(hip_pitch_centre, STEP_DURATION_SEC, TransitionMode::SMOOTH);
        hipRoll.setAngle(25.0f, STEP_DURATION_SEC, TransitionMode::SMOOTH);
    }
    else
    {
        ankle.setAngle(anke_centre, STEP_DURATION_SEC, TransitionMode::SMOOTH);
        kneel.setAngle(kneel_centre, STEP_DURATION_SEC, TransitionMode::SMOOTH);
        hipPitch.setAngle(hip_pitch_centre, STEP_DURATION_SEC, TransitionMode::SMOOTH);
        hipRoll.setAngle(25.0f, STEP_DURATION_SEC, TransitionMode::SMOOTH);
    }
};

void init_global_pwm_slices(uint no_of_slices = 3)
{
    // Slices 0, 1, 2, and 3 control your entire 8-servo GPIO 0 to 7 array
    uint active_slices[] = {0, 1, 6, 7};
    
    for (uint i = 0; i < 4; i++) {
        uint slice = active_slices[i];
        pwm_config config = pwm_get_default_config();
        float clk_div = (float)clock_get_hz(clk_sys) / 1000000.0f;
        pwm_config_set_clkdiv(&config, clk_div);
        pwm_config_set_wrap(&config, 20000); // Stable, locked 50Hz baseline
        pwm_init(slice, &config, true);       
    }
}

int main()
{
    stdio_init_all();
    sleep_ms(1000);

    init_global_pwm_slices(2);

    const uint LED_PIN = DEVICE_LED_TEST;
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    const uint left_ankle_pin = LEG_LEFT_ANKLE_SERVO;
    const uint left_kneel_pin = LEG_LEFT_KNEEL_SERVO;
    const uint left_hip_roll_pin = LEG_LEFT_HIP_ROLL_SERVO;
    const uint left_hip_pitch_pin = LEG_LEFT_HIP_PITCH_SERVO;

    const uint right_ankle_pin = LEG_RIGHT_ANKLE_SERVO;
    const uint right_kneel_pin = LEG_RIGHT_KNEEL_SERVO;
    const uint right_hip_roll_pin = LEG_RIGHT_HIP_ROLL_SERVO;
    const uint right_hip_pitch_pin = LEG_RIGHT_HIP_PITCH_SERVO;

    bool isForward = true;

    // Servo right_kneel(LEG_RIGHT_KNEEL_SERVO, 180.0f);
    // Servo right_ankle(LEG_RIGHT_ANKLE_SERVO, 180.0f);
    // Servo right_hip_roll(LEG_RIGHT_HIP_ROLL_SERVO, 180.0f);
    // Servo right_hip_pitch(LEG_RIGHT_HIP_PITCH_SERVO, 270.0f);
    // Servo right_test(15, 270.0f);

    // Servo left_kneel(LEG_LEFT_KNEEL_SERVO, 180.0f);
    // Servo left_ankle(LEG_LEFT_ANKLE_SERVO, 180.0f);
    // Servo left_hip_roll(LEG_LEFT_HIP_ROLL_SERVO, 180.0f);
    // Servo left_hip_pitch(LEG_LEFT_HIP_PITCH_SERVO, 270.0f);

    Servo right_kneel(1, 180.0f);
    Servo right_ankle(0, 180.0f);
    Servo right_hip_roll(2, 180.0f);
    Servo right_hip_pitch(3, 270.0f);
    Servo right_test(24, 270.0f);

    Servo left_kneel(5, 180.0f);
    Servo left_ankle(4, 180.0f);
    Servo left_hip_roll(6, 180.0f);
    Servo left_hip_pitch(7, 270.0f);
    Servo left_test(16, 270.0f);
    // Servo left_ankle(12, 180.0f);
    //     Servo left_kneel(13, 180.0f);
    // Servo left_hip_roll(14, 180.0f);
    // Servo left_hip_pitch(15, 270.0f);
    // Servo left_test(23, 270.0f);

    //     Servo left_ankle(16, 180.0f);
    //     Servo left_kneel(17, 180.0f);
    // Servo left_hip_roll(18, 180.0f);
    // Servo left_hip_pitch(19, 270.0f);
    // Servo left_test(23, 270.0f);

    IMU mpu(4, 5, i2c_bus::BUS0);

    if (!mpu.isReady())
    {
        std::cout << "Failed to connect or wake up MPU6050 sensor module";
    }

    uint32_t last_step_time = to_ms_since_boot(get_absolute_time());
    bool led_state = true;

    gpio_put(LED_PIN, led_state);

    while (true)
    {

        if (mpu.isReady())
        {
            data_format sensor = mpu.read();
        }

        uint32_t current_time = to_ms_since_boot(get_absolute_time());
        if (current_time - last_step_time >= STEP_INTERVAL_MS)
        {
            last_step_time = current_time;
            isForward = !isForward;

            led_state = !led_state;

            gpio_put(LED_PIN, led_state);

            // walk_right_leg(isForward, left_kneel, left_ankle, left_hip_pitch, left_hip_roll, left_test, false);

            walk_leg(isForward, right_kneel, right_ankle, right_hip_pitch, right_hip_roll, right_test, true);
        }

        sleep_us(500);
    }
}
