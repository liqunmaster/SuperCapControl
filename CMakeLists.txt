cmake_minimum_required(VERSION 3.21)
project(SuperCapControl LANGUAGES C CXX ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(cpu_options -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)

add_executable(SuperCapControl)

set_target_properties(SuperCapControl PROPERTIES
        SUFFIX ".elf"
        CXX_STANDARD 14
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
)

target_compile_definitions(SuperCapControl PRIVATE STM32G474xx)
target_compile_options(SuperCapControl PRIVATE
        ${cpu_options}
        -ffunction-sections
        -fdata-sections
)
target_link_options(SuperCapControl PRIVATE
        ${cpu_options}
        -nostartfiles
        --specs=nosys.specs
        -Wl,--gc-sections
        "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/SuperCapControl.map"
)

add_subdirectory(boards)
add_subdirectory(Driver)
add_subdirectory(Math)
add_subdirectory(Application)