
### CD to picosdk folder  and run PWD
export PICO_SDK_PATH=/Users/StevenOmole/Documents/OpenRobotics/external/pico-sdk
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