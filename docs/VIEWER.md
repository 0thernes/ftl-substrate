# Viewer

The viewer reads snapshots. It does not write the world. `ui_open` and the rendered pixels are outside the hash. See `docs/VISUAL_PROVENANCE.md` for which state field paints which channel.

## Linux

From the repo root:

```bash
make test
./build/ftl demo soup --dump build/soup.ndjson
./build/ftl serve --replay build/soup.ndjson
```

Open http://127.0.0.1:8765 . The scrubber walks the ndjson. `ftl serve --live --seed 11` ticks a world and serves `/api/frame`.

## Windows

PowerShell, from the repo root. The script uses WSL if it is installed, otherwise `gcc` on `PATH` (MinGW-w64). The native link line includes `ws2_32` and `bcrypt`.

```powershell
powershell -ExecutionPolicy Bypass -File scripts\setup.ps1
.\build\ftl.exe demo soup --dump build\soup.ndjson
.\build\ftl.exe serve --replay build\soup.ndjson
```

Then open http://127.0.0.1:8765 in Chrome or Edge.

## GPU

The target machine is a Windows 11 laptop with an RTX 5070 Ti (12 GB) and a Core Ultra 9 275HX. This repo was built on a Linux VM with no NVIDIA device and no Vulkan device, so frames per second and VRAM on that GPU were not measured.

What is in the tree:

- `viewer/cell_update.wgsl` is the integer cell step. `fsa_cell_cpu` and `fsa_cell_shader` in `src/visual.c` are the CPU reference and a second spelling of the same shifts. The test runs both for 20 steps on 128 cells and requires the int32 buffers to match. That is the lab-mode parity of the arithmetic. It is not a capture from the 5070 Ti.
- `viewer/rd.wgsl` is a Gray-Scott step on an `rgba32float` storage texture.
- `viewer/shade.wgsl` is a fullscreen pass that colors bodies from `atp`, lineage, age, and `emit`.
- The page asks for a WebGPU adapter, compiles those modules, and prints the adapter name and a byte budget: one 4096-cell buffer, two 512² float textures, and four 1080p targets. That sum is about 48 MB. It is a size, not a driver reading. 48 MB is under 12 GB. A larger creature count stays small next to 12 GB as long as the buffers stay `N * 16` bytes plus the fixed textures. At 1e6 cells the storage buffer is 16 MB.

Chrome on that laptop uses D3D12 for WebGPU. The HUD is the place to read FPS. Color: the canvas is created in sRGB. OKLCH values from the snapshot are converted in `viewer.js`. A wide-gamut canvas (`display-p3` or `rec2020`) and a float render target are requested only when WebGPU is present; this VM's page load did not get an adapter, so the shot below is the canvas path.

## Fonts

`third_party/fonts/NotoSans-Regular.ttf` (about 2,840 codepoints) and `NotoSansSymbols2-Regular.ttf` are OFL. The genome stores any `uint32`. A codepoint the font does not cover is still indexed; the canvas draws `.notdef` or the provenance stamp. Dropping another OFL font into that directory does not require a code change.

## Layers

Ecology, the 256×256 word map, trit colors of genome words, the 11 pools, and a lineage strip. The word map is lit by the usage counts in the snapshot.
