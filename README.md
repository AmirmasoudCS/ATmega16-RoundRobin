# ATmega16-RoundRobin

A simple implementation of a **Round Robin CPU scheduling algorithm** on the ATmega16 microcontroller, written in C and AVR Assembly.

The project demonstrates fundamental operating system concepts, including process management, preemptive scheduling, timer interrupts, and context switching, using a microcontroller environment.

## Overview

The scheduler manages multiple processes and allocates CPU time to each process using a fixed time quantum. A hardware timer generates periodic interrupts, allowing the scheduler to perform context switches and distribute processor time among the available tasks.

The project includes:

- **Round Robin Scheduling:** Processes take turns executing with a fixed time quantum.
- **Preemptive Context Switching:** CPU registers and stack pointers are saved and restored using AVR Assembly.
- **Process Management:** Each process has its own Process Control Block (PCB) and dedicated stack.
- **Timer Interrupts:** Timer1 operates in CTC mode to generate periodic scheduling interrupts.
- **Task Execution:** Three independent tasks control separate LEDs.
- **Task Blocking:** Processes can be suspended for a specified number of scheduler ticks and resumed later.
- **LCD Monitoring:** An LCD displays information about the current process, process statistics, scheduler statistics, and scheduling configuration.
- **External Interrupts:** Push buttons connected to INT0 and INT1 allow manual navigation between LCD pages.

## Hardware Configuration

The project targets the **ATmega16** microcontroller with an 8 MHz clock frequency.

| Component | Connection |
|---|---|
| LED 1 | PA0 |
| LED 2 | PA1 |
| LED 3 | PA2 |
| LCD RS | PB0 |
| LCD Enable | PB1 |
| LCD D4–D7 | PB2–PB5 |
| NEXT Button | PD2 / INT0 |
| PREVIOUS Button | PD3 / INT1 |

Timer1 is configured in CTC mode with a prescaler of 1024 and a compare value of 77, generating interrupts approximately every 10 ms.

The Round Robin time quantum is configured as 10 timer ticks, corresponding to approximately 100 ms.

## Project Structure

```text
📁
├── 📁 simulation
│   └── 📄 Scheduler.pdsprj
├── 📁 src
│   ├── 📁 hardware
│   │   ├── 📄 context_switch.c
│   │   ├── 📄 context_switch.h
│   │   ├── 📄 context_switch.S
│   │   ├── 📄 display_manager.c
│   │   ├── 📄 display_manager.h
│   │   ├── 📄 lcd.c
│   │   ├── 📄 lcd.h
│   │   ├── 📄 timer.c
│   │   └── 📄 timer.h
│   ├── 📁 kernel
│   │   ├── 📄 process.c
│   │   ├── 📄 process.h
│   │   ├── 📄 queue.c
│   │   ├── 📄 queue.h
│   │   ├── 📄 scheduler.c
│   │   ├── 📄 scheduler.h
│   │   ├── 📄 scheduler_stats.c
│   │   └── 📄 scheduler_stats.h
│   ├── 📁 policies
│   │   ├── 📄 round_robin.c
│   │   ├── 📄 round_robin.h
│   │   └── 📄 scheduling_policy.h
│   ├── 📁 tasks
│   │   ├── 📄 task1.c
│   │   ├── 📄 task2.c
│   │   └── 📄 task3.c
│   └── 📄 main.c
├── ⚖️ LICENSE
├── 📄 Makefile
├── 📘 README.md
├── 📝 requirements.txt
├── 📄 Scheduler.pdsprj
└── 📄 Scheduler.pdsprj.DESKTOP-NKR64TQ.Data System.workspace
```
> Generated using [Tree Printer](https://github.com/AmirmasoudCS/Tree-Printer.git)

## Prerequisites

The project uses the AVR-GCC toolchain and GNU Make to compile the firmware. The development environment described below is Windows with MSYS2 UCRT64.

### 1. Install MSYS2

Download and install MSYS2 from:

https://www.msys2.org/

After installation, open the **MSYS2 UCRT64** terminal.

### 2. Install the AVR Toolchain

Update the MSYS2 package database and install the AVR toolchain:

```bash
pacman -Syu
```

If the terminal closes during the update, reopen UCRT64 and continue the update if necessary.

Install the AVR toolchain:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-avr-toolchain
```

This package group provides:

- **AVR-GCC:** C compiler for AVR microcontrollers.
- **AVR-Binutils:** Assembler, linker, and binary utilities.
- **AVR-LibC:** AVR C standard library and hardware-related headers.

### 3. Install GNU Make

```bash
pacman -S --needed make
```

### 4. Verify the Installation

Run the following commands in the UCRT64 terminal:

```bash
avr-gcc --version
```

```bash
avr-objcopy --version
```

```bash
make --version
```

Make sure all three commands execute successfully.

## Building the Project

Clone the repository:

```bash
git clone https://github.com/AmirmasoudCS/ATmega16-RoundRobin.git
```

Navigate to the project directory:

```bash
cd ATmega16-RoundRobin
```

Build the firmware:

```bash
make
```

The Makefile compiles the C and AVR Assembly source files and generates the following outputs inside the `build/` directory:

- `main.elf` – Linked AVR executable.
- `main.hex` – Intel HEX firmware image.

To remove generated build files and perform a clean rebuild:

```bash
make clean
```

```bash
make
```

## Simulation

The project includes a Proteus simulation.

To run it:

1. Open `simulation/Scheduler.pdsprj` in Proteus.
2. Configure the ATmega16 clock frequency to 8 MHz.
3. Load `build/main.hex` into the ATmega16 program file.
4. Start the simulation.

The LEDs demonstrate the execution of the individual tasks, while the LCD provides scheduler and process information. The push buttons allow navigation between the LCD pages.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.