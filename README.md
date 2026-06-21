# OPEN ROBOTICS
The name is very subject to future change.

### CD to picosdk folder  and run PWD
<!-- export PICO_SDK_PATH=/Users/StevenOmole/Documents/OpenRobotics/external/pico-sdk -->
# source ~/.zshrc

# Make build script executable
chmod +x tools/build_leg.sh
chmod +x tools/build_all.sh

# To build
./tools/build_leg.sh
./tools/build_all.sh

# RUN CMAKE
cmake .. \
-D CMAKE_C_COMPILER=/usr/local/bin/arm-none-eabi-gcc \
-D CMAKE_CXX_COMPILER=/usr/local/bin/arm-none-eabi-g++

make

# NAME CASE CONVENTION
Class -> Pascal
Methods -> Camel
Private objects -> Begins with "_" eg  _imu
Variable Names, Enums, Others -> Snake Case
Constants,Enum Values -> UPPER CASE

# IMPORTANT LESSONS 
-  Write-Before_Read (I2c Rule): To read data from an i2c register of a sensor, send a write command containing the target register address. This tells the i2c bus controller to shift its pointer to the register. 

- Registers control everything

- Shared Ruse Rule: Hardware PWM channels are bound to physical timing modules (slices, timers, or counters). Pins on same route (same timer/slice/counter and same channel) mirrors same Freq 7 & duty cycle (same PWM signals)

- Frequency is globally locked to the speed of the timer counter resetting (the Wrap value). Duty cycle is handled by independent comparison channels that match the counter value against a target threshold.

- Never Leave Inputs Floating: Use an internal/external pull-up/pull-down resistor to stabilize against EM noise. And connect to the sensor. Input floating means, GPIO set as INPUT but not connected to the input source (sensor)

- Pin Mapping involves an Internal MUX: A pin can be a GPIO, ADC input, PWM output, UART pin, I2C. Only a function (GPIO, ADC, etc) at a time.

- Pull Up I2C after release: Use internal or external pull-up resistors to pull up after release by sensor. Sensor pulls it down (to zero) during communication and this results to the entire I2C communication bus instantly locks up and crashes after release without pull up resistor. This mechanism is done automatically but you must connect external pull-up on the SDA & SCL or turn on internal pull up resistor.

- Volatile Memory Trap: Variables changed inside hardware Interrupt Service Routines (ISRs) must be declared as volatile in code (e.g., in C/C++). This tells the compiler's optimizer never to cache the variable in a CPU register, forcing the software to read the true value directly from RAM every time

- Decoupling/Bypass Capacitors are Mandatory: Digital microchips switch transistors inside them on and off millions of times per second, causing rapid, tiny drops in the power supply line. Placing a small capacitor (typically \(0.1\ \mu\text{F}\)) physically as close as possible to every \(V_{CC}\) / \(V_{DD}\) power pin on a chip acts as a local reservoir to smooth out this high-frequency noise.