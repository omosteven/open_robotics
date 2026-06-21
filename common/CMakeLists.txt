file(GLOB COMMON_SRC CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_LIST_DIR}/src/*.cpp
)

add_library(common STATIC ${COMMON_SRC})

target_include_directories(common PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(common PUBLIC
    pico_stdlib
    hardware_pwm
    hardware_i2c
    hardware_flash
    hardware_gpio
    hardware_adc
)