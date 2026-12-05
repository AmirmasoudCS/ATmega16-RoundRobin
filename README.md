# ATmega16-RoundRobin

A simple **Round Robin CPU scheduler** for the ATmega16 microcontroller, written in C and AVR Assembly.

The project demonstrates basic operating system concepts: process management, preemptive scheduling, timer interrupts and context switching, running on a microcontroller.

<div align="center">

<img src="docs/images/preview.gif" alt="Demo" width="100%">

<em>Navigating the LCD pages with the NEXT and PREVIOUS buttons. <a href="docs/images/preview-cut.mp4">Full-quality video</a>.</em>

<br><br>

<img src="docs/images/circuit.png" alt="Circuit" width="100%">

</div>

## Features

- **Round Robin scheduling:** processes take turns using a fixed time quantum.
- **Preemptive context switching:** registers and stack pointers are saved and restored in AVR Assembly.
- **Process management:** each process has its own Process Control Block (PCB) and stack.
- **Timer interrupts:** Timer1 in CTC mode generates a scheduler tick every ~10 ms.
- **Three tasks:** each task does some work, lights its LED, then sleeps for a number of ticks.
- **Task blocking:** a task can sleep for a given number of ticks and is woken up automatically.
- **Idle task:** runs only when no other task is ready, and is the only code that updates the LCD.
- **LCD monitor with 5 pages:** switch between them with the NEXT and PREVIOUS buttons (INT0 / INT1).

## LCD Pages

| Page | Content |
|---|---|
| 1 | Last task that ran and the state of each task (`R` ready, `B` blocked) |
| 2 | Ticks each process has used (P1, P2, P3, idle) |
| 3 | Scheduler statistics: total ticks and context switches |
| 4 | Configuration: Round Robin quantum |
| 5 | Stack usage of each process (bytes) |

| Page 1 | Page 2 | Page 3 |
|---|---|---|
| ![Page 1](docs/images/page-1.png) | ![Page 2](docs/images/page-2.png) | ![Page 3](docs/images/page-3.png) |

| Page 4 | Page 5 | LEDs running |
|---|---|---|
| ![Page 4](docs/images/page-4.png) | ![Page 5](docs/images/page-5.png) | ![Simulation](docs/images/simulation.png) |

## Hardware Configuration

The project targets the **ATmega16** at **8 MHz**.

| Component | Connection |
|---|---|
| LED 1 | PA0 |
| LED 2 | PA1 |
| LED 3 | PA2 |
| LCD RS | PB0 |
| LCD Enable | PB1 |
| LCD D4–D7 | PB2–PB5 |
| NEXT button | PD2 / INT0 |
| PREVIOUS button | PD3 / INT1 |

- Buttons connect the pin to **ground**. The internal pull-up resistors are used.
- LCD RW must be connected to ground.
- Timer1 uses CTC mode, prescaler 1024 and compare value 77, giving a tick of about **10 ms**.
- The Round Robin time quantum is **10 ticks** (about 100 ms).
- Stack sizes: 128 bytes per task and 200 bytes for the idle task.

## Project Structure

```text
📁
├── 📁 docs
│   └── 📁 images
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
└── 📝 requirements.txt
```
> Generated using [Tree Printer](https://github.com/AmirmasoudCS/Tree-Printer.git)

## Installation

The firmware is built with the AVR-GCC toolchain and GNU Make. The steps below are for **Windows with MSYS2 UCRT64**.

### 1. Install MSYS2

Download and install MSYS2 from https://www.msys2.org/, then open the **MSYS2 UCRT64** terminal.

### 2. Install the AVR toolchain and Make

```bash
pacman -Syu
```

If the terminal closes during the update, reopen UCRT64 and run it again. Then install the tools:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-avr-toolchain make
```

### 3. Check the installation

```bash
avr-gcc --version
avr-objcopy --version
make --version
```

All three commands must run without errors.

## Building

Always build from the **MSYS2 UCRT64 terminal**. `avr-gcc` does not work correctly from PowerShell.

```bash
git clone https://github.com/AmirmasoudCS/ATmega16-RoundRobin.git
cd ATmega16-RoundRobin
make
```

The build creates these files in the `build/` folder:

- `main.elf`: linked executable
- `main.hex`: firmware image to load into the simulation

For a clean rebuild:

```bash
make clean
make
```

### Build mode

`src/main.c` has a `BOOT_MODE` setting (default **5**). In this mode the firmware runs normally, and after an unexpected restart it shows crash information on the LCD (restart count, last process, stack usage) before continuing. The other values are test modes used during development:

| Value | Behaviour |
|---|---|
| 0 | Normal firmware |
| 1 | LCD and buttons only, no scheduler |
| 2 | Scheduler and LEDs only, LCD not updated |
| 3 | Normal firmware with the button interrupts off |
| 4 | Normal firmware, always shows the crash information for 2.5 s at startup |
| 5 | Normal firmware, shows the crash information only after a restart |

## Simulation (Proteus)

1. Open `simulation/Scheduler.pdsprj` in Proteus.
2. Double-click the ATmega16 and set **Program File** to `build/main.hex`.
3. Make sure the ATmega16 runs at **8 MHz**. The project file selects the internal 8 MHz oscillator through the CKSEL fuses.
4. Start the simulation.

The three LEDs show the tasks working and sleeping. The LCD shows scheduler and process information. Use the **NEXT** and **PREVIOUS** buttons to move between pages.

## Troubleshooting

- **`make` fails without any error message:** you are probably in PowerShell. Use the MSYS2 UCRT64 terminal.
- **A flood of errors mentioning a header including itself:** a `.h` file contains the contents of a `.c` file. Check that each file is in the right folder with the right content.
- **Changes do not seem to take effect:** run `make clean` and `make`, then load `build/main.hex` into the ATmega16 again.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.