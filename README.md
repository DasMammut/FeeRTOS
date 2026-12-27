# FeeRTOS

**Embedded real-time kernel for ATmega4809 in C and AVR assembly**

FeeRTOS is a personal embedded kernel that manages task scheduling, context switching, synchronization, software timers and dynamic allocation. The ATmega4809 port connects the kernel to the timer interrupt and implements register and stack switching in AVR assembly. Both heap variants compile and link for the target.

## Technical reference

[**FeeRTOS – Kernel Architecture and Technical Reference Manual (PDF)**](docs/FeeRTOS-Technical-Reference.pdf) · 38 A4 pages · Revision 1.0

The 15-chapter manual covers context switching, scheduling, synchronization, both allocators, integration and verification. It includes 13 TikZ diagrams and a linked reference for all 42 public functions and two critical-section macros. [LaTeX source](docs/document.tex) · [Build guide and source evidence](docs/README.md)

## Architecture

![Kernel architecture showing application calls into synchronization, the scheduler and software timers, with heap storage and the ATmega4809 interrupt-driven context port below.](docs/architecture-overview.png)

| Area | Implementation |
| --- | --- |
| Scheduling | Priority-based selection with round-robin among eligible equal-priority tasks, task creation and deletion, suspension, resumption and delays |
| AVR port | TCA0 overflow interrupt, task stacks and AVR assembly context save and restore |
| Synchronization | Counting semaphores, recursive mutexes with direct priority inheritance, and event groups |
| Timers and IPC | Software timers and a callback task, plus queue, ring-buffer and mailbox APIs with documented constraints |
| Memory | Two selectable dynamic allocation implementations in the C kernel |

## Build and use

Use AVR-GCC with ATmega4809 device support, AVR-LibC and AVR binutils. The manual verified this diagnostic build with AVR-GCC 7.3.0 and the default Heap 1 selection. A separate temporary configuration selected Heap 2. Run from the repository root in Bash.

~~~sh
port=Private/PortHW/atmega4809
work=$(mktemp -d)
avr-gcc -mmcu=atmega4809 -std=gnu11 -Os -Wall -Wextra \
  -Wstrict-prototypes '-DF_CPU=(20000000UL/6)' \
  -IPublic -IPrivate -I"$port" \
  main.c Private/*.c "$port"/*.c "$port"/*.S -o "$work/probe.elf"
avr-size -A "$work/probe.elf"
avr-objdump -dr "$work/probe.elf"
~~~

The checked-in [GPIO demonstration](main.c) shows task creation, delays and event-group signaling. An application initializes the kernel before creating objects and tasks, then starts the scheduler. The manual describes the clock assumption, heap selection and toolchain constraints. Physical execution and flashing remain unverified.

Rebuild the manual with `make -C docs pdf` using the [TeX prerequisites](docs/README.md#build).

| Location | Contents |
| --- | --- |
| [Public/](Public/) | API headers and [build-time configuration](Public/FeeRTOS_GLOBALS.h) |
| [Private/](Private/) | Scheduler, synchronization, timers, IPC and allocators |
| [ATmega4809 port](Private/PortHW/atmega4809/) | Timer setup, device integration and assembly context switching |
| [docs/](docs/) | Technical reference, [examples](docs/data/examples.c) and [verification chapter](docs/chapters/14-verification.tex) |

## Verification and limitations

Both heap configurations compiled and linked for ATmega4809. Disassembly confirmed the TCA0 interrupt vector, register save and restore sequences, scheduler call and `reti` paths. Bounded host checks exercised seven scheduler decisions and software timer expiry, reload and wrap behavior. Physical AVR execution, measured latency and worst-case timing remain unverified.

The manual documents an AVR `r1` ABI gap at interrupt-to-C entry, early timer expiry across tick wrap, and ring-buffer capacity and lifetime issues affecting queues. The [limitations chapter](docs/chapters/15-limitations.tex) also records the `TickCount` multiple-definition dependency with `-fno-common`.

## Authorship and licensing

Andreas Fanninger independently designed the operating system architecture and wrote the kernel, including its low-level C and AVR assembly. FeeRTOS and FreeRTOS are separate projects.

The repository has no project-wide license file. The documentation fonts carry their own [SIL Open Font License](docs/framework/fonts/LICENSE.txt).

## Related projects

- [FPGA-RISC](https://github.com/DasMammut/FPGA-RISC) — Custom processor architecture and Verilog RTL implementation.
- [FeeFS](https://github.com/DasMammut/FeeFS) — Relocatable byte-array filesystem architecture implemented in C.
