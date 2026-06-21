

//  sleep_ms(2000);

//     // 1. Initialize strictly with the factory physical range of the DS3225
//     // Pin 15, Max Angle 270°, Min 500us, Max 2500us
//     Servo test(15, 270.0f, 500, 2500);

//     bool isForward = false;
//     float STEP_DURATION_SEC = 0.65f; // Matches your fine-tuned test speed

//     while (true) {
//         // Toggle direction
//         isForward = !isForward;

//         // 2. Pass the exact calculated absolute angles.
//         // -13.5f generates EXACTLY 400us (Back lock)
//         // 74.25f generates EXACTLY 1050us (Front lock)
//         float target_angle = !isForward ? -13.50f : 70.0f;
        
//         test.setAngle(target_angle, STEP_DURATION_SEC, TransitionMode::SMOOTH);
//         // sleep_ms(500);
//         // test.setAngle(60.0f, STEP_DURATION_SEC, TransitionMode::SMOOTH);

//         sleep_ms(500);
//     }

// sleep_ms(2000);

//     gpio_set_function(SERVO_PIN, GPIO_FUNC_PWM);
//     uint slice_num = pwm_gpio_to_slice_num(SERVO_PIN);
//     uint channel = pwm_gpio_to_channel(SERVO_PIN);

//     pwm_config config = pwm_get_default_config();
//     float clk_div = (float)clock_get_hz(clk_sys) / 1000000.0f;
//     pwm_config_set_clkdiv(&config, clk_div);
//     pwm_config_set_wrap(&config, 20000); // Standard 50Hz Period Frame (20,000 us)
//     pwm_init(slice_num, &config, true);

//     while (true) {
//         // --- STEP 1: SWEEP FROM 0 TO 270 DEGREES --- 400 us t0 1050us
//         // Incrementally increases the pulse width from 500us to 2500us
//         for (uint16_t pulse = 500; pulse <= 1000; pulse += 10) {
//             pwm_set_chan_level(slice_num, channel, pulse);
//             sleep_ms(10); // Adjust this delay to make the overall sweep faster or slower
//         }

        
//         sleep_ms(500); // Rest at the 270-degree position for half a second

//         // --- STEP 2: SWEEP BACK FROM 270 TO 0 DEGREES ---
//         // Decrementally decreases the pulse width from 2500us back down to 500us
//         for (uint16_t pulse = 1000; pulse >= 500; pulse -= 10) {
//             pwm_set_chan_level(slice_num, channel, pulse);
//             sleep_ms(10);
//         }

//         sleep_ms(500); // Rest at the 0-degree position for half a second
//     }
// }


// there are kings there are kingdoms.