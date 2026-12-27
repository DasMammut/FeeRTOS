# Source evidence map

Reviewed baseline: [1f1c76c324fc8628f101a4e897f6cb699a793ac4](https://github.com/DasMammut/FeeRTOS/tree/1f1c76c324fc8628f101a4e897f6cb699a793ac4), June 11, 2026. Line numbers refer to that revision. The manual uses the same pinned ranges. Build and verification evidence is recorded separately in Chapter 14.

| Subject | Baseline source and anchor | Implementation evidence |
| --- | --- | --- |
| Identity and API | `Public/FeeRTOS.h:1–27`, all `Public/*.h` | ATmega4809 and author in header. Ten API headers expose 42 functions and two critical-section macros. Configuration is in the eleventh header. |
| Integration | `main.c:1–48` | Compile-time clock value, GPIO event producer/consumer, two medium-priority tasks, explicit init and scheduler start. |
| Task lifecycle | `Private/FeeRTOS.c:19–152,247–254`, `Private/IFeeRTOS.h:21–46` | Append on create, pointer handles, independent block flags, delay timer, immediate stack/TCB free, no waiter detachment. |
| Stack storage | `Private/FeeRTOS_Stack.c:3–44`, `Private/IFeeRTOS_Stack.h:8–12` | Descriptor and buffer, descending post-decrement convention, silent push/pop checks. |
| Scheduler | `Private/FeeRTOS.c:95–110,162–245` | Startup selection, timer service, full scan and conditional second traversal, creation-order tie breaks, idle fallback assumptions. |
| Context frame | `Private/PortHW/atmega4809/Port_atmega4809_Port_ContextSW.S:14–111`, `Port_atmega4809_Port.c:5–25` in the same directory | PC bytes plus 33 software-pushed bytes, AVR C argument registers, context restore macro reused at startup, zero-register handoff gap. |
| Timebase and yield | `Private/PortHW/atmega4809/Port_atmega4809_TickTimer.c:3–57`, `Port_atmega4809_Port.c:27–38`, `Private/FeeRTOS.c:113–123,162–179`, `Public/FeeRTOS_GLOBALS.h:4–32` | Prescaler search, OVF service, forced tick suppression, nominal rather than measured rates. |
| Semaphores | `Private/FeeRTOS_Semaphore.c:3–82`, `Private/IFeeRTOS_Semaphore.h:10–15` | Bounded counter, FIFO intrusively linked waiters, direct handoff, deletion wakes without status. |
| Mutexes | `Private/FeeRTOS_Mutex.c:3–98`, `Private/IFeeRTOS_Mutex.h:7–11` | Recursive ownership, FIFO handoff, direct priority inheritance, partial restoration, no cleanup on delete. |
| Event groups | `Private/FeeRTOS_Eventgroup.c:3–98`, `Private/IFeeRTOS_Eventgroup.h:8–18` | AND/OR mask tests, heap wait records, shared Suspend bit, lost-wakeup window, deletion leaves waiters suspended. |
| Software timers | `Private/FeeRTOS_Timer.c:3–95`, `Private/IFeeRTOS_Timer.h:9–19` | Unsorted list, absolute wake tick, periodic increment, task dispatch, callback and list lifetime hazards. |
| Heap 1 | `Private/FeeRTOS_Heap1.c:5–128`, `Private/IFeeRTOS_Heap1.h:12–18` | Best fit, stored size, allocation rounding, split, immediate-neighbor merges and accounting. |
| Heap 2 | `Private/FeeRTOS_Heap2.c:5–132`, `Private/IFeeRTOS_Heap2.h:12–17` | Best fit, pointer-distance size, equivalent split and merge, same public symbols. |
| Heap selection | `Public/FeeRTOS_GLOBALS.h:20–32`, `Private/IFeeRTOS_Heap.h:4–9` | Checked-in Heap 1 and internal-fragmentation option. Exactly one allocator must define the shared symbols. |
| IPC wrappers | `Private/FeeRTOS_{Queue,Mailbox,Ringbuffer}.c`, corresponding `Private/IFeeRTOS_*.h` | Queue uses ring and two semaphore counts, mailbox is copy-only, ring reserves a slot and leaves indices unset. |
| Build provenance | Baseline Git tree; adjacent historical Atmel Studio project inspected locally | Current tree has no firmware build script, device pack, test runner or binary. Adjacent artifacts use earlier flat file layout and cannot establish execution for this baseline. |
| History | `2c37c39` (ATmega4809 port), `fb0b826` and `1e98a6b` (allocator work), `1f1c76c` (comments) | Explains port/layout and allocator evolution. History supplies source provenance rather than a runtime test record. |
| Individual contribution | Author confirmation accompanying this manual; headers in `Public/FeeRTOS.h` and `Private/FeeRTOS_Ringbuffer.c` | Architecture and kernel are independently authored. AVR-GCC/binutils, AVR-LibC device support and standard library are build dependencies. |

Update line anchors and the API inventory together when changing the reviewed baseline.
