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

set(OPENOCD_EXE "D:/MCU/flash/OpenOCD/bin/openocd.exe" CACHE FILEPATH "OpenOCD executable")
set(OPENOCD_SCRIPTS "D:/MCU/flash/OpenOCD/openocd/scripts" CACHE PATH "OpenOCD scripts")

add_custom_target(flash
        COMMAND "${OPENOCD_EXE}"
                -s "${OPENOCD_SCRIPTS}"
                -f interface/cmsis-dap.cfg
                -f target/stm32g4x.cfg
                -c "cmsis-dap backend usb_bulk"
                -c "cmsis-dap vid_pid 0xfaed 0x4870"
                -c "adapter speed 1000"
                -c "program \"$<TARGET_FILE:SuperCapControl>\" verify reset exit"
        DEPENDS SuperCapControl
        USES_TERMINAL
        VERBATIM
)
