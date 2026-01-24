cmake_minimum_required(VERSION 3.20)
project(stm32_ps2keyboard C)
enable_language(ASM)

add_executable(${PROJECT_NAME}.elf
        src/main.c
        src/sys/retarget.c
        src/libs/uart.c
        src/libs/ps2.c
        src/libs/isr.c
        src/libs/timebase.c
        src/libs/st7735/text.c
        src/libs/st7735/st7735.c
        src/libs/st7735/fonts.c
        src/libs/st7735/console.c
        src/sys/freq.c
)

target_compile_definitions(${PROJECT_NAME}.elf PRIVATE
        STM32F103xB
)

target_sources(${PROJECT_NAME}.elf PRIVATE
        cmsis/Device/ST/STM32F1xx/Source/Templates/gcc/startup_stm32f103xb.s
        cmsis/Device/ST/STM32F1xx/Source/Templates/system_stm32f1xx.c
)

target_include_directories(${PROJECT_NAME}.elf PRIVATE
        ${CMAKE_SOURCE_DIR}/cmsis/Core/Include
        ${CMAKE_SOURCE_DIR}/cmsis/Device/ST/STM32F1xx/Include
)


target_compile_options(${PROJECT_NAME}.elf PRIVATE
        -mcpu=cortex-m3
        -mthumb
        -O0
        -g
        -ffreestanding
        -fno-builtin
        -ffunction-sections
        -fdata-sections
)

set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/cmsis/Device/ST/STM32F1xx/Source/Templates/gcc/linker/STM32F103XB_FLASH.ld)

target_link_options(${PROJECT_NAME}.elf PRIVATE
        -mcpu=cortex-m3
        -T${LINKER_SCRIPT}
        -specs=nano.specs
        -specs=nosys.specs
        -Wl,-Map=${CMAKE_BINARY_DIR}/${PROJECT_NAME}.map
)

target_link_libraries(${PROJECT_NAME}.elf PRIVATE gcc)

set_target_properties(${PROJECT_NAME}.elf PROPERTIES
        OUTPUT_NAME "${PROJECT_NAME}.elf"
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/out
)

add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
        COMMAND ${CMAKE_OBJCOPY}
        -O ihex
        $<TARGET_FILE:${PROJECT_NAME}.elf>
        ${CMAKE_BINARY_DIR}/out/${PROJECT_NAME}.hex
        COMMAND ${CMAKE_OBJCOPY}
        -O binary
        $<TARGET_FILE:${PROJECT_NAME}.elf>
        ${CMAKE_BINARY_DIR}/out/${PROJECT_NAME}.bin
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}.elf>
)


# Прошивка микроконтроллера.
add_custom_target(Flash
        COMMAND openocd
        -f ${CMAKE_SOURCE_DIR}/openocd/stm32f103_flash.cfg
        -c "program $<TARGET_FILE:${PROJECT_NAME}.elf> verify reset exit"
        DEPENDS ${PROJECT_NAME}.elf
        USES_TERMINAL
)
