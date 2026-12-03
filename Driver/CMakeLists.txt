target_sources(SuperCapControl PRIVATE
        dvc_adc.cpp
        dvc_can.cpp
        dvc_gpio.cpp
        dvc_pwm.cpp
        dvc_uart.cpp
)

target_include_directories(SuperCapControl PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
