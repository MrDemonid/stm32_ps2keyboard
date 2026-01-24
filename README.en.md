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


## Build and flashing.

The code is written using **CMSIS**, without third-party libraries, therefore it can be
used with any **IDE**.

In this case, the `arm-gnu-toolchain` version 14.2 was used, **CLion** as the IDE and
**OpenOCD** for flashing the microcontroller and debugging via the SWD interface. **CLion**
will automatically pick up **CMakePresets.json** and create the corresponding build profile
for the project.
The custom `Flash` target in **CMakeLists.txt** allows flashing the microcontroller via the menu
`Build->Build 'Flash'`.


### Debugging.

Debugging is performed using the OpenOCD server. To do this, in
`Run/Debug Configurations->Edit Configurations`
add a new configuration based on the `Embedded GDB Server` template:
- name: <profile name>
- **Target**: <target> (which will build the project)
- **Executable binary**: name of the executable file (it is better to use *.elf)
- **Debugger**: specify arm-none-eabi-gdb.exe from the toolchain
- **'target remote' args**: localhost:3333
- **GDB Server**: openocd.exe
- **GDB Server args**: -f openocd/stm32f103_debug.cfg

With some drivers, the debugger cannot correctly reset the microcontroller (or the NRST line
is not used at all). In this case, after starting the program, it is necessary to perform a
hardware reset of the microcontroller, after which the debugger will take control and start
executing the code.
