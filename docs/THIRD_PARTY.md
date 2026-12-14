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

Noto Sans Regular's cmap format 4 covers about 2,840 codepoints. That is not the whole Unicode set. The genome index is a `uint32`.
