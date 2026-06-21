cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2_w)

# set_source_files_properties(main.cpp PROPERTIES LANGUAGE CXX)

# include(pico_sdk_import.cmake)
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(leg C CXX ASM)

pico_sdk_init()

add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/../../common
                 ${CMAKE_CURRENT_BINARY_DIR}/common)

add_executable(leg
    main.cpp
)

target_link_libraries(leg PRIVATE 
    common
    pico_stdlib
    hardware_pwm
    hardware_i2c
    )

target_include_directories(leg PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/../../hardware
)

pico_add_extra_outputs(leg)