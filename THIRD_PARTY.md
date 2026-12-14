# Third-party designs

Project code is under the PolyForm Noncommercial License 1.0.0 (`LICENSE`). That license does not replace a third-party MIT notice. Rows marked reimplemented were written from a described design and do not include upstream source. Rows marked copied are portions of MIT files, with the changes named in the file header. The MIT terms for those copies are at the bottom of this file.

| item | upstream | commit | license | how | our path |
| --- | --- | --- | --- | --- | --- |
| Factor-graph free energy and expected free energy for a two-state action choice | [tsotchke/eshkol](https://github.com/tsotchke/eshkol) `inference.cpp`, `forney_fg.cpp` | `04da561` (local mirror, 2026-12-05; not built here) | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |
| Global workspace softmax over module salience | same repo, `workspace.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |
| Fisher-protected consolidation step | same repo, `cls_zset_memory.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |
| Trajectory-balance loss on two paths | same repo, `gflownet_ebm.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |
| Predictive-coding local update, one unit | same repo, `gflownet_ebm.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |
| Signed Z-set canonicalisation and SHA-256 of the remaining pairs | same repo, `dbsp_zset_kg.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/harvest.c` |
| Creature-death release of tissue quanta into detritus | same repo, kernel supervisor notes | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/harvest.c` |
| Three-modulus residue dot with CRT, compared to an int64 dot | same repo, `ozaki_scheme.c` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/harvest.c` |
| Opcode-name table checked against `fsa_op_name` | same repo, X-macro tables | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `include/fsa_ops.def`, `src/harvest.c` |
| Unit-propagation SAT on 8 variables, one learned clause | same repo, `cdcl_sat.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/harvest.c` |
| Entropy source chain, RCT/APT health tests, fail-closed draw | [tsotchke/quantum_rng](https://github.com/tsotchke/quantum_rng) `src/entropy/hardware_entropy.c`, `src/health/health_tests.c` | `1a77e77` | MIT, Copyright (c) 2024 Tsotchke | copied, modified | `src/feral.c` |
| SHAKE256 / SHA3 sponge | [tsotchke/moonlab](https://github.com/tsotchke/moonlab) `src/crypto/sha3/sha3.c` | `962a02a` | MIT, Copyright (c) 2024-2026 tsotchke | copied, modified | `src/feral_shake.c` |
| Toeplitz extractor and the Pironio CHSH bound | same repo, `src/applications/qrng_di.c` | `962a02a` | MIT, Copyright (c) 2024-2026 tsotchke | copied, modified | `src/feral_extract.c` |

## MIT notice for the copied files

Copyright (c) 2024 Tsotchke

Copyright (c) 2024-2026 tsotchke

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

The project license still governs the rest of the tree. These terms cover the copied portions.

The Humunculus behavior loop follows the owner's design study (PeerCompute design study 001, version 0.1, 4 November 2026). That document is not committed here. See `docs/HUMUNCULUS.md`.
