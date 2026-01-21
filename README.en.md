# PS/2 Keyboard Example for STM32F103

📕 [Русская версия](README.md)


## Goal

Working with a PS/2 keyboard via interrupts.

---


## Schematic

[Schematic](Scheme.pdf)

---


## Hardware Platform

- **MCU:** STM32F103C8T6 (ARM Cortex-M3)
- **Clock frequency:** 72 MHz
- **Keyboard:** standard PS/2
- **Display:** ST7735 or similar (SPI interface)
- **Debug interface:** UART (RS-232 / USB<->UART)

---


## Description

The **CLOCK** line of the keyboard is connected to an input with **EXTI** support.  
Data is read (or sent) via the **DATA** line, bit by bit, in the interrupt handler.  
When a packet is fully received, a decoding procedure is triggered, and the result  
(scan code + key symbol, if available) is placed in a ring buffer.  
The program can check the buffer at any time to read data from the keyboard.  
This avoids blocking the main program, making keyboard handling transparent.

For debugging, two interfaces can be used (excluding JTAG):
- UART
- ST7735 display

Both can be used to redirect standard input/output (printf, scanf, etc.)  
through the `RETARGET.C` module. In this setup, input comes via UART,  
and output is displayed on the screen.

---


## Setup

The code is written using **CMSIS** without third-party libraries, so it can be used with any **IDE**.

### Project setup:
- Install the `arm-gnu-toolchain` (I used version 14.2)
- Set the toolchain path in `cmake/arm-toolchain.cmake` using the **TOOLCHAIN_PATH** variable
- The `cmsis/` folder contains all required **CMSIS** files from the `cmsis-device-f1` and `CMSIS_5-develop` packages

### IDE setup (my case: **CLion**):  
In `Settings -> Build, Execution, Deployment -> CMake`:
- Select **MinGW** (or **gcc** on Linux)
- Set the CMake toolchain: `-DCMAKE_TOOLCHAIN_FILE=cmake/arm-toolchain.cmake`

After that, **CLion** will use ARM tools to build the project.

---

### Flashing

The `CMakeLists.txt` is configured for `STM32_Programmer_CLI.exe` (from **STM32CubeProgrammer**).  
Alternatively, lighter tools can be used (**OpenOCD**, **st-flash**, etc.).  
It is generally better to set flashing as a separate tool, but this depends heavily on the IDE used.
