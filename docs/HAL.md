# Host abstraction

Windows and Linux are bootloaders. The substrate owns its scheduler, its arenas, its instruction encoding, and its number formats. The host owns four things: a span of memory, a way to start a thread, a monotonic clock, and, later, a handle to a device.

## What the code calls

`src/hal.c` is the whole host surface.

| call | Linux | Windows |
| --- | --- | --- |
| `fsa_now_ns` | `clock_gettime(CLOCK_MONOTONIC)` | `QueryPerformanceCounter` |
| `fsa_parallel` | pthreads | `CreateThread` |
| pin | `pthread_setaffinity_np` | `SetThreadAffinityMask` |
| cores | CPUID leaf 0x1A | the same leaf |

Leaf 0x1A returns core type 0x40 for a performance core and 0x20 for an efficiency core on Intel hybrid parts. Threads are created against the P-core list first. If the leaf returns nothing, as on the build VM, every logical CPU is treated as eligible and pinning is still applied round-robin. `ftl hal` prints the classification it actually saw.

AVX2 is used only after CPUID and XCR0 say the OS has enabled YMM state. AVX-VNNI is leaf 7, subleaf 1, EAX bit 4. The 275HX has both and does not have AVX-512; the kernels do not use AVX-512.

There is no file system inside the world. The CLI uses stdio to load a source file. That is host tooling, not a creature capability. A creature that needs a byte string has it in its arena.

## UEFI, not built

A bare-metal boot is the same four calls with different bodies.

| call | UEFI body |
| --- | --- |
| memory | `AllocatePages` for one arena at start; the world never allocates again |
| thread | no threads until a second AP is started; L0–L1 run on the BSP |
| clock | the TSC, calibrated once from the UEFI stall or the PM timer |
| device | an exit-boot GOP framebuffer is optional and must not be in the state hash; a GPU after `ExitBootServices` is its own driver and is far past v0 |

`ExitBootServices` is the line where the host OS is gone. The snapshot format does not contain pointers, so it can be written to a raw disk block by a later storage call without knowing what an OS file is. That call is not in the tree.

The practical boot on the MSI is still WSL or a MinGW `gcc`, via `scripts/setup.ps1`. UEFI is the shape of the HAL, not a deliverable of this version.
