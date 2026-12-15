# CoRTX

**A Lightweight Cooperative Multitasking OS for Tiny Embedded Systems**

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

---

## Key Features

- **Compact footprint** — ~150 lines of kernel code
- **Priority-based event queue** with delta-encoded timing
- **No preemption, no threads** — simple cooperative model
- **Zero dynamic allocation** — all memory statically allocated
- **X-macro based task registration** — compile-time task table generation

---

## Quick Start

```c
#include "ctxAPI.h"

void MyTask(CTX_EventId id)
{
    switch (id)
    {
    case CTX_EV_INIT:
        // Task initialization
        ctxPostEvent(MyTask_ID, 1, 100);  // Schedule event in 100 ticks
        break;
    case 1:
        // Handle event
        ctxPostEvent(MyTask_ID, 1, 100);  // Reschedule
        break;
    }
}

int main(void)
{
    ctxInit();  // Initialize kernel, calls all tasks with CTX_EV_INIT
    ctxRun();   // Run event loop (never returns)
}
```

Register your tasks in a `ctxUserTaskList.inc` file in your own project (on the include path; the library never needs editing):
```c
CTX_USERTASK( MyTask )
```

---

## Building

```bash
cd src/usr
make
./testapp
```

Requires: GCC or any C99 compiler.

---

## Testing

```bash
cd test
make test
```

39 unit and integration tests with 96% code coverage.

---

## Documentation

Full documentation available at [html/index.html](html/index.html):

- **Getting Started** — Introduction, installation, first program
- **User Guide** — Tasks, events, timing, porting
- **API Reference** — Complete function and type reference
- **Examples** — Blinky, state machine patterns

---

## Project Structure

```
cortx/
├── inc/                    # Public headers
│   ├── cortx.h             # Internal definitions
│   └── ctxAPI.h            # Public API
├── src/                    # Kernel implementation
│   ├── ctxInit.c           # Initialization
│   ├── ctxRun.c            # Main event loop
│   ├── ctxPostEvent.c      # Post events to queue
│   ├── ctxCancelEvent.c    # Cancel pending events
│   ├── ctxProcEv.c         # Event dispatch
│   ├── ctxWait.c           # Delay handling
│   ├── ctxData.c           # Global state
│   └── usr/                # Example application
├── test/                   # Unit tests (Unity framework)
└── html/                   # Documentation site
```

---

## Core API

| Function | Description |
|----------|-------------|
| `ctxInit()` | Initialize kernel, call all tasks with `CTX_EV_INIT` |
| `ctxRun()` | Run event loop (never returns) |
| `ctxPostEvent(taskId, eventId, delay)` | Post event to queue |
| `ctxCancelEvent(taskId, eventId)` | Cancel pending event |

---

## Platform Porting

Implement two functions for your platform:

```c
// Wait for time t, return actual time elapsed
CTX_EvTime ctxSysDelay(CTX_EvTime t);

// Called when event queue is empty (system idle/halt)
void ctxSysAbort(void);
```

See `src/usr/main.c` for POSIX reference implementation.

---

## Design Philosophy

CoRTX is designed for **simplicity** and **minimal footprint**:

- No malloc — all memory allocated at compile time
- No threads — cooperative task switching via event queue
- No complex scheduler — simple delta-encoded priority queue
- No hidden magic — ~150 lines of readable C code

Perfect for 8-bit microcontrollers and resource-constrained embedded systems.

**Interrupts:** CoRTX functions are not interrupt-safe and must not be called from an ISR. An ISR
communicates with a task through a `volatile` global (e.g. a single byte) which a polling task reads;
see the [porting guide](html/guide/porting.html).

---

## License

MIT License — see [LICENSE](LICENSE) for details.

---

## Author

Copyright (C) 2024-2025, Neil Johnson
