# Third party

No `LICENSE` file has been added for this repository. The owner has not chosen one. The notices below travel with the files they name.

## quantum_rng

| | |
| --- | --- |
| repo | https://github.com/tsotchke/quantum_rng |
| commit | `1a77e77f803c63883349b658361c06401cd8ceb7` |
| license | MIT. `Copyright (c) 2024 Tsotchke` |
| upstream | `src/entropy/hardware_entropy.c`, `src/entropy/hardware_entropy.h`, `src/health/health_tests.c`, `src/health/health_tests.h` |
| vendor | `vendor/tsotchke/quantum_rng/` (untouched copies; `health_tests.c` includes a header we do not build) |
| ours | `src/feral.c` |

`src/feral.c` is the chain and the health tests, retargeted. Windows draws use `BCryptGenRandom` instead of `rand_s`. A failed source is journaled. If every present source fails, the context halts. The state-vector simulator was not copied and is not an entropy source.

## Moonlab

| | |
| --- | --- |
| repo | https://github.com/tsotchke/moonlab |
| commit | `962a02a4b222dfb9188524662fe4ad7f95a886ff` |
| license | MIT. `Copyright (c) 2024-2026 tsotchke` |
| upstream | `src/crypto/sha3/sha3.c`, `sha3.h`, `src/applications/qrng_di.c`, `qrng_di.h` |
| vendor | `vendor/tsotchke/moonlab/` |
| ours | `src/feral_shake.c`, `src/feral_shake.h`, `src/feral_extract.c`, `src/feral_extract.h` |

SHAKE256 conditions feral draws. The Toeplitz extractor runs when the measured most-common-value estimate is below 7.5 bits/byte. `qrng_di_min_entropy_from_chsh` is Pironio et al., Nature 464 (2010). It is not wired to a simulator and it is not a random source.

## Noto Sans and Noto Sans Symbols 2

OFL 1.1. `Copyright 2018 The Noto Project Authors`. Files in `third_party/fonts/`, license text in `third_party/fonts/OFL.txt`. Taken from https://github.com/notofonts/noto-fonts (`hinted/ttf/NotoSans/NotoSans-Regular.ttf` and `NotoSansSymbols2/NotoSansSymbols2-Regular.ttf`).

Noto Sans Regular's cmap format 4 covers 2,840 codepoints. Noto Sans Symbols 2 covers 1,095. Those are outline fonts. They are not added on top of the Unifont count below, because the SDF atlas is the Unifont hex and most of those Noto scalars are already in it.

## GNU Unifont 18.0.02

| | |
| --- | --- |
| source | https://ftp.gnu.org/gnu/unifont/unifont-18.0.02/unifont_all-18.0.02.hex.gz |
| file | `third_party/fonts/unifont_all-18.0.02.hex` |
| license | GNU Unifont is dual-licensed: GPL-2.0-or-later with the GNU font embedding exception, and SIL OFL 1.1. See the upstream tarball `COPYING` and `OFL-1.1.txt`. |

`unifont_all` is the bitmap for Unifont (the Basic Multilingual Plane) and Unifont Upper (the higher planes) in one hex file. `src/glyph.c` indexes it on first use and rasterizes a signed-distance cell only for a codepoint that is asked for. The coverage function counts the lines it can rasterize. It does not precompute an atlas for every codepoint.
