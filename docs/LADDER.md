# Ladder

Each rung runs by itself. Later rungs call earlier ones. A rung that is not in the tree is not implied by the ones above it.

## L0 — encoding, RNG, snapshot

`make test` builds `build/ftl` and `build/test_ftl`.

You can assemble `examples/count.fsa`, run it, and get 10. You can disassemble any 16-bit word and assemble it back. Philox matches the three Random123 vectors used in the tests. A world snapshot restores and replays to the same SHA-256. The ledger closes.

## L1 — a cellular world on the CPU

`ftl demo life` runs a blinker (period 2) and a glider-sized pattern. A 4-thread step matches the single-thread step. `ftl demo alife` runs 12 generations; on seed 7 the best score goes from 30 to 60 and the ledger residual is 0. `ftl demo lev` compiles the FTL-0 Levenshtein and returns 3, same as a native C implementation of the same distance, in 13115 interpreter cycles.

## L2 — a second executor for the same dot

The AVX2 kernel and the AVX-VNNI kernel return the same int64 sum as the scalar loop. That is the Tier-1 check for this one op. Measured on the build VM (4 vCPU, AVX2 and AVX-VNNI present), one run:

| path | time |
| --- | --- |
| scalar dot, -O2 | 0.34 ns/mac |
| explicit AVX2 | 0.072 ns/mac, 13.9 Gmac/s |
| AVX-VNNI | 0.179 ns/mac |

The VNNI kernel is bit-exact and slower. The bias correction that turns signed×signed into the unsigned×signed VNNI instruction is a scalar loop over the bytes. It is not a win until that correction is vectorized. The scalar number is not a pure one-instruction-per-mac baseline: `-O2` may autovectorize the C loop.

`hw/gpu/dot_i8.comp` is the GLSL statement of the same dot. `ftl hal` reports whether `libvulkan` is on the machine. There is no timed dispatch. NPU (Intel AI Boost) is roadmap. A 5070 Ti FP8/FP4 kernel is roadmap; the owner's GPU can run one, and this CI machine has no NVIDIA device, so no number is reported.

## L3 — first-playable creature slice

M001–M015 as in `docs/WORLD.md`. The ring forager is the playable artifact. It is not a body. Soft matter, XPBD, and the sensory bus are the next creature work, not a gap inside L0–L2.

## L4 — geometry and VSA

`ftl demo geom` checks the half-turn, the integer dilation, the pose inverse, a length-4 group word, the Sierpinski tile set, and an exact VSA unbind. Details in `docs/GEOMETRIC.md`.

## L5 — a latent predictor

`ftl demo jepa` fits a linear map from one 4-d view of a synthetic vector onto another 4-d view. The loss is in the latent space. There is no decoder back to the coordinates. On the built-in set the MSE goes from about 0.38 to about 0. `ftl demo lsm` steps a 16-unit reservoir and prints a delay probe that does not solve the task (accuracy near or below a coin flip). The reservoir runs and stays finite. It is not a trained liquid-state machine.

## Hardware rung, beside L2

`make hw` simulates the 9-trit adder and the 2-stage subset CPU with Icarus, then synthesizes the registered adder with Yosys for iCE40 and places it with nextpnr-ice40 on an HX1K (tq144).

One post-route run:

| item | value |
| --- | --- |
| device | iCE40 HX1K |
| logic cells | 218 / 1280 (17%) |
| clock | register to register through the adder |
| achieved Fmax | 27.39 MHz |
| period | 36.5 ns (13.6 ns logic, 22.9 ns routing in the critical-path report) |

The constraint passed to nextpnr is 12 MHz so a slow place-and-route still exits 0. The tool's own achieved frequency is 27.39 MHz. That is the number. It is not sub-nanosecond. A sub-nanosecond trit add would be an ASIC in a recent node, with a real cell library, and it has not been synthesized. The iCE40 result is what an open toolchain will sign.

The subset CPU (LI, ADD, TADD, HALT) matches the VM on `2+3=5`. It is not the full ISA in silicon.

## Host numbers are not the laptop's numbers

The table above is from the CI-class VM this repository was built on: 4 logical CPUs, AVX2, AVX-VNNI, no GPU used. The owner's machine is an MSI Vector 16 HX AI, Core Ultra 9 275HX (8 P-cores + 16 E-cores, AVX2 and AVX-VNNI, no AVX-512) and an RTX 5070 Ti Laptop. `ftl bench` is the command to run there. Expect a higher AVX2 rate on a P-core and a real GPU number only after a dispatch exists. `ftl hal` prints the core classification it could see. On the 275HX, leaf 0x1A should mark P-cores (type 0x40) and E-cores (type 0x20); hot threads are pinned to the P-core list first. On this VM every core is unclassified and is treated as eligible.

## Execution rung, under the interpreter

`src/exec.c` expands each opcode to a μop row and runs a trace of those μops. Ahead-of-time (`fsa_exec_aot`) and hot-path (`fsa_exec_jit`, threshold 3) both finish `examples/count.fsa` at r7 = 10, matching `fsa_vm_run`. The trace refuses a run if the bytes it decoded have changed. This is not a host JIT and not silicon microcode. The switch loop remains the semantics. `0x5F3759DF` is a host float hack with a checked error, not a faster ISA.

## Not on the ladder yet

Bare-metal UEFI. NPU. A GPU kernel that has been timed. Posit32, takum, a full MX block, KAN, sLTC as published, active inference, XPBD, the 825 checks, Lean export, interval arithmetic in the ISA, a 3×3 cube solver, conformal dilation. They are named in the other documents so a later change can land on a rung instead of starting over.
