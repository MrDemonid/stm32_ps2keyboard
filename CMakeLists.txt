cmake_minimum_required(VERSION 3.20)
project(stm32_ps2keyboard C)
enable_language(ASM)

add_executable(ps2keyboard.elf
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
        src/libs/gpio.h
        src/sys/freq.c
)

target_compile_definitions(ps2keyboard.elf PRIVATE
        STM32F103xB
)

target_sources(ps2keyboard.elf PRIVATE
        cmsis/Device/ST/STM32F1xx/Source/Templates/gcc/startup_stm32f103xb.s
        cmsis/Device/ST/STM32F1xx/Source/Templates/system_stm32f1xx.c
)

target_include_directories(ps2keyboard.elf PRIVATE
        ${CMAKE_SOURCE_DIR}/cmsis/Core/Include
        ${CMAKE_SOURCE_DIR}/cmsis/Device/ST/STM32F1xx/Include
)


target_compile_options(ps2keyboard.elf PRIVATE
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

target_link_options(ps2keyboard.elf PRIVATE
        -mcpu=cortex-m3
        -T${LINKER_SCRIPT}
        -specs=nano.specs
        -specs=nosys.specs
        -Wl,-Map=${CMAKE_BINARY_DIR}/ps2keyboard.map
)

target_link_libraries(ps2keyboard.elf PRIVATE gcc)

set_target_properties(ps2keyboard.elf PROPERTIES
        OUTPUT_NAME "ps2keyboard.elf"
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/out
)

add_custom_command(TARGET ps2keyboard.elf POST_BUILD
        COMMAND arm-none-eabi-objcopy
        -O ihex
        $<TARGET_FILE:ps2keyboard.elf>
        ${CMAKE_BINARY_DIR}/out/ps2keyboard.hex
        COMMAND arm-none-eabi-objcopy
        -O binary
        $<TARGET_FILE:ps2keyboard.elf>
        ${CMAKE_BINARY_DIR}/out/ps2keyboard.bin
        COMMAND arm-none-eabi-size $<TARGET_FILE:ps2keyboard.elf>
)

# Прошивка через ST-Link CLI (elf - для отладки, bin - релиз)
add_custom_command(TARGET ps2keyboard.elf POST_BUILD
        COMMAND "D:/Program Files/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin/STM32_Programmer_CLI" -c port=SWD mode=UR -w ${CMAKE_BINARY_DIR}/out/ps2keyboard.elf 0x8000000 -v -rst
)

