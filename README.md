# FTL Substrate

A small machine under FTL, built for artificial life and for models that write programs. The instruction encoding is 16 bits and closed: every pattern runs. The numbers are balanced ternary, posit16, a residue ring, and Q16.16, with an FP64 Kahan–Neumaier ledger because conservation is not a place to be clever. Windows and Linux are a bootloader. The world scheduler, the arenas, and the encoding belong to the substrate.

This copy is v0. It runs in emulation on a binary CPU. That is slower than native C for the same algorithm, and the iCE40 adder is not sub-nanosecond. Both are measured below. The primary user of the encoding is an agent or a genome, not a person reading source. The human documents are `docs/VISION.md` and the files next to it.

## Quick start

Linux, or WSL Ubuntu:

```bash
sudo apt-get install build-essential iverilog yosys nextpnr-ice40 python3
make test
make hw
./build/ftl bench
./build/ftl demo alife
```

Windows (PowerShell), from this directory. The script uses WSL if it is installed, and otherwise `gcc` on `PATH` (MinGW-w64):

```powershell
powershell -ExecutionPolicy Bypass -File scripts\setup.ps1
```

Docker:

```bash
docker build -t ftl-substrate .
docker run --rm ftl-substrate
```

`ftl hal` prints cores, AVX2, AVX-VNNI, and whether a Vulkan loader is present. `ftl bench` is the CPU number to compare across machines. The table below is one run on the VM this repo was built on (4 vCPU, AVX2 and AVX-VNNI, no GPU used). An MSI Vector 16 with a Core Ultra 9 275HX and an RTX 5070 Ti will not match it.

GPU cell-step timing is a different command. On the MSI, from this directory:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\gpu-report.ps1
```

That builds `ftl.exe` if it is missing, runs `ftl gpu-report` for the CPU reference, then opens `viewer/gpu-report.html` in Chrome or Edge with WebGPU enabled. The page dispatches `viewer/cell_update.wgsl` at 100, 1,000, 10,000 and 100,000 creatures, reads the buffer back, and checks it against the same i32 cell step. The JSON lands in `build/gpu-report.json`. `gpu_fps` and `gpu_vram_bytes` stay null when the browser has no adapter. Buffer sizes in that file are allocations, not a DXGI VRAM reading. This repository's Linux CI machine has no NVIDIA device, so it does not record a 5070 Ti frame rate.

## Commands

| command | result |
| --- | --- |
| `ftl demo life` | blinker period 2, parallel step matches |
| `ftl demo nn` | ternary XOR through the `TDOT` opcode |
| `ftl demo alife` | 12 generations, fitness, ledger residual |
| `ftl demo jepa` | latent MSE, no decoder |
| `ftl demo lsm` | reservoir step; the delay probe is not solved |
| `ftl demo geom` | half-turn, dilation, pose, group word, tiles, VSA |
| `ftl demo lev examples/levenshtein.ftl0` | edit distance 3 |
| `ftl run examples/count.fsa` | r7 = 10 |
| `ftl schema` | JSON description of the machine |
| `ftl demo hume` | 1D follow, adaptation, checkpoint hash |
| `ftl demo gaps` | soft body, assay, router, harvest, atlas gaps, lineage |
| `ftl checks` | oracle lines for the 825-check runner |
| `ftl oevo` | 4096-individual selection versus drift, 10^6 events |
| `ftl bench` | the table below, on your CPU |
| `ftl gpu-report` | CPU cell-step parity at 100 to 100,000 creatures; GPU fields stay null |
| `ftl soup-scale [n ticks]` | fixed-N verb soup, selection and drift, default 1024 by 200 |
| `scripts\gpu-report.ps1` | the same, plus a real WebGPU dispatch on Windows |
| `ftl demo soup` | lab soup, ledger, decode score |
| `ftl demo soup --feral` | the same with the hardware entropy journal |
| `ftl serve --replay file` | read-only viewer at http://127.0.0.1:8765 |

## Results

One run, build VM, `-O2`. The scalar dot is the C loop; the compiler may autovectorize it. The AVX2 column is the explicit kernel. Both match an int64 accumulator.

| measurement | value |
| --- | --- |
| int8/ternary dot, scalar -O2 | 0.34 ns/mac |
| int8/ternary dot, AVX2 | 0.062 ns/mac, 16.2 Gmac/s |
| int8 dot, AVX-VNNI | 0.176 ns/mac, bit-exact, slower (the signed correction is scalar) |
| posit16 add | 23.9 ns |
| Philox4x32-10 | 9.1 ns/draw |
| Life 128×128 × 8 generations | 1.50 ms |
| Levenshtein kitten/sitting | distance 3, 13115 interpreter cycles, 0.053 ms |
| Levenshtein pair checksum | 554324 over 2556 pairs, 68.7 ms |
| SECDED encode+decode | 305 ns/op |
| Landauer, 1 bit at 300 K | 2.871×10⁻²¹ J, reported, not deposited |
| multirate microbench | ideal work ratio 0.222, measured speedup 3.87× |
| 9-trit adder, iCE40 HX1K | 218 / 1280 logic cells (17%), 27.39 MHz, 36.5 ns |

The FPGA path is register to register, Yosys `synth_ice40` and nextpnr-ice40, critical path 13.6 ns logic and 22.9 ns routing. 36.5 ns is the period that corresponds to 27.39 MHz. A sub-nanosecond add would be a different silicon process and has not been run.

The Levenshtein interpreter is the reference. It is not competitive with FTL-via-gcc, or with a native C loop. That is the point of having a reference and a fast kernel as separate things.

`docs/ATLAS.md` is the rest of the named map: transreal division, tropical checksum 554324, duals, FRACTRAN, SECDED, Busy Beaver 2–4, and the finite analogues and classical simulations around them. `ftl demo atlas` prints the coverage counts. Quantum rows are arithmetic on this CPU. Art rows do not abort. Integer division by zero still writes 0.

## Layout

| path | what |
| --- | --- |
| `docs/VISION.md` | rule 1, P1–P10, what is not claimed |
| `docs/NUMBERS.md` | encodings, rounding, ledger |
| `docs/ISA.md` | FSA-1 |
| `docs/WORLD.md` | M001–M015 and the ring forager |
| `docs/GEOMETRIC.md` | Clifford, poses, groups, tiles, VSA |
| `docs/COGNITION.md` | which mechanisms exist, with the papers they follow |
| `docs/LADDER.md` | rungs that already run, and the ones that do not |
| `docs/HAL.md` | host calls, and the UEFI sketch |
| `docs/ATLAS.md` | atlas rows: native, simulated, analogue, art, or not computable |
| `docs/HUMUNCULUS.md` | headless body, policy, and the stage ladder |
| `docs/CUBE.md` | generated from the v3 cube CSV |
| `docs/AUDIT_SUBSTRATE.md` | every requirement id, with status and evidence |
| `sim/` is the C sources under `src/` | VM, numbers, world |
| `asm/` is `src/asm.c` | assembler and disassembler |
| `hw/` | Verilog, testbenches, GPU shader |
| `compiler/` is `src/compile.c` | FTL-0 |
| `examples/` | count, Levenshtein |
| `tests/test_all.c` | `make test` |

The directories in the original brief are the roles. The implementation is one C library so a Windows build is a single `gcc` line.

## Cube

Of the 1000 owner cells, this tree is native for 24, adapter for 396, and roadmap for 580. Native means the model primitive, the format, and the geometry all have a direct implementation. The rule is the weakest axis. `docs/CUBE.md` is regenerated by `python3 tools/gen_cube.py spec/alife_cube_v3.csv docs/CUBE.md`.

## License

Code in this repository is under the PolyForm Noncommercial License 1.0.0. The required notice is Copyright 2026 Alex Donahue (0thernes). The terms are in `LICENSE`.

Documentation, art, and generated visuals are under CC BY-NC 4.0. Those terms are in `LICENSE-DOCS`.

MIT notices for third-party designs stay in `THIRD_PARTY.md`. Those notices are not replaced by the project license.

## License of the numbers

Philox test vectors are the published Random123 known answers (Salmon et al., SC 2011). The NF4 levels are the QLoRA codebook (Dettmers et al., NeurIPS 2023). The cube CSV is the owner's v3 artifact, included so the coverage table can be regenerated.
