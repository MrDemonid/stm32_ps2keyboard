## Указываем, что сборка для микроконтроллера
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

## Путь к ARM GCC
set(TOOLCHAIN_PATH "D:/Program Files (x86)/Arm GNU Toolchain arm-none-eabi/14.2 rel1/bin")

## Компиляторы
set(CMAKE_C_COMPILER   ${TOOLCHAIN_PATH}/arm-none-eabi-gcc.exe)
set(CMAKE_ASM_COMPILER ${TOOLCHAIN_PATH}/arm-none-eabi-gcc.exe)
set(CMAKE_CXX_COMPILER ${TOOLCHAIN_PATH}/arm-none-eabi-g++.exe)

# Утилиты
set(CMAKE_OBJCOPY ${TOOLCHAIN_PATH}/arm-none-eabi-objcopy.exe)
set(CMAKE_OBJDUMP ${TOOLCHAIN_PATH}/arm-none-eabi-objdump.exe)
set(CMAKE_SIZE    ${TOOLCHAIN_PATH}/arm-none-eabi-size.exe)

## Не пытаться компилировать исполняемые файлы на хосте
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
