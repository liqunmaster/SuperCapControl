target_sources(SuperCapControl PRIVATE
        boards.cpp
        stm32g4xx/startup_stm32g474cbtx.s
        stm32g4xx/system_stm32g4xx.c
)

target_include_directories(SuperCapControl PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}/stm32g4xx"
)

set(linker_script "${CMAKE_CURRENT_SOURCE_DIR}/stm32g4xx/stm32g474cb_flash.ld")

target_link_options(SuperCapControl PRIVATE "-T${linker_script}")
set_property(TARGET SuperCapControl APPEND PROPERTY LINK_DEPENDS "${linker_script}")