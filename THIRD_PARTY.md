# Third-party designs

Project code is under the PolyForm Noncommercial License 1.0.0 (`LICENSE`). That license does not replace a third-party MIT notice. No upstream source is copied into this repository. The rows below are reimplementations of a described design. The MIT text is not reproduced here because no MIT-licensed source was included. If a later change copies MIT code, the MIT notice stays in this file and in that file.

| item | upstream | commit | license | how | our path |
| --- | --- | --- | --- | --- | --- |
| Factor-graph free energy and expected free energy for a two-state action choice | [tsotchke/eshkol](https://github.com/tsotchke/eshkol) `inference.cpp`, `forney_fg.cpp` | `04da561` (local mirror, 2026-12-05; not built here) | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |
| Global workspace softmax over module salience | same repo, `workspace.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |
| Fisher-protected consolidation step | same repo, `cls_zset_memory.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |
| Trajectory-balance loss on two paths | same repo, `gflownet_ebm.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |
| Predictive-coding local update, one unit | same repo, `gflownet_ebm.cpp` | `04da561` | MIT, Copyright (c) 2025 tsotchke | reimplemented | `src/hume.c` |

The Humunculus behavior loop follows the owner's design study (PeerCompute design study 001, version 0.1, 4 November 2026). That document is not committed here. See `docs/HUMUNCULUS.md`.
