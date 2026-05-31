cmake_minimum_required(VERSION 3.13)

# include(pico_sdk_import.cmake)
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(leg C CXX ASM)

pico_sdk_init()

add_executable(leg
    main.c
)


target_include_directories(leg PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ../../common/include
    ../../hardware/leg
)

target_link_libraries(leg 
    pico_stdlib
    hardware_pwm
    hardware_i2c
    # common
    )

pico_add_extra_outputs(leg)