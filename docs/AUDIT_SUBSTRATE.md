# Substrate audit

Date: 2026-12-14. Repository: ftl-substrate. Corrected after rebasing onto the verb, soup, and feral commit so those rows are not marked missing. This file is the row-by-row status against the owner's notes. Private sources are cited by id. Prompt text, the Humunculus design study, and the Fraser report are not quoted.

Status words: **done-verified** means a test locks the requirement as written. **partial** means some code and some test exist, and the written pass condition is not met. **simulated** and **analogue** are used for Atlas formulas and stand-ins that the catalog already distinguishes from a native object. **not-computable** means the row is an absence with a reason. **missing** means there is no implementation.

## Counts

Rows in the tables below: 4197.

| status | rows |
| --- | --- |
| done-verified | 32 |
| partial | 1601 |
| simulated | 3 |
| analogue | 5 |
| not-computable | 1 |
| missing | 2555 |

The 825 checks, the 100 milestones, the 1000 cube cells, and the 929 operators dominate the missing count. That is the result, not a rounding.

## Biggest gaps

1. 803 of the 825 checks are still `no-oracle-yet`. 21 pass and HW02 fails. See the later tables.
2. Milestones M025–M100 are still missing. M016–M024 have measured models.
3. The 48 core verbs and 929 catalog rows execute as chains (docs/VERBS.md). tests/test_verbs.c does not give each row its own oracle. There is no separate style mixer.
4. `viewer/` is a page and three shaders. It is not the 19-tab center, and a GPU observer-independence run was not done. The world hash still ignores `ui_open`.
5. Open-endedness, ontogeny, and the Fraser and Omega runtimes are missing.
6. The opcode enum is generated from `include/fsa_ops.def`. CDCL emits a DRAT add-line and a RUP check. The wide Ozaki pool is still not built.
7. A CfC is trained on the 1D plant and measured against the two-gain controller. It ties reach at 100/100 and loses on mean error. Speech, peers, and an articulated body are not built.
8. Atlas ids outside the 76-row catalog are mostly missing. The new D2-D6 and D10 notes in docs/ATLAS.md say so one by one.

Hardware note: numbers in docs/HAL.md and docs/HUMUNCULUS.md were measured on a build VM, not on the MSI Vector 16.

## After the check runner (this commit)

The tables below are the score at `ea039d7`, before this batch. They are not rewritten in place. The live 825-check score is `docs/CHECKS.md`, produced by `tools/emit_checks.py` from `spec/checks_825.json` and `ftl checks`. A pass exists only when `src/checks.c` has an oracle.

| set | before (`ea039d7`) | after this commit |
| --- | --- | --- |
| audit table rows | 4197: done-verified 32, partial 1601, simulated 3, analogue 5, not-computable 1, missing 2555 | the same table, kept as the before snapshot |
| 825 checks | no runner; treated as missing | pass 13, fail 0, no-oracle-yet 812 |
| M016–M024 | missing | measured models in `src/climb.c`; gates that the loops meet are locked by `fsa_climb_selftest` |
| M025–M100 | missing | still missing |
| Humunculus policy | two gains | CfC trained in-process beside the two-gain controller. Train error 0.2313 vs 0.2148. Held-out 0.2962 vs 0.2632. Reach 100/100 both. The CfC does not beat the two-gain error |
| assay | N=8, sign test, unread sham | N=24, Wilcoxon, Holm 3.58e-07 / 1 / 3.58e-07, norm-matched sham equals intact (34.292) |
| soup diversity | 0.0000 because the population was dead | selection, 100000 ticks, seeds 11/23/41: diversity 1.0000, pop 8/4/6, novelty 106/56/80, none extinct. Drift: seed 11 extinct at tick 25; seed 23 diversity 1.0000 pop 3 novelty 44; seed 41 pop 1 so diversity 0, peak 1.0000 |
| FTL_MASTER_PACKAGE | not in the notes folder | present. `REQUIREMENTS.csv` has 3475 rows with a prior score of MISSING 1642, PARTIAL 1042, NO-REQUIREMENT 483, OUT-OF-SCOPE-WITH-REASON 188, BUILT-VERIFIED 120. This commit does not adopt that score as a measurement. The rows this batch moves are the 13 check passes and M016–M024. The other rows stay unmet |

`BRIEF_GAPS.md` is about briefs that were shortened before they reached a builder. It is not a second spec. This file and `docs/CHECKS.md` are the rescore.

## After the matched-population run

`GAPS_AND_HOLES.md` is in the notes. Critical substrate bug G001 was a `snprintf` into `id[12]` and `name[40]` from a 160-byte field; `src/verbs.c` now copies bytes so gcc 14's truncation warning does not fire. G003 asked for a population that lasts and a selection-versus-drift test. The verb soup still is not that population. `ftl oevo` is.

| item | before | after |
| --- | --- | --- |
| 825 checks | pass 13, fail 0, no-oracle-yet 812 | pass 21, fail 1, no-oracle-yet 803 |
| HW02 | no oracle | fail: native allocation delta 0 across 10,000 ticks, and there is no WASM runtime |
| soup open-endedness | diversity 1.0 on 0–8 random founders | N = 4096 both arms, 10^6 events, 8 seeds. Selection beats drift on fitness, activity, depth, and branching (Holm p = 0.0469). Drift is higher on genotype entropy, behavior entropy, and ecology. Novelty hit 0 under selection on 3 seeds |
| M025–M030 | missing | measured, falsifier on the other arm. M031 onward is not built |
| 4-state CfC | not trained | held-out error 1.3572 vs two-gain 0.8548. Not kept |
| REQUIREMENTS.csv MISSING | 1642 rows in the prior score | not re-labeled. The rows this batch can move are the new check oracles, M025–M030, and the evolution comparison. The other MISSING rows are still unmet |

The fail on HW02 is an oracle. It is not a pass.

## Package review

`make CC=gcc-14` with the Makefile flags (`-Wall -Wextra -Werror`) built `build/test_ftl` and `build/test_verbs` on gcc 14.2.0. `./build/test_ftl` reported 0 failures. The format-truncation sites in `src/verbs.c` and `src/styles.c` copy bytes into the short id fields instead of using `snprintf`. An unused `call` array in `tests/test_verbs.c` was removed because gcc 14 rejects it under `-Werror`.

`docs/AUDIT_REQUIREMENTS.md` is a fresh status for all 3,475 requirement rows. The prior CSV labels are listed there and were not reused.

Claims from earlier replies that name this repo:

| id | verdict | why |
| --- | --- | --- |
| R0062 | verified | 16-bit closed ISA, `docs/ISA.md`, `make test` |
| R0128 | wrong | The reply said 68 atlas entries and 35 native. `fsa_atlas_selftest` locks 76 entries and native 39 |
| R0167 | verified | commit `8e2b29a` is on main; LICENSE is PolyForm Noncommercial 1.0.0 |
| R0183 runner sentence | wrong as a description of current main | A runner exists. `docs/CHECKS.md` is pass 21, fail 1, no-oracle-yet 803 |
| R0186 | verified | `tests/test_verbs.c` asserts `fsa_style_load` returns 28981 |
| R0188 tests | verified for `a79e850` | later commits also report `make test` at 0 failures on this machine |
| R0188 "all 825 have a runner" | verified for the runner, not for oracles | every id gets a status; 803 statuses are no-oracle-yet |

Ranked gaps that belong to this tree:

| rank | state |
| --- | --- |
| 1 gcc 14 build | fixed on this machine, gcc 14.2.0, `make CC=gcc-14` |
| 2 soup of thousands | the verb soup is still a small population. `ftl oevo` holds 4096 for 10^6 events. That is not the verb soup |
| 3 MSI 275HX bench | not run. This machine is not that CPU |
| 4 RTX 5070 Ti | not run. No GPU dispatch was added |
| 5 checks without oracles | 803 remain |
| 6 statistics gate | the assay selftest in `make test` is N=24, Wilcoxon, Holm. It is not the spec's full multi-arm protocol |
| 7 milestones | M016–M030 have reduced models. M031–M100 do not |
| 17 open-endedness metrics | `ftl oevo` reports activity, entropy, depth, branching, change, novelty. Selection does not win ecology |
| 22 learned policy | the 4-state CfC lost held-out error 1.3572 to 0.8548 and was not kept |
| 23 public Humunculus doc | left in place. This batch did not edit `docs/HUMUNCULUS.md` |

Items that cannot be done from this machine: a timed run on the Core Ultra 9 275HX, a dispatch on the RTX 5070 Ti, and a WASM `memory.grow` count. HW02 stays a fail until a WASM build exists.

A second pass read all 147 message entries (A0001–A0147, P001–P142). The first rescore had marked every Humunculus row partial. That was wrong. Speech, connectome, handoff, articulated body, and the learned router are unmet. The language-flag test is a pass. Message ids alone: verified-pass 6, partial 76, unmet 56, unverified 4 (P020, P089, P121, P122). P126 is partial: the code license is PolyForm Noncommercial, not MIT or Apache. P031 stays unmet: feral draws are opt-in. P058's "all MIT" is not true of the 28 pinned repos; the harvest notes 13 MIT.

A third pass measured the package files instead of trusting the earlier counts. SHA256 of all 11 originals matches `files/SHA256SUMS.txt` (0 mismatches). The 825 workbook check ids are the same set as `spec/checks_825.json`. All 1,000 cube cells are in `docs/CUBE.md`, and every owner badge matches the workbook (0 mismatches). Substrate tags stay 24 native, 396 adapter, 580 roadmap. None of those cells was executed. The workbook marks all 100 milestones "Not Yet". Sheet `04_Substrates_75_WSE.csv` has 85 data rows. The pin file has 28 clones, all ok, none skipped for size, and 13 MIT licenses. The answer ledger has 441 rows and is frozen at package build time; its note that the 825 checks have no runner is stale, because `ftl checks` now runs and `docs/CHECKS.md` is 21 pass, 1 fail, 803 no-oracle-yet. Atlas rows were scored from the D-table below instead of one blanket partial.

A fourth pass checked the tables against the code. `fsa_world_tick` does call `fsa_death_cleanup`. `src/assay.c` is N=24 with Wilcoxon and Holm, not 8 seeds and a sign test. `src/climb.c` has finite models for M016–M030, so those rows are partial, not missing. M004, M007, and principle P2 are passes. Principle P8 stays unmet. Four release gates are partial and nine are unmet. The 3,475-row score is verified-pass 41, verified-fail 1, partial 137, unmet 2,296, not-run 1,000.

A fifth pass compared the 825-row check table in this file to `docs/CHECKS.md`. Eighteen passes were still labeled missing or partial, including seven whose evidence said no test calls the check. HW02 was still partial, with the old 200-tick note. Those 19 rows now follow the runner: 21 done-verified, 1 verified-fail, and 803 with no oracle (18 partial stand-ins, 785 missing). The 3,475-row score does not move, because that file already read `docs/CHECKS.md`.


## What was shortened, stubbed, or faked

These are the places a reader could think a requirement was met. The status in the tables below is the corrected one.

| where | what the code or an earlier doc did | what the requirement asked |
| --- | --- | --- |
| src/hume.c policy | Two gains, grid search | A small neural agent that learns |
| src/hume_next.c | One scalar SSM and one trained threshold | A recurrent net (CfC, SSM, or spiking) and a learned router with an ablation study |
| src/assay.c sham | An unread channel, score unchanged | Size-matched sham (WSE04) and the spec's passive-body and shuffled-stream arms |
| src/assay.c N | N=24, Wilcoxon, Holm, norm-matched sham | Also a passive body, a shuffled stream, and delta_pair |
| src/softbody.c before this commit | Dissipation was `n - 0.98*n`, a constant | Booked non-negative numerical damping. This commit replaces that with the squared length of the constraint corrections and a ledger move into E_diss |
| src/softbody.c bus | Ray 0 only, four channels | The omnimodal bus (M031 and LIFE-L034) |
| src/harvest.c death | fsa_world_tick calls fsa_death_cleanup for starved tissue quanta | Supervisor cleanup of locks and every resource, not only tissue quanta |
| include/fsa_ops.def | The opcode enum and fsa_op_name both include this file | One X-macro is the source. The encoding fields are still written out by hand |
| src/harvest.c CDCL | Unit propagation, 8 vars, one learned clause | CDCL with an independent DRAT check |
| src/harvest.c residues | Moduli 251, 241, 239 | Ozaki's coprime pool and exact wide reconstruction |
| src/atlas_gap.c D10 | Five arithmetic identities, including 1+2=3 | Thirteen frameworks, each its own model |
| src/lineage.c identity | SHA-256 of a fixed schema string | An identity gate per release |
| src/world.c chemoton | Three counters | Gánti's three cycles |
| src/world.c M008 | A format tag | parts() / lesion() |
| fsa_world_hash | Two UI fields excluded | Viewer on/off equality |
| docs/CUBE.md native | An axis is native when a primitive exists | The cell is not executed as a creature |
| docs/WORLD.md M010, older text | Called the five mutants "not the full CI gate" | They now run in `make test`. The spec's assay still does not |
| docs/HUMUNCULUS.md p95 | 0.001 us | A batch of 1000 calls, at the timer floor. The 10 ms gate is met. The microsecond figure is not a benchmark |
| src/hume.c GFlowNet | A two-path loss that drops | Not a sampler over a creature DAG |
| fsa_cfc_step, fsa_lif_step, fsa_dcaap_xor, fsa_hopfield_step | Scalar or truth-table or a small net | The models named in the cube and the checklist |

The squared-correction dissipation is still not a kinetic-energy integral. The test locks that it is positive, that it books into E_diss, and that E_diss cannot fund ATP.


## Claims and the measurement behind them

| claim | where it is printed | measurement that exists | backed |
| --- | --- | --- | --- |
| seed 7 best score 30 to 60 | docs/WORLD.md, tests/test_all.c | one deterministic evolve, 12x20 ticks | yes, one run, not a population claim |
| ledger residual 0 on the integer schedule | docs/WORLD.md | fsa_ledger_ok after that run | yes for that schedule |
| multirate about 3.8x | docs/WORLD.md | fsa_multirate_bench, equal work per gear | yes as a microbench; the creature gate is not claimed |
| reach 100/100, stuck 0.010, collisions 0.160 | docs/HUMUNCULUS.md | fsa_hume_selftest on the 1D plant | yes for that plant |
| p95 0.001 us | docs/HUMUNCULUS.md | 64 batches of 1000 policy calls | the 10 ms gate is met; the 0.001 us figure is the timer floor |
| 5/5 seeds adapted error below frozen | docs/HUMUNCULUS.md | the five pairs printed there | yes |
| retain 100/100 | docs/HUMUNCULUS.md | refit back on friction 0.95 | yes for that plant |
| policy hash 72e83840881c183 | docs/HUMUNCULUS.md | SHA-256 of the two gains, first bytes | yes if the gains are unchanged |
| iCE40 trit adder 218/1280 LC, 27.39 MHz | docs/HAL.md | nextpnr --freq 12 | yes, from the hardware log of that build |
| cube native 24, adapter 396, roadmap 580 | docs/CUBE.md | tools/gen_cube.py axis tags | the counts match the tags; the cells are not run |
| catalog native 39, simulated 15, analogue 12, art 4, not computable 6 | docs/ATLAS.md | fsa_atlas_selftest reads those strings | yes for the catalog, which is not the PDF's id list |
| Levenshtein checksum 554324 | docs/ATLAS.md | fsa_levenshtein_checksum | yes |
| assay Holm p under 0.05 for lesion and baseline, sham over 0.5 | src/assay.c | fsa_assay_selftest, N=8, all differences same sign | yes for that fixture; not the spec's power |
| tetration 2 up-up 4 = 65536 | src/atlas_gap.c | fsa_atlasgap_selftest | yes |
| Weierstrass partial at 0 = 1.96875 | src/atlas_gap.c | six-term sum | yes |
| horn volume under pi | src/atlas_gap.c | pi*(1-1/n) | yes, by the closed form |

Remeasured on this VM during the commit that adds the gap sources (2026-12-14, America/Los_Angeles morning): `ftl demo alife` best score 30 then 60, ledger drift 0; `ftl demo hume` policy `72e83840881c183`, curve 0.8973 to 0.3737, reach 100/100, stuck 0.010, collisions 0.160, p95 0.001 us, miss 0, seeds 5/5 with frozen/adapted errors 0.4953/0.4436, 0.4819/0.4310, 0.4000/0.3532, 0.3912/0.3355, 0.4042/0.3416, retain 100/100; `ftl demo gaps` printed `gaps ok`. `make test` reported 0 failures.


## Prompts P001-P126

Ids only. The prompt text stays in the private log and is not copied here.

| id | status | evidence |
| --- | --- | --- |
| P001 | missing | The ask is omniscience and a fastest-in-the-world machine. This repo refuses those claims. docs/VISION.md. |
| P002 | partial | A closed 16-bit ISA, a ternary format, and an AOT/JIT trace exist. They are not a new non-binary stack and they are not a picosecond machine. |
| P003 | partial | A closed 16-bit ISA, a ternary format, and an AOT/JIT trace exist. They are not a new non-binary stack and they are not a picosecond machine. |
| P004 | partial | A closed 16-bit ISA, a ternary format, and an AOT/JIT trace exist. They are not a new non-binary stack and they are not a picosecond machine. |
| P005 | partial | A closed 16-bit ISA, a ternary format, and an AOT/JIT trace exist. They are not a new non-binary stack and they are not a picosecond machine. |
| P006 | partial | A closed 16-bit ISA, a ternary format, and an AOT/JIT trace exist. They are not a new non-binary stack and they are not a picosecond machine. |
| P007 | partial | A closed 16-bit ISA, a ternary format, and an AOT/JIT trace exist. They are not a new non-binary stack and they are not a picosecond machine. |
| P008 | partial | A closed 16-bit ISA, a ternary format, and an AOT/JIT trace exist. They are not a new non-binary stack and they are not a picosecond machine. |
| P009 | partial | src/world.c is a dome, not an operating system. It is small. |
| P010 | done-verified | docs/VISION.md states the primary users. The constraint is the requirement. |
| P011 | done-verified | docs/VISION.md states the primary users. The constraint is the requirement. |
| P012 | partial | The files were used as the spec. This audit is the coverage pass. The build is not the spec. |
| P013 | partial | The files were used as the spec. This audit is the coverage pass. The build is not the spec. |
| P014 | partial | The files were used as the spec. This audit is the coverage pass. The build is not the spec. |
| P015 | partial | The files were used as the spec. This audit is the coverage pass. The build is not the spec. |
| P016 | partial | The files were used as the spec. This audit is the coverage pass. The build is not the spec. |
| P017 | partial | No language model writes the force (src/hume.c). The cognition stack is a set of small prototypes, not a nature-scale model. |
| P018 | partial | docs/ATLAS.md plus src/atlas.c (76 catalog rows) and src/atlas_gap.c. Many PDF ids are missing. See the Atlas section. |
| P019 | partial | docs/ATLAS.md plus src/atlas.c (76 catalog rows) and src/atlas_gap.c. Many PDF ids are missing. See the Atlas section. |
| P020 | partial | This repository is the substrate. The explanation docs do not make the system those prompts describe. |
| P021 | partial | This repository is the substrate. The explanation docs do not make the system those prompts describe. |
| P022 | partial | This repository is the substrate. The explanation docs do not make the system those prompts describe. |
| P023 | partial | This repository is the substrate. The explanation docs do not make the system those prompts describe. |
| P024 | partial | This change is committed on main. Older cursor/* branches still exist on the remote from before the rule. |
| P025 | partial | This change is committed on main. Older cursor/* branches still exist on the remote from before the rule. |
| P026 | partial | This change is committed on main. Older cursor/* branches still exist on the remote from before the rule. |
| P027 | partial | This change is committed on main. Older cursor/* branches still exist on the remote from before the rule. |
| P028 | partial | Status questions. The honest status is this file. |
| P029 | partial | Status questions. The honest status is this file. |
| P030 | partial | ftl demo soup has birth, death, genome insertion, and a selection-versus-drift control (docs/SOUP.md). Diversity is one Hamming statistic. It is not a proof of open-ended evolution. |
| P031 | partial | ftl demo soup has birth, death, genome insertion, and a selection-versus-drift control (docs/SOUP.md). Diversity is one Hamming statistic. It is not a proof of open-ended evolution. |
| P032 | partial | ftl demo soup has birth, death, genome insertion, and a selection-versus-drift control (docs/SOUP.md). Diversity is one Hamming statistic. It is not a proof of open-ended evolution. |
| P033 | missing | No GOD or Fraser implementation. Fraser ids are below, with no code. |
| P034 | missing | No GOD or Fraser implementation. Fraser ids are below, with no code. |
| P035 | missing | No GOD or Fraser implementation. Fraser ids are below, with no code. |
| P036 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P037 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P038 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P039 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P040 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P041 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P042 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P043 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P044 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P045 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P046 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P047 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P048 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P049 | missing | No viewer, no color space, no style mixer, no One Lab tree. |
| P050 | partial | The ISA is a 16-bit word. It is still a binary encoding of 64 opcodes. |
| P051 | partial | The ISA is a 16-bit word. It is still a binary encoding of 64 opcodes. |
| P052 | partial | The ISA is a 16-bit word. It is still a binary encoding of 64 opcodes. |
| P053 | partial | The ISA is a 16-bit word. It is still a binary encoding of 64 opcodes. |
| P054 | missing | No Asmodensius or Omega runtime. |
| P055 | partial | Direction only. The tree is the v0 substrate plus the partial gaps in this commit. |
| P056 | partial | Direction only. The tree is the v0 substrate plus the partial gaps in this commit. |
| P057 | partial | Direction only. The tree is the v0 substrate plus the partial gaps in this commit. |
| P058 | partial | THIRD_PARTY.md lists reimplementations from the MIT Eshkol designs. QRNG is not in this tree. Non-MIT repos were not copied. |
| P059 | partial | THIRD_PARTY.md lists reimplementations from the MIT Eshkol designs. QRNG is not in this tree. Non-MIT repos were not copied. |
| P060 | partial | fsa_verb_exec and the 929-row catalog are in the tree (docs/VERBS.md). COLOR and GLYPH words exist. tests/test_verbs.c does not cover every catalog row, and there is no style mixer. |
| P061 | partial | fsa_verb_exec and the 929-row catalog are in the tree (docs/VERBS.md). COLOR and GLYPH words exist. tests/test_verbs.c does not cover every catalog row, and there is no style mixer. |
| P062 | partial | fsa_verb_exec and the 929-row catalog are in the tree (docs/VERBS.md). COLOR and GLYPH words exist. tests/test_verbs.c does not cover every catalog row, and there is no style mixer. |
| P063 | partial | fsa_verb_exec and the 929-row catalog are in the tree (docs/VERBS.md). COLOR and GLYPH words exist. tests/test_verbs.c does not cover every catalog row, and there is no style mixer. |
| P064 | partial | fsa_verb_exec and the 929-row catalog are in the tree (docs/VERBS.md). COLOR and GLYPH words exist. tests/test_verbs.c does not cover every catalog row, and there is no style mixer. |
| P065 | partial | fsa_verb_exec and the 929-row catalog are in the tree (docs/VERBS.md). COLOR and GLYPH words exist. tests/test_verbs.c does not cover every catalog row, and there is no style mixer. |
| P066 | partial | fsa_verb_exec and the 929-row catalog are in the tree (docs/VERBS.md). COLOR and GLYPH words exist. tests/test_verbs.c does not cover every catalog row, and there is no style mixer. |
| P067 | partial | fsa_verb_exec and the 929-row catalog are in the tree (docs/VERBS.md). COLOR and GLYPH words exist. tests/test_verbs.c does not cover every catalog row, and there is no style mixer. |
| P068 | partial | fsa_verb_exec and the 929-row catalog are in the tree (docs/VERBS.md). COLOR and GLYPH words exist. tests/test_verbs.c does not cover every catalog row, and there is no style mixer. |
| P069 | partial | See the harvest section. The language is not finished. |
| P070 | partial | See the harvest section. The language is not finished. |
| P071 | partial | See the harvest section. The language is not finished. |
| P072 | partial | Answered in docs/ISA.md and docs/LADDER.md. Not a speed result at the asked scale. |
| P073 | partial | Answered in docs/ISA.md and docs/LADDER.md. Not a speed result at the asked scale. |
| P074 | partial | Answered in docs/ISA.md and docs/LADDER.md. Not a speed result at the asked scale. |
| P075 | missing | No Blood compiler and no head-to-head in this repo. |
| P076 | partial | AVX2 int8 dot exists (src/dot_avx2.c). No AVX-512, by the machine rule. |
| P077 | missing | No picosecond measurement. The Humunculus p95 figure is at the timer floor; see the claims section. |
| P078 | partial | Work continued. The Atlas and the early constraints are partially met, not fully. |
| P079 | partial | Work continued. The Atlas and the early constraints are partially met, not fully. |
| P080 | partial | Work continued. The Atlas and the early constraints are partially met, not fully. |
| P081 | partial | Work continued. The Atlas and the early constraints are partially met, not fully. |
| P082 | partial | Work continued. The Atlas and the early constraints are partially met, not fully. |
| P083 | partial | The prompt log stays outside this repo on purpose. This file is the public coverage record, by id. |
| P084 | partial | The prompt log stays outside this repo on purpose. This file is the public coverage record, by id. |
| P085 | partial | The prompt log stays outside this repo on purpose. This file is the public coverage record, by id. |
| P086 | missing | No Unicode operator or glyph body. |
| P087 | partial | The cartesian product of styles is not materialized, which is why the drive is not full. The styles themselves are missing. |
| P088 | partial | The cartesian product of styles is not materialized, which is why the drive is not full. The styles themselves are missing. |
| P089 | missing | No glyph catalog, no color runtime, no style mixer. |
| P090 | missing | No glyph catalog, no color runtime, no style mixer. |
| P091 | missing | No glyph catalog, no color runtime, no style mixer. |
| P092 | missing | No glyph catalog, no color runtime, no style mixer. |
| P093 | missing | No glyph catalog, no color runtime, no style mixer. |
| P094 | missing | No glyph catalog, no color runtime, no style mixer. |
| P095 | missing | No glyph catalog, no color runtime, no style mixer. |
| P096 | missing | No glyph catalog, no color runtime, no style mixer. |
| P097 | missing | No glyph catalog, no color runtime, no style mixer. |
| P098 | missing | No glyph catalog, no color runtime, no style mixer. |
| P099 | missing | No glyph catalog, no color runtime, no style mixer. |
| P100 | missing | No glyph catalog, no color runtime, no style mixer. |
| P101 | missing | No glyph catalog, no color runtime, no style mixer. |
| P102 | missing | No glyph catalog, no color runtime, no style mixer. |
| P103 | missing | No glyph catalog, no color runtime, no style mixer. |
| P104 | missing | No glyph catalog, no color runtime, no style mixer. |
| P105 | missing | No glyph catalog, no color runtime, no style mixer. |
| P106 | missing | No glyph catalog, no color runtime, no style mixer. |
| P107 | missing | No glyph catalog, no color runtime, no style mixer. |
| P108 | missing | No glyph catalog, no color runtime, no style mixer. |
| P109 | missing | No glyph catalog, no color runtime, no style mixer. |
| P110 | partial | The ISA and the world exist. They are not the system those prompts describe. |
| P111 | partial | The ISA and the world exist. They are not the system those prompts describe. |
| P112 | partial | The ISA and the world exist. They are not the system those prompts describe. |
| P113 | partial | This file is that pass, for this repo. ftl-lang is a different repository and is not audited here. |
| P114 | partial | This file is that pass, for this repo. ftl-lang is a different repository and is not audited here. |
| P115 | partial | This file is that pass, for this repo. ftl-lang is a different repository and is not audited here. |
| P116 | partial | The tree is a library and a CLI, not a product surface. It is also not the open-ended life that was asked for. |
| P117 | missing | No visual runtime. |
| P118 | partial | The tests that exist are falsifiable. Most requirements have no measurement. |
| P119 | partial | Atlas section. The PDF is not fully implemented. |
| P120 | partial | Atlas section. The PDF is not fully implemented. |
| P121 | partial | docs name the MSI Vector and the RTX 5070 Ti. This VM did not run on that machine. No GPU kernel for the 5070 Ti. |
| P122 | partial | docs name the MSI Vector and the RTX 5070 Ti. This VM did not run on that machine. No GPU kernel for the 5070 Ti. |
| P123 | partial | This file. FTL_MASTER_PACKAGE was not in the notes folder at the time of the read. |
| P124 | partial | This file. FTL_MASTER_PACKAGE was not in the notes folder at the time of the read. |
| P125 | partial | This file. FTL_MASTER_PACKAGE was not in the notes folder at the time of the read. |
| P126 | done-verified | LICENSE is PolyForm Noncommercial 1.0.0. LICENSE-DOCS is CC BY-NC 4.0. THIRD_PARTY.md keeps the MIT notices for reimplementations. |


## Principles P1-P10

| id | name | status | evidence |
| --- | --- | --- | --- |
| P1 | Clean-Room Originality (Principles Only, Never Copies) | partial | THIRD_PARTY.md says reimplemented, no source copied. No scanner proves the tree is clean-room. |
| P2 | Compensated FP64 First-Law Closure & Second-Law Sink | done-verified | Same evidence as M004. |
| P3 | Causal Wiring & Zero Cosmetic Parts (`C-NC`) | partial | Same evidence as M009. |
| P4 | Seed Firewall, Domain-Isolated PRNG & Two-Tier Reproducibility | partial | Same evidence as M002 and M003. |
| P5 | Soft Embodied Allostasis, Chemoton Chemistry & Real Mortality | partial | Chemoton counts plus the 6-particle loop. fsa_world_tick calls fsa_death_cleanup. Not mortality of a soft body. |
| P6 | Controlled Multi-Arm Causal & FWER Statistical Proof | partial | src/assay.c: N=24, Wilcoxon, Holm, norm-matched sham. Still missing a passive body and a shuffled stream. |
| P7 | Neutral Operational Framing & Static/Mutant Anti-LARP Guard | partial | Five mutant fixtures reject the bad cases and accept the controls. They are not a CI scan of the source tree. No sentience claim is made. |
| P8 | Multicellular Ontogeny, Metamorphosis & Open-Ended Biosphere | missing | No ontogeny, no metamorphosis, no open-ended biosphere measurement. |
| P9 | Strict Observer Independence & Bounded Telemetry | partial | ui_open and ui_frames are excluded from fsa_world_hash. There is no viewer, so the hash was not compared with a camera on and off. |
| P10 | Hardware Frugality, Explicit Arena Accounting & Multirate Clocks | partial | Same evidence as M001 and M005. |


## Release gates GATE-01 to GATE-13

| id | name | status | evidence |
| --- | --- | --- | --- |
| GATE-01 | Standalone Git & Burn-on-Fail Seed Firewall | missing | The gate is not a CI job. |
| GATE-02 | 10,000-Tick Zero-Alloc SoA & Tier RAM Fit | missing | The gate is not a CI job. |
| GATE-03 | 11-Pool FP64 First-Law & Second-Law Closure | partial | Ledger closure is tested. The gate's full suite is not. |
| GATE-04 | 5 Anti-LARP Mutants (`Leaky-2e-11..Shuffled`) | partial | The five mutants run in make test. See M010. |
| GATE-05 | Wet Chemoton, Antithetic & 3-Phase Fasting | partial | See M011-M014. |
| GATE-06 | XPBD Soft Hydrostat & Passive Compliance | partial | See M021 and M022. |
| GATE-07 | Packed Multi-Precision Brain & 50% Offload | missing | The gate is not a CI job. |
| GATE-08 | Controlled Multi-Arm & Holm-Bonferroni FWER | missing | The gate is not a CI job. |
| GATE-09 | Ring-0 Immutable Tokenless WSE-12 Rollback | missing | The gate is not a CI job. |
| GATE-10 | Ontogeny, Blackiston Metamorphosis & Heredity | missing | The gate is not a CI job. |
| GATE-11 | 10,000-Tick Observer Independence & Governor | missing | The gate is not a CI job. |
| GATE-12 | 100% Clean-Room Non-Copy Originality | missing | The gate is not a CI job. |
| GATE-13 | Provenance, Citation & Errata Audit Closure | missing | The gate is not a CI job. |


## Build stages

| id | name | range | status | evidence |
| --- | --- | --- | --- | --- |
| Stage 0 | Preregistration, Repo & Tier Contract | M001–M003 | missing | No stage promotion gate. |
| Stage 1 | SoA Arena, Deterministic Math & Ledger | M004–M010 | missing | No stage promotion gate. |
| Stage 2 | Wet Autopoietic Chemoton Soma | M011–M020 | missing | No stage promotion gate. |
| Stage 3 | Soft Hydrostat & Omnimodal Sensorium | M021–M040 | missing | No stage promotion gate. |
| Stage 4 | Sparse Spiking, sLTC/CfC & Ganglia | M041–M050 | missing | No stage promotion gate. |
| Stage 5 | Associative, Hopfield & Replay Memory | M051–M060 | missing | No stage promotion gate. |
| Stage 6 | Workspace, HOT, Geodesics & Safe WSE | M061–M070 | missing | No stage promotion gate. |
| Stage 7 | Affective Selfhood & Forked `PCI*` Audit | M071–M080 | missing | No stage promotion gate. |
| Stage 8 | Ontogeny, Metamorphosis & Biosphere | M081–M100 | missing | No stage promotion gate. |


## Milestones M001-M100

| id | layer | title | pass target | status | evidence |
| --- | --- | --- | --- | --- | --- |
| M001 | L0 Arena | SoA TypedArray Memory Arena | 0 B alloc / 10k ticks | partial | tests/test_all.c: 200 ticks leave fsa_alloc_count unchanged. Not 10,000 ticks, not a JS TypedArray arena. |
| M002 | L0 Arena | Domain-Isolated Philox4x32 PRNG | 0 bit diff / 10k ticks | partial | fsa_philox_draw keys domain, entity, organ, tick, purpose, draw index. tests/test_all.c locks a known answer. The spec key also carries a version word; this one does not. |
| M003 | L0 Arena | Seed Firewall, Repo & Manifest | 0 leaks; 100% SHA | partial | fsa_seed_class and fsa_seed_retire. Practice 100-999, tuning 2000-2999, locked >= 5000. No clean-tree manifest gate. |
| M004 | L0 Arena | 11-Pool FP64 Kahan-Neumaier Ledger | /ΔE//(E0+Ein) < 1e-12 | done-verified | tests/test_all.c: fsa_ledger_ok, heat-to-ATP rejected, leak of -2e-11 and -1e-5 rejected. Kahan-Neumaier pairs. Relative drift gate is 1e-12. |
| M005 | L0 Arena | 5-Gear Deterministic Multirate Clock | ≥5.0× speed; err < 1% | partial | Dividers 1, 10, 100, 2000, 120000. fsa_multirate_bench is a microbench (docs/WORLD.md: about 3.8x). The creature-level >= 5x gate is not claimed. |
| M006 | L0 Arena | Canonical `.alifebin` & XOR Diff | 0 bit diff; Δ < 64 KB | partial | fsa_world_snapshot / restore / hash / fork. Magic FSA1, SHA-256. Not named .alifebin, and not a < 64 KB XOR diff. |
| M007 | L0 Arena | Integer-Guarded Q≤10 Register | 0 ≤ Q ≤ 10; ≤16 KiB | done-verified | fsa_q_bytes(10) == 16384 and fsa_q_bytes(32) fails. No statevector is allocated. |
| M008 | L0 Arena | Universal Typed Organ Adapter | 0 untyped/NaN ports | partial | A format tag per layer. Not parts() / lesion(). |
| M009 | L0 Arena | No-Cosmetic-Parts (`C-NC`) Sweep | 100% parts /Δy/ > ε | partial | fsa_audit_cosmetic. One probe, not a sweep of every organ. |
| M010 | L0 Arena | Originality & 5-Mutant CI Gate | 5 / 5 mutants rejected | partial | Five audits run inside make test. fsa_assay_selftest is N=24, Wilcoxon, Holm, norm-matched sham. Not an originality scan. |
| M011 | L1 WetBio | Gánti Chemoton Polymer Triad | 3/3 cycles essential; δ≥0.8 | partial | Counts A, T, pV. Uptake requires A > 0. Not Gánti's stoichiometry. docs/WORLD.md. |
| M012 | L1 WetBio | Michaelis-Menten Saturating Gut | v ≤ V_max; 0 blowups | partial | fsa_mm_int. Integer Michaelis-Menten, v <= Vmax. |
| M013 | L1 WetBio | 3-Phase Fasting & Ketone Sparing | ≥1.6× protein-spared t | partial | fsa_fasting_demo reports a tissue-sparing ratio on one fixture (docs/WORLD.md: 210 vs 50 ticks). |
| M014 | L1 WetBio | Positive-Orthant Antithetic Clamp | /e_ss/ < 1% set-point | partial | fsa_antithetic_demo. Clamped integrator. Not a proof of perfect adaptation. |
| M015 | L1 WetBio | 3-Timescale Satiation & TTC Drive | Hypoglycemia t < 2% | partial | fsa_ttc_forage is a scalar. The ring forager does not call it. |
| M016 | L1 WetBio | Osmotic Pump & Cori Lactate Loop | /ΔOsm/ < 3%; pH ≥ 7.1 | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M017 | L1 WetBio | Garcia Delayed Taste Aversion | Re-ingest ≤ 15%; δ≥0.6 | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M018 | L1 WetBio | Post-Absorptive Enthalpy Audit | Decoy share ≤ 10% ≤3 bouts | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M019 | L1 WetBio | Ring-0 Cardiac & O2 Perfusion | Vent lift ≥ 1.8×; 0 NaN | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M020 | L1 WetBio | CYP Detox, ROS & Immune Memory | 2nd clear time ≤ 0.5× 1st | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M021 | L2 Soft | Incompressible Hydrostatic Coelom | /ΔV//V_0 < 1.0% | partial | src/softbody.c: 6-particle polygon, /A-A0///A0/ < 0.01 after a perturbation. Not a coelom. |
| M022 | L2 Soft | XPBD Viscoelastic Membrane & Damping | 0 NaN; ΔE_diss ≥ -1e-15 | partial | XPBD distance and area constraints, compliance 0. Dissipation is the squared length of the corrections, booked ATP to E_diss, and a sink withdrawal is rejected. |
| M023 | L2 Soft | Biotensegrity & Crevice Squeeze | Pass ≥ 90% vs 0% rigid | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M024 | L2 Soft | 0-Brain Passive Terrain Stability | ≥1.8× dist; peak F ≤ 0.5× | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M025 | L2 Soft | Dual-Medium Peristaltic & Swim Gaits | Speed ≥ 0.4 BL/s both media | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M026 | L2 Soft | Switchable Wet Adhesion & Slime | Slip shear ≥ 3.0× control | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M027 | L2 Soft | Puncture Leak, Clotting & Blastema | Seal ≤ 15 s; loss < 8% E0 | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M028 | L2 Soft | Local Nociceptive Reflex & Autotomy | Escape ≥ 85%; /ΔE/ < 1e-12 | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M029 | L2 Soft | Arrhenius Q10 & Insulation Trade-Off | 2-niche fitness crossover δ≥0.5 | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M030 | L2 Soft | Turing Chromatophore Crypsis Skin | Capture rate ≤ 0.55× mutant | partial | src/climb.c finite model with a falsifier. Not the biological contract. |
| M031 | L3 Sense | Unified Typed Omnimodal Bus | 0 crashes; graceful ≥70% | partial | Four channels (proprio, contact, 4 rays). The fuse uses ray 0 only. Not an omnimodal bus. |
| M032 | L3 Sense | Continuum Skin Strain & Slip Sheet | Grip recovery ≤ 35 ms | missing | No implementation of this contract. |
| M033 | L3 Sense | Active Saccades & Motion Parallax | Range RMSE ≤ 12%; δ≥0.5 | missing | No implementation of this contract. |
| M034 | L3 Sense | Bilateral Plume Chemotaxis & Taste | Source hit ≥ 80% vs ≤25% | missing | No implementation of this contract. |
| M035 | L3 Sense | Log-Cochlea & Lateral-Line Array | Azimuth MAE ≤ 18°; δ≥0.5 | missing | No implementation of this contract. |
| M036 | L3 Sense | ATP-Priced Nocturnal Active Sense | Collisions ≤ 10%; ≥35% ATP save | missing | No implementation of this contract. |
| M037 | L3 Sense | Topographic Visceral Insula Map | Homeostatic survival δ≥0.6 | missing | No implementation of this contract. |
| M038 | L3 Sense | Földiák Decorrelation & Reafference | Mean /r_ij/ ≤ 0.15; cancel ≥70% | missing | No implementation of this contract. |
| M039 | L3 Sense | Attenuated In-World Field Senses | δ_pair ≥ 0.33 vs shuffle=chance | missing | No implementation of this contract. |
| M040 | L3 Sense | Immutable `.sensorlog` Replay Ring | SHA-256 0-bit diff | missing | No implementation of this contract. |
| M041 | L4 Neural | Packed CSR Event-Driven Spiking Core | k ∈ [1%,4%]; /ΔE/ < 1e-12 | missing | No implementation of this contract. |
| M042 | L4 Neural | Adaptive sLTC / CfC Liquid Constants | Accuracy lift ≥ +20%; δ≥0.45 | partial | fsa_cfc_step is one scalar. src/hume_next.c follows with a diagonal SSM, not an sLTC sheet. |
| M043 | L4 Neural | Two-Compartment Apical dCaAP XOR | XOR Acc ≥ 0.90 vs ≤0.55 cut | partial | fsa_dcaap_xor is the four-row truth table. |
| M044 | L4 Neural | Peripheral Ganglia & 50% Spike Offload | ≥50% spike/m save @ ≥speed | missing | No implementation of this contract. |
| M045 | L4 Neural | Homeostatic iSTDP, BCM & `‖W‖_2` Clamp | 0 runaway; ≥75% foraging kept | missing | No implementation of this contract. |
| M046 | L4 Neural | 7 Precursor-Limited Neuromodulators | 7 / 7 directional shifts p_H≤0.05 | missing | No implementation of this contract. |
| M047 | L4 Neural | Bounded Eligibility, e-prop & BTSP | Solve ≤ 15 trials; δ_pair ≥ 0.5 | missing | No implementation of this contract. |
| M048 | L4 Neural | PV+ Gamma Coherence & Delay Tuning | PLV ≥ 0.45; bind lift ≥ +18% | missing | No implementation of this contract. |
| M049 | L4 Neural | SCN Circadian × Adenosine Flip-Flop | Entrains ≤ 3 d; period 24±1h | missing | No implementation of this contract. |
| M050 | L4 Neural | Size-Scaled NREM SHY & Pruning | Weight norm CV ≤ 10%; +25% ret | missing | No implementation of this contract. |
| M051 | L5 Memory | Theta-Gamma 4-Slot Working Memory | ≥85% @ 4 items; predictable drop | missing | No implementation of this contract. |
| M052 | L5 Memory | Fusi Metaplastic Cascade Retention | Task-A LCB_95% > -0.05; δ≥0.5 | missing | No implementation of this contract. |
| M053 | L5 Memory | 2% SDR Expansion & Configural XOR | AB- Acc ≥ 0.88 vs ≤0.52 linear | missing | No implementation of this contract. |
| M054 | L5 Memory | Modern Hopfield + VSA CA3 Recall | Cosine ≥ 0.90 vs ≤0.45 lesion | partial | fsa_hopfield_step, small m. Not a CA3 with VSA. |
| M055 | L5 Memory | Prioritized NREM & Counterfactual REM | Zero-shot shortcut ≥ 75%; δ≥0.45 | missing | No implementation of this contract. |
| M056 | L5 Memory | Perceptual & REM Reality Monitoring | False-visit rate ≤ 5%; AUROC≥0.85 | missing | No implementation of this contract. |
| M057 | L5 Memory | Kamin Blocking & Conditioned Inhib. | Blocked cue V_B ≤ 0.25·V_ctrl | missing | No implementation of this contract. |
| M058 | L5 Memory | Latent Regime Context Switching | Re-adapt ≤ 2 trials vs ≥12 | missing | No implementation of this contract. |
| M059 | L5 Memory | Toroidal Grid & 45-Tick Permanence | Intercept err ≤ 1.5 BL; δ≥0.5 | missing | No implementation of this contract. |
| M060 | L5 Memory | Memory Reconsolidation & Checkpoint | 100% Ring-1 hash / ≥85% skill | missing | No implementation of this contract. |
| M061 | L6 Exec | Global Workspace & Lags 2–5 Blink | Lag 2–5 drop ≥25%; /Lag1-8/≤10% | partial | src/hume.c softmax over a fixed module list. No blink, no lag-2 sparing. |
| M062 | L6 Exec | Multiplicative Urgency-Gated EFE | Starve rate ≤ 3% vs ≥45% add. | partial | Two-action expected free energy in src/hume.c. No urgency sigmoid. |
| M063 | L6 Exec | Endogenous & Social Attention Schema | Spotlight MSE -35%; gaze δ≥0.4 | missing | No implementation of this contract. |
| M064 | L6 Exec | Calibrated HOT Confidence Opt-Out | ECE ≤ 0.08; survival +30% vs blind | missing | No implementation of this contract. |
| M065 | L6 Exec | 0-Trial Outcome Devaluation Arbiter | 0-trial press drop ≥ 65%; δ≥0.5 | missing | No implementation of this contract. |
| M066 | L6 Exec | Riemannian Danger-Geodesic Planner | Hazard damage ≤ 0.3× greedy | missing | No implementation of this contract. |
| M067 | L6 Exec | Counterfactual Regret & Subgoals | Steps-to-goal ≤ 0.55× flat RL | missing | No implementation of this contract. |
| M068 | L6 Exec | Pre-Motor Visceral 'Free Won't' Veto | Veto latency ≤ 50ms; death -70% | missing | No implementation of this contract. |
| M069 | L6 Exec | Unlearnable-Noise Humility Gate | Noise Δw & ATP ≤ 0.25× naive | missing | No implementation of this contract. |
| M070 | L6 Exec | Ring-0 Guarded Tokenless WSE-12 | 100% Ring-0 blocked; 0-bit undo | missing | No implementation of this contract. |
| M071 | L7 Self | 4-Timescale Affective Architecture | 4 distinct τ bands; δ_pair ≥ 0.4 | missing | No implementation of this contract. |
| M072 | L7 Self | Context-Gated Play, Care & Defense | Play drops ≥ 95% within 200 ms | missing | No implementation of this contract. |
| M073 | L7 Self | Efference-Copy Self-Recognition (`AE-2`) | Self-contingent d' ≥ 1.8 | missing | No implementation of this contract. |
| M074 | L7 Self | Trajectory-Curvature & Glitch Caution | Brake latency ≤ 3 steps; δ≥0.45 | missing | No implementation of this contract. |
| M075 | L7 Self | Sandboxed Physical Lever Mastery | 0 escapes; lever lift δ ≥ 0.45 | missing | No implementation of this contract. |
| M076 | L7 Self | Metric-Preconditioned & Winding State | Chatter flips -60%; MSE -20% | missing | No implementation of this contract. |
| M077 | L7 Self | Salience-Ordered Famine Triage (`N100`) | Core skill ≥ 85% vs ≤40% rand | missing | No implementation of this contract. |
| M078 | L7 Self | Forked-Snapshot Perturbational `PCI*` | PCI*_W ≥ 0.35; W-SWS ≥ 0.12 | missing | No implementation of this contract. |
| M079 | L7 Self | Markov Blanket & Traveling Waves | Wave R² ≥ 0.65 vs ≤0.15 scram | missing | No implementation of this contract. |
| M080 | L7 Self | Controlled Butlin-14 + F10 Scorecard | 14/14 p_Holm ≤ 0.05 & δ ≥ 0.33 | missing | No implementation of this contract. |
| M081 | L8 Onto | Yolk-Conserved Cleavage & Adhesion | /ΔE/ < 1e-12; sort ARI ≥ 0.80 | missing | No implementation of this contract. |
| M082 | L8 Onto | Critical-Period Overgrowth & Prune | Selectivity d' ≥ 1.5; -30% wires | missing | No implementation of this contract. |
| M083 | L8 Onto | Kleiber M^0.75 Allometry & Stages | Slope ∈ [0.70, 0.80]; R² ≥ 0.95 | missing | No implementation of this contract. |
| M084 | L8 Onto | Blackiston Metamorphosis Retention | Adult avoid ≥ 0.70 vs ≤0.20 ctrl | missing | No implementation of this contract. |
| M085 | L8 Onto | Bioelectric `V_mem` Polarity & Molt | Correct polarity ≥ 90% vs ≤30% | missing | No implementation of this contract. |
| M086 | L8 Onto | Cryptobiotic Vitrification Survival | Revive ≥ 90% vs 0% lesion | missing | No implementation of this contract. |
| M087 | L8 Onto | Disposable-Soma Senescence Trade-Off | Spearman ρ(fec, span) ≤ -0.55 | missing | No implementation of this contract. |
| M088 | L8 Onto | Stress Evolvability & F1 Thrift Mark | F1 span +25%; F3 washout <5% | missing | No implementation of this contract. |
| M089 | L8 Onto | Recombination & Zahavi/MHC Mate Choice | Outbred replete pref ≥ 0.72 | missing | No implementation of this contract. |
| M090 | L8 Onto | Compensated Nursing & Baldwin Effect | /ΔE//(E0+Ein)<1e-12; -40% trials | missing | No implementation of this contract. |
| M091 | L9 Eco | `O(N_pop+C_pairs)` Closed Biosphere | Slope ≤ 1.15× linear; <1e-12 | missing | No implementation of this contract. |
| M092 | L9 Eco | ATP-Honest Calls & Dialect Divergence | Bluff extinct; dialect Acc ≥ 0.80 | missing | No implementation of this contract. |
| M093 | L9 Eco | Kin Alarm, Trophallaxis & Reciprocity | Defector share drops ≤ 15% | missing | No implementation of this contract. |
| M094 | L9 Eco | Elder Demonstration & Sentinel Sleep | Ambush mortality ≤ 0.60× sync | missing | No implementation of this contract. |
| M095 | L9 Eco | Conformable Tool Use & Spoilage Cache | Unlock ≥ 80%; fresh pick ≥ 85% | missing | No implementation of this contract. |
| M096 | L9 Eco | Swarm Gradient Pooling & Zooid Castes | Swarm RMSE ≤ 0.65× solo | missing | No implementation of this contract. |
| M097 | L9 Eco | 3-Guild Food Web & Zoopharmacognosy | 3 guilds > 0 @ 50ks; load -60% | missing | No implementation of this contract. |
| M098 | L9 Eco | Daisyworld Albedo, Bridges & QD Map | ΔT_core ≤ 0.5× barren; <1e-12 | missing | No implementation of this contract. |
| M099 | L10 Ops | 19-Tab SeqLock Center & Governor Gate | SHA-256 0-bit diff; ≤16.7ms | missing | No implementation of this contract. |
| M100 | L10 Ops | Unified 825-Check & 13-Gate CI Sign-Off | 13 / 13 gates pass; 0 leaks | missing | No implementation of this contract. |


## Executable checks, all 825

Source: the JSON spec `executable_checks_825`. The checklist markdown contains the same 825 ids (compared token-for-token, 825 in both, none only on one side). The XML export is the same package. Status is against this repository, not against the spec's own `status` field, which is the clean-slate initial value. Oracle rows match `docs/CHECKS.md`: 21 done-verified, 1 verified-fail (HW02), 803 without an oracle. A row with no oracle keeps partial when a smaller stand-in exists, and missing otherwise.

| id | suite | group | title | description | status | evidence |
| --- | --- | --- | --- | --- | --- | --- |
| RPT-1 | L1_BUTLIN14 | Theory-Derived Indicators | Recurrent processing | Signals loop across recurrent local/areal pathways so perceptual state persists and refines after transient stimulus offset (`δ_pair ≥ 0.33` vs feedforward-only ablation). | missing | No test calls this check. |
| RPT-2 | L1_BUTLIN14 | Theory-Derived Indicators | Organised, integrated perception | Recurrent feedback binds distributed features into figure-ground segregated, conjunctive object representations (`Acc_conj - Acc_ff ≥ 0.15`). | missing | No test calls this check. |
| GWT-1 | L1_BUTLIN14 | Theory-Derived Indicators | Specialist modules | Multiple quasi-independent specialist subsystems (sensory, memory, visceral, motor) process domain streams in parallel (`modularity Q_mod ≥ 0.35`). | partial | A fixed list of module saliences. Not a specialist ecology. |
| GWT-2 | L1_BUTLIN14 | Theory-Derived Indicators | Limited-capacity workspace | Central bottleneck (`K_ws` slots) admits only winning coalitions, producing an **attentional blink maximal at lags 2–5 (`100–500 ms` SOA) with lag-1 sparing**. | partial | Softmax. No capacity limit that drops a module under load. |
| GWT-3 | L1_BUTLIN14 | Theory-Derived Indicators | Global broadcast | Workspace ignition broadcasts winning content down-tree to working memory, planning, affect, and motor specialists simultaneously (`≥ 80%` specialist receiver mutual info lift). | partial | The winner is a number. It is not broadcast into other organs. |
| GWT-4 | L1_BUTLIN14 | Theory-Derived Indicators | State-dependent attention | Endogenous goals, visceral drives, and current workspace context exert top-down gain modulation over specialist competition and ignition thresholds. | missing | No test calls this check. |
| HOT-1 | L1_BUTLIN14 | Theory-Derived Indicators | Generative perception & reality monitoring | Top-down generative model predicts sensory input and discriminates externally driven signal from endogenous replay/noise (`AUROC ≥ 0.80` vs shuffled monitor). | missing | No test calls this check. |
| HOT-2 | L1_BUTLIN14 | Theory-Derived Indicators | Higher-order meta-representations | Second-order monitor forms calibrated reliability/belief representations over first-order perceptual and policy states (`ECE ≤ 0.08`, Brier lift vs constant baseline). | missing | No test calls this check. |
| HOT-3 | L1_BUTLIN14 | Theory-Derived Indicators | Belief- & confidence-guided agency | Higher-order belief updates and calibrated confidence causally arbitrate pragmatic action, active epistemic scanning, and low-confidence opt-out. | missing | No test calls this check. |
| HOT-4 | L1_BUTLIN14 | Theory-Derived Indicators | Sparse & smooth quality space | Perceptual and affective states occupy a structured metric similarity manifold where representational distances systematically predict behavioral generalization (`Spearman ρ ≥ 0.65`). | missing | No test calls this check. |
| AST-1 | L1_BUTLIN14 | Theory-Derived Indicators | Attention schema | Internal predictive schema tracks, forecasts, and stabilizes the organism's own attentional state (and models conspecific gaze rays when social). | missing | No test calls this check. |
| PP-1 | L1_BUTLIN14 | Theory-Derived Indicators | Predictive processing | Hierarchical generative layers predict lower-level activity and update beliefs/weights via precision-weighted prediction errors (`residual drop ≥ 30%`). | partial | One predictive-coding unit in src/hume.c. Local update, one weight. |
| AE-1 | L1_BUTLIN14 | Theory-Derived Indicators | Instrumental agency | Acquires action-outcome contingencies from closed-loop feedback and immediately re-selects policies upon outcome devaluation (`0-trial` revaluation shift). | partial | src/hume.c 1D follow. Reach 100/100 on the plant in docs/HUMUNCULUS.md. Not instrumental agency in a dome. |
| AE-2 | L1_BUTLIN14 | Theory-Derived Indicators | Embodied forward self-model | Sensorimotor efference-copy forward model predicts self-generated sensory consequences and separates own motion from exogenous perturbation (`reafference cancel ≥ 70%`). | missing | No test calls this check. |
| F1 | L2_FRAMEWORKS10 | System Frameworks | Creativity machine (Thaler) | Keyed stochastic/REM perturbation generator paired with an internal world-model plausibility & homeostatic value critic discovering novel valid policies. | missing | No test calls this check. |
| F2 | L2_FRAMEWORKS10 | System Frameworks | Integrated Information Motivation / Forked-Snapshot PCI* | Evaluates joint integration and differentiation via Casali-style **forked-snapshot perturbational Lempel-Ziv complexity (`PCI*`)**—explicitly avoiding intractable `O(2^N)` exact IIT `Φ` claims. | missing | No test calls this check. |
| F3 | L2_FRAMEWORKS10 | System Frameworks | Active inference (Friston) | Policy selection jointly minimizes expected homeostatic divergence (pragmatic risk) and model parameter/state ambiguity (urgency-gated epistemic gain). | partial | src/hume.c two-state factor graph. Not a Forney graph. |
| F4 | L2_FRAMEWORKS10 | System Frameworks | Attention Schema Theory (Graziano) | Endogenous schema forecasts own attentional transitions and projects peer attentional vectors to predict social competition/cooperation. | missing | No test calls this check. |
| F5 | L2_FRAMEWORKS10 | System Frameworks | Oscillatory phase / traveling-wave routing | Distributed specialist spheres coordinate communication-through-coherence via PV+ phase-locked gamma windows and cortical traveling waves. | missing | No test calls this check. |
| F6 | L2_FRAMEWORKS10 | System Frameworks | Unlimited Associative Learning (UAL, Ginsburg & Jablonka) | Demonstrates compound cross-modal feature binding, trace conditioning across silent temporal gaps, and flexible second-order/reversal learning. | missing | No test calls this check. |
| F7 | L2_FRAMEWORKS10 | System Frameworks | Sensorimotor contingency mastery (O'Regan & Noë) | Learns lawful action-to-sensation Jacobians across soft-body posture shifts and land/water medium transitions. | missing | No test calls this check. |
| F8 | L2_FRAMEWORKS10 | System Frameworks | Projective egocentric perspective (Rudrauf) | Projects multisensory landmarks and visceral valence into a unified 3D egocentric reference frame supporting detour viewpoint transformation. | missing | No test calls this check. |
| F9 | L2_FRAMEWORKS10 | System Frameworks | Conscious Turing Machine (Blum & Blum) | Explicit `O(log M_mod)` up-tree competitive chunk tournament with threshold ignition and `O(1)`-hop down-tree broadcast to all specialists. | missing | No test calls this check. |
| F10 | L2_FRAMEWORKS10 | System Frameworks | Butlin-14 Indicator Profile Scorecard | Reports the 6-family profile vector `{RPT: x/2, GWT: x/4, HOT: x/4, AST: x/1, PP: x/1, AE: x/2}` plus an optional `14/14` full-suite milestone badge (never conflating distinct theories). | missing | No test calls this check. |
| CQM01 | L3_CQM25 | Core Organism Qualities | Heredity | Offspring inherit genomic/epigenetic parameters and exhibit positive parent-offspring trait heritability (`h² > 0.25` above random population draw). | done-verified | docs/CHECKS.md pass. h2 0.997 random 0.092. |
| CQM02 | L3_CQM25 | Core Organism Qualities | Open-endedness | Lineages exhibit non-saturating growth in held-out behavioral niche competence and interaction complexity significantly exceeding neutral-mutation drift controls. | missing | No test calls this check. |
| CQM03 | L3_CQM25 | Core Organism Qualities | Ecological coupling | Births, carrying capacity, and survival depend strictly on conserved dome primary production, grazing depletion, and detritus mineralization. | missing | No test calls this check. |
| CQM04 | L3_CQM25 | Core Organism Qualities | Adaptive morphology | Heritable soft-body geometry, compliance, and chamber traits trade off energetically across distinct physical niches (`2-niche` fitness crossover). | missing | No test calls this check. |
| CQM05 | L3_CQM25 | Core Organism Qualities | Embodied thermodynamic consistency | 11-pool compensated `FP64` ledger closes (`/ΔE/ / (E_0 + E_in,cum) < 1e-12`), `E_diss_num ≥ 0`, and internal ATP/fuel state causally drives behavior. | partial | Same evidence as M004, on the integer-quanta schedule. |
| CQM06 | L3_CQM25 | Core Organism Qualities | Perceptual integration | Multimodal sensory fusion outperforms best unimodal ablation under matched channel noise (`δ_pair ≥ 0.33`). | missing | No test calls this check. |
| CQM07 | L3_CQM25 | Core Organism Qualities | Within-lifetime learning | Online synaptic/state plasticity measurably improves survival and net kJ intake over weight-frozen genetic clones on identical locked seeds. | partial | Grid fit of two gains. Curve in docs/HUMUNCULUS.md. Not a learned network. |
| CQM08 | L3_CQM25 | Core Organism Qualities | Continual retention | Metaplastic cascade consolidation retains Task-A survival competence (`LCB_95% > -0.05`) after acquiring sequential Task-B/C contingencies. | partial | Refit policy, returned to friction 0.95, reach 100/100 on that plant. docs/HUMUNCULUS.md. |
| CQM09 | L3_CQM25 | Core Organism Qualities | Causal interoceptive model | Internal visceral forward model forecasts blood/store trajectories and initiates corrective foraging/shade action prior to homeostatic deficit. | missing | No test calls this check. |
| CQM10 | L3_CQM25 | Core Organism Qualities | Autonomous goal regulation | Maintains blood glucose, core temperature, and osmolarity within viable bounds via self-selected meal termination, rest, and microclimate choice. | missing | No test calls this check. |
| CQM11 | L3_CQM25 | Core Organism Qualities | Multi-step planning | Internal latent rollout or Riemannian geodesic search selects hazard-avoiding detours over myopic Euclidean greedy trajectories. | missing | No test calls this check. |
| CQM12 | L3_CQM25 | Core Organism Qualities | Compositional transfer | Recombines factorized learned cue/action primitives to solve held-out compound contingencies zero-shot (`Acc ≥ 0.75` vs `≤ 0.40` tabular control). | missing | No test calls this check. |
| CQM13 | L3_CQM25 | Core Organism Qualities | Metacognition | Calibrated uncertainty estimate gates active scanning and trap opt-out (direct cross-suite mirror of `HOT-2`; tracked once in de-duplicated tallies). | missing | No test calls this check. |
| CQM14 | L3_CQM25 | Core Organism Qualities | Costly signalling game | Senders pay proportional ATP to emit condition/alarm signals and receivers decode them above phase-shuffled stream controls. | missing | No test calls this check. |
| CQM15 | L3_CQM25 | Core Organism Qualities | Autopoietic boundary | Actively synthesizes membrane lipid `T`, pumps ions against osmotic lysis, and clots physical punctures (`SOFT17`, `SOFT21`). | partial | Same evidence as M011. |
| CQM16 | L3_CQM25 | Core Organism Qualities | Proactive self-maintenance | Acquires enthalpy, water, precursors, and thermal shelter ahead of lethal physiological thresholds (`TTC` margin > 0). | missing | No test calls this check. |
| CQM17 | L3_CQM25 | Core Organism Qualities | Closed-loop homeostasis | Autonomic and endocrine feedback loops reject step disturbances in fuel, O2, and pH with bounded settling time. | missing | No test calls this check. |
| CQM18 | L3_CQM25 | Core Organism Qualities | Structural resilience | Recovers viable foraging and homeostasis (`≥ 70%` intact lifespan) following `20%` random synapse loss or peripheral lobe trauma. | missing | No test calls this check. |
| CQM19 | L3_CQM25 | Core Organism Qualities | Recurrent persistence | Maintains task-relevant working state across stimulus-free delays via recurrent dynamics (direct mirror of `RPT-1`). | partial | src/hume_next.c diagonal state h = a*h + obs. One hidden scalar. |
| CQM20 | L3_CQM25 | Core Organism Qualities | Workspace broadcast | Capacity-limited ignition broadcasts winning coalitions across specialist spheres (direct mirror of `GWT-3`). | missing | No test calls this check. |
| CQM21 | L3_CQM25 | Core Organism Qualities | Non-circular integration | Perturbational complexity `PCI*` drops significantly under inter-module cut or NREM synchrony (direct mirror of `F2`). | missing | No test calls this check. |
| CQM22 | L3_CQM25 | Core Organism Qualities | Common-currency valence | Unified affective arbitration trades off caloric payoff against nociceptive damage and predation risk. | missing | No test calls this check. |
| CQM23 | L3_CQM25 | Core Organism Qualities | Substrate pluralism | Canonical `.alifebin` organism snapshot restores and executes consistently across CPU, WASM, and headless CI runtimes. | missing | No test calls this check. |
| CQM24 | L3_CQM25 | Core Organism Qualities | Deterministic reproducibility | Identical seed + Tier-1 config yields bit-exact SHA-256 state hash; perturbing any declared causal part diverges trajectory `> ε_noise` in its active regime. | done-verified | docs/CHECKS.md pass. bytes 4656 hash_match 1. |
| CQM25 | L3_CQM25 | Core Organism Qualities | Competence-validated scale | Scaling neural/morphological capacity produces statistically significant competence lift over a tuned `Competent Simple Baseline` on complex tasks. | missing | No test calls this check. |
| F-001 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Sparse expansion layer (granule-like) | Random fan-out `D -> 10D` plus `2%` k-WTA threshold rendering nonlinear XOR linearly separable. | missing | No test calls this check. |
| F-002 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Vector-symbolic binding (MAP) | Elementwise product of bipolar `(+1/-1)` module hypervectors injected into associative cortex. | done-verified | docs/CHECKS.md pass. unbind_dot 32. |
| F-003 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Holographic reduced representations | Circular-convolution role-filler binding (`FFT` or permutation) into fixed-width `D_lat` vectors. | missing | No test calls this check. |
| F-004 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Gamma-phase coincidence binding | Features spiking within one `5–15 ms` PV+ gamma window trigger coincidence-detecting readout cells. | missing | No test calls this check. |
| F-005 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Theta-gamma phase multiplexing | 4–7 ordered working-memory items maintained in distinct gamma subcycles nested inside one theta wave. | missing | No test calls this check. |
| F-006 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Shunting-inhibition XOR | Divisive dendritic conductance `I_exc / (g_leak + g_shunt)` peaks on single inputs and attenuates on joint drive. | missing | No test calls this check. |
| F-007 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Single-neuron dCaAP XOR | Human L2/3-inspired apical calcium potential peaking near threshold and attenuating on stronger dual input (Gidon et al. 2020). | partial | Same evidence as M043. |
| F-008 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Gain-field coordinate transform | Posture/gaze signal multiplicatively modulates sensory tuning curves to map retinotopic to body-centric space. | missing | No test calls this check. |
| F-009 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Sigma-pi dendritic branch clusters | Local synaptic products along individual dendritic branches summed at soma for conjunctive cue detection. | missing | No test calls this check. |
| F-010 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Mixed-selectivity random reservoir | Fixed contractive nonlinear projections (`‖W‖_2 ≤ 0.99`) yielding high linear-readout shatter dimensionality. | missing | No test calls this check. |
| F-011 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Low-rank tensor-product binding | Rank-`r` outer-product factorization `Sum_{i=1..r} (u_i ⊗ v_i)` avoiding full `O(D_lat²)` Kronecker blowup. | missing | No test calls this check. |
| F-012 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | Conjunctive CA3 place-cue cells | Sparse recurrent autoassociative units firing selectively only when spatial bump and sensory cue co-occur. | missing | No test calls this check. |
| F-013 | L4_FREAK100 | A. Binding and conjunction (multiplicative or nonlinear mixing) | L5 burst-event multiplexing | Somatic event rate transmits basal feedforward input while high-frequency burst fraction encodes apical feedback. | missing | No test calls this check. |
| F-014 | L4_FREAK100 | B. Temporal and analog coding beyond coarse rate levels | Time-to-first-spike (TTFS) coding | Stronger inputs cross threshold earlier in phase, encoding continuous rank-order intensity in 1 spike/unit. | missing | No test calls this check. |
| F-015 | L4_FREAK100 | B. Temporal and analog coding beyond coarse rate levels | Spiking LTC (sLTC) adaptive units | Input-modulated liquid conductance warps membrane `τ(x)` inside event-driven spiking units (Vanhalle & Gielen 2025). | missing | No test calls this check. |
| F-016 | L4_FREAK100 | B. Temporal and analog coding beyond coarse rate levels | Bounded local multirate substepping | Fast contact/membrane stiffness transients refine locally (`K_iter ≤ 8`) under conservative flux handoff. | missing | No test calls this check. |
| F-017 | L4_FREAK100 | B. Temporal and analog coding beyond coarse rate levels | Population dither quantization smoothing | Keyed independent subthreshold noise linearizes population transfer across coarse `int4`/`b1.58` thresholds. | missing | No test calls this check. |
| F-018 | L4_FREAK100 | B. Temporal and analog coding beyond coarse rate levels | Hybrid graded + spike transmission | Local gap/graded synapses transmit continuous somatic `V_m` alongside discrete long-range axonal spikes. | missing | No test calls this check. |
| F-019 | L4_FREAK100 | B. Temporal and analog coding beyond coarse rate levels | Liquid state machine (LSM) spiking pool | Contractive excitable spiking reservoir mapping temporal input streams into linearly separable states. | partial | fsa_lsm_step and ftl demo lsm. A small pool, not a lesion-tested liquid. |
| F-020 | L4_FREAK100 | B. Temporal and analog coding beyond coarse rate levels | FORCE-stabilized echo-state readout | Low-rank recursive least-squares readout feedback tames chaotic-edge continuous reservoir trajectories. | missing | No test calls this check. |
| F-021 | L4_FREAK100 | B. Temporal and analog coding beyond coarse rate levels | Polychronous axonal-delay groups | Time-locked spike cascades emerging from heterogeneous integer 3D conduction delays + STDP. | missing | No test calls this check. |
| F-022 | L4_FREAK100 | B. Temporal and analog coding beyond coarse rate levels | Resonate-and-fire damped oscillators | 2D coupled subthreshold variables resonating selectively to matched environmental vibration/call frequencies. | missing | No test calls this check. |
| F-023 | L4_FREAK100 | C. Predictive coding, precision & active inference | Precision-weighted predictive hierarchy | Top-down generative predictions cancel expected sensory input; learned inverse-variance weights residuals. | missing | No test calls this check. |
| F-024 | L4_FREAK100 | C. Predictive coding, precision & active inference | Precision-driven metacognitive opt-out | Sensory/world-model precision feeds `HOT-2` confidence to trigger active scanning or high-risk trap opt-out. | missing | No test calls this check. |
| F-025 | L4_FREAK100 | C. Predictive coding, precision & active inference | Interoceptive active inference | Visceral hunger, osmoregulation, and thermal drives arise from precision-weighted errors against homeostatic priors. | missing | No test calls this check. |
| F-026 | L4_FREAK100 | C. Predictive coding, precision & active inference | Urgency-gated expected free energy | Scores rollout policies by homeostatic utility plus survival-margin-gated epistemic information gain. | missing | No test calls this check. |
| F-027 | L4_FREAK100 | C. Predictive coding, precision & active inference | Apical-minus-basal local error | Apical predictive expectation subtracted locally from basal sensory drive to guide non-BPTT weight updates. | missing | No test calls this check. |
| F-028 | L4_FREAK100 | C. Predictive coding, precision & active inference | Glucose time-to-collision (TTC) drive | Forecasts time-to-hypoglycemia `(Glc - Glc_crit) / max(ε, -dGlc/dt)` to forage prior to energy crisis. | done-verified | docs/CHECKS.md pass. falling 1 rising 0. |
| F-029 | L4_FREAK100 | C. Predictive coding, precision & active inference | Adaptive interoceptive precision gate | Calibrated visceral forecast accuracy scales how strongly anticipated deficits override immediate sensory lures. | missing | No test calls this check. |
| F-030 | L4_FREAK100 | D. Homeostatic & visceral control (wet body) | Integral-feedback glycemic clamp | Time-integrated blood-glucose error drives insulin/glucagon balance to eliminate steady-state offset. | missing | No test calls this check. |
| F-031 | L4_FREAK100 | D. Homeostatic & visceral control (wet body) | Antithetic biomolecular integral motif | Non-negative species `z_1, z_2 ≥ 0` (`ż_1 = μ - η z_1 z_2`, `ż_2 = θ x - η z_1 z_2`) with zero dilution & dual-rail actuation achieving exact adaptation (Briat et al. 2016). | done-verified | docs/CHECKS.md pass. rc 0 mean 0.0000 open 1.0000. |
| F-032 | L4_FREAK100 | D. Homeostatic & visceral control (wet body) | Three-timescale satiation cascade | Fast mechanosensitive gut stretch -> medium CCK -> slow systemic leptin/GLP-1 meal termination. | missing | No test calls this check. |
| F-033 | L4_FREAK100 | D. Homeostatic & visceral control (wet body) | Circadian & seasonal rheostasis | Smoothly shifts lipid/thermal set-points across photoperiod cycles to pre-accumulate winter reserves. | missing | No test calls this check. |
| F-034 | L4_FREAK100 | D. Homeostatic & visceral control (wet body) | Workload organ hypertrophy/atrophy | Sustained mechanical or metabolic demand scales muscle/gill capacity within life at booked amino/ATP cost. | missing | No test calls this check. |
| F-035 | L4_FREAK100 | D. Homeostatic & visceral control (wet body) | Sub-lethal hormetic conditioning | Mild toxin or thermal challenge upregulates CYP/chaperone capacity, reducing damage on subsequent acute shock. | missing | No test calls this check. |
| F-036 | L4_FREAK100 | D. Homeostatic & visceral control (wet body) | Allostatic wear-and-tear integrator | Chronic stress-axis activation accumulates physiological strain that elevates repair cost and senescence rate. | missing | No test calls this check. |
| F-037 | L4_FREAK100 | D. Homeostatic & visceral control (wet body) | Uncoupled thermogenic heat valve | Regulated proton-leak thermogenesis converts lipid stores directly into `E_heat_phys` in cold microclimates. | missing | No test calls this check. |
| F-038 | L4_FREAK100 | D. Homeostatic & visceral control (wet body) | Astrocyte glycogen-lactate buffer | Glial glycogen reserve fuels intense local cortical spike bursts and recharges during quiet wake/NREM. | missing | No test calls this check. |
| F-039 | L4_FREAK100 | E. Glia, slow gating & volume neuromodulation | Tripartite astrocyte Ca2+ LTP gate | Long-term synaptic potentiation requires coincidence of synaptic eligibility with slow glial `Ca²⁺` elevation. | missing | No test calls this check. |
| F-040 | L4_FREAK100 | E. Glia, slow gating & volume neuromodulation | Gap-junction glial working memory | Diffusively coupled astrocyte calcium syncytium bridges multi-second silent trace-conditioning intervals. | missing | No test calls this check. |
| F-041 | L4_FREAK100 | E. Glia, slow gating & volume neuromodulation | Neuromodulator-gated specialist router | Tonic `DA, NE, 5-HT, ACh` concentrations re-weight Mixture-of-Specialists routing gains without weight churn. | missing | No test calls this check. |
| F-042 | L4_FREAK100 | E. Glia, slow gating & volume neuromodulation | Locus-coeruleus (NE) gain reset | Phasic `NE` sharpens exploit gain; sustained high tonic `NE` flattens policy temperature to escape depleted patches. | missing | No test calls this check. |
| F-043 | L4_FREAK100 | E. Glia, slow gating & volume neuromodulation | ACh expected vs NE unexpected uncertainty | `ACh` tracks known observation noise within a regime; `NE` spikes on abrupt latent world-rule switches. | missing | No test calls this check. |
| F-044 | L4_FREAK100 | E. Glia, slow gating & volume neuromodulation | Serotonergic temporal horizon scaling | Precursor-backed tonic `5-HT` increases effective discount factor `γ` so replete organisms wait for delayed rewards. | missing | No test calls this check. |
| F-045 | L4_FREAK100 | E. Glia, slow gating & volume neuromodulation | Diffusive neuropeptide mood field | Slow extracellular peptide half-lives (`minutes`) bias defensive vs affiliative circuit tone with zero point wires. | missing | No test calls this check. |
| F-046 | L4_FREAK100 | E. Glia, slow gating & volume neuromodulation | Size-scaled microglial NREM pruning | Complement-tagged low-utility synapses are pruned in NREM **proportionally to current post-natal synapse count**. | missing | No test calls this check. |
| F-047 | L4_FREAK100 | E. Glia, slow gating & volume neuromodulation | Size-scaled NREM SHY renormalization | Multiplicative slow-wave weight downscaling preserves relative learned ranks while preventing daytime saturation. | missing | No test calls this check. |
| F-048 | L4_FREAK100 | F. Plasticity rules & meta-learning | Evolvable ABCD local Hebbian rule | Heritable regional coefficients `Δw = η(A·pre + B·post + C·pre·post + D)·mod` bounded by `‖W‖_2 ≤ 0.99`. | missing | No test calls this check. |
| F-049 | L4_FREAK100 | F. Plasticity rules & meta-learning | Behavioral time-scale plasticity (BTSP) | Apical dendritic plateau potential retroactively writes one-shot episodic associations across `1–5 s` traces (Bittner et al. 2017). | missing | No test calls this check. |
| F-050 | L4_FREAK100 | F. Plasticity rules & meta-learning | Bounded sparse 3-factor eligibility | Circular-buffered active `pre × post` tags (`≤ 5%` synapses) converted to `Δw` on delayed neuromodulator arrival. | missing | No test calls this check. |
| F-051 | L4_FREAK100 | F. Plasticity rules & meta-learning | Symmetric e-prop spiking gradients | Forward-propagated local eligibility vectors approximate recurrent SNN credit assignment in `O(E_syn)` memory (Bellec et al. 2020). | missing | No test calls this check. |
| F-052 | L4_FREAK100 | F. Plasticity rules & meta-learning | Sliding-threshold BCM homeostasis | Postsynaptic firing-rate EMA shifts LTP/LTD crossover threshold to stabilize feature selectivity. | missing | No test calls this check. |
| F-053 | L4_FREAK100 | F. Plasticity rules & meta-learning | Fan-in normalized UAL updates | Normalizes associative weight increments by active cue L1 norm so compound cues do not overshoot singletons. | missing | No test calls this check. |
| F-054 | L4_FREAK100 | F. Plasticity rules & meta-learning | Fusi multi-state cascade synapses | Discrete metaplastic biochemical depth states yield power-law memory retention against catastrophic forgetting. | missing | No test calls this check. |
| F-055 | L4_FREAK100 | F. Plasticity rules & meta-learning | Keyed node-perturbation credit | Correlates keyed exploratory somatic conductances with global reward-prediction error for gradient-free motor tuning. | missing | No test calls this check. |
| F-056 | L4_FREAK100 | F. Plasticity rules & meta-learning | Broadcast feedback alignment | Fixed contractive random top-down error projections drive multi-layer credit without symmetric weight transpose. | missing | No test calls this check. |
| F-057 | L4_FREAK100 | F. Plasticity rules & meta-learning | Földiák Hebbian/anti-Hebbian whitening | Feedforward excitation + plastic lateral inhibition decorrelates redundant multimodal sensory channels. | missing | No test calls this check. |
| F-058 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Coordinate CPPN bauplan generator | Compact coordinate network evaluated at Gear-4 developmental milestones to paint symmetric body/brain priors. | missing | No test calls this check. |
| F-059 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Gene-regulatory-network (GRN) cleavage | Small TF interaction matrix (`16–64` genes) governs mitotic differentiation, chamber count, and receptor density. | missing | No test calls this check. |
| F-060 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Co-evolved regional plasticity rates | Genomic neuromodulator gains and regional learning-rate schedules co-adapt alongside soft morphology. | missing | No test calls this check. |
| F-061 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Store- & crowding-gated fecundity | Autonomous budding/oviposition requires surplus maternal lipid stores and non-saturated local carrying capacity. | missing | No test calls this check. |
| F-062 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Compensated First-Law maternal provisioning | Exact `FP64` enthalpy transfer from parent `E_stores` into egg yolk `E_stores` + transfer heat (`/ΔE/ < 1e-12`). | missing | No test calls this check. |
| F-063 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Degenerate repertoire group selection | Structurally distinct micro-circuits compete for trophic maintenance while serving overlapping survival functions. | missing | No test calls this check. |
| F-064 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Genomic bottleneck innate motifs | Compressing connectome rules (`< 1 KB` genome -> `> 500K` synapses) forces reusable innate sensorimotor priors. | missing | No test calls this check. |
| F-065 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Turing reaction-diffusion patterning | Coupled activator-inhibitor PDEs self-organize somatotopic columns and cryptic skin pigmentation. | missing | No test calls this check. |
| F-066 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Gap-junction bioelectric shape memory | Tissue-wide `V_mem` depolarization gradient stores anterior-posterior anatomical target polarity across injury. | missing | No test calls this check. |
| F-067 | L4_FREAK100 | G. Developmental & evolutionary indirect encodings | Decay-bounded famine epigenetics | Maternal starvation sets reversible chromatin-like metabolic thrift marks decaying within `1–2` replete generations. | missing | No test calls this check. |
| F-068 | L4_FREAK100 | H. Stochastic & quantum-inspired exploration (with mandatory classical controls) | Recorded QRNG / Philox entropy stream | Immutable recorded hardware QRNG `.sensorlog` (or `Philox4x32-10`) drives exploration; benchmarked vs matched PRNG. | missing | No test calls this check. |
| F-069 | L4_FREAK100 | H. Stochastic & quantum-inspired exploration (with mandatory classical controls) | State-dependent parametric weight noise | Learnable exploration variance shrinks automatically as local prediction residuals converge. | missing | No test calls this check. |
| F-070 | L4_FREAK100 | H. Stochastic & quantum-inspired exploration (with mandatory classical controls) | Heavy-tailed Lévy-walk search | Truncated power-law run lengths (`μ ≈ 2.0`) accelerate sparse resource patch discovery when local odor vanishes. | missing | No test calls this check. |
| F-071 | L4_FREAK100 | H. Stochastic & quantum-inspired exploration (with mandatory classical controls) | Langevin membrane posterior sampling | Keyed stochastic drift-diffusion dynamics sample multi-modal latent world interpretations under ambiguity. | missing | No test calls this check. |
| F-072 | L4_FREAK100 | H. Stochastic & quantum-inspired exploration (with mandatory classical controls) | Capped superposition option register | Coherent sub-register (`0 ≤ Q ≤ 8` inside global `Q ≤ 10` cap) interferes action amplitudes; **must beat equal-param classical `SO(2)^Q` control**. | missing | No test calls this check. |
| F-073 | L4_FREAK100 | H. Stochastic & quantum-inspired exploration (with mandatory classical controls) | Chaotic itinerancy attractor hopping | Weakly unstable deterministic low-dimensional trajectories visit candidate behavioral modes without external noise. | missing | No test calls this check. |
| F-074 | L4_FREAK100 | H. Stochastic & quantum-inspired exploration (with mandatory classical controls) | Ising/Hopfield instinct relaxation | Bounded `4-step` spin-glass settling snaps ambiguous predator cues onto low-latency defensive reflexes. | missing | No test calls this check. |
| F-075 | L4_FREAK100 | H. Stochastic & quantum-inspired exploration (with mandatory classical controls) | Subthreshold stochastic resonance | Calibrated background membrane noise lifts weak subthreshold plume/vibration cues into detectable spike timing. | missing | No test calls this check. |
| F-076 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | 12-Organ closed-loop sensorimotor brain | Causally wired sensory bus, Hopfield CA3, world model, critic, workspace, affect, brainstem Ring-0, and CPG ganglia. | missing | No test calls this check. |
| F-077 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Predictor-residual metacognitive critic | World-model prediction residual variance feeds `HOT-2` uncertainty directly without oracle labels. | missing | No test calls this check. |
| F-078 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Cerebellar forward-cancellation sidecar | Granule sparse expansion + Purkinje error-driven LTD cancels sensory delay and self-reafference. | missing | No test calls this check. |
| F-079 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Striatal D1/D2/STN action race gate | Direct (`Go`), indirect (`NoGo`), and hyperdirect (`STN` global pause) channels arbitrate specialist motor bids. | missing | No test calls this check. |
| F-080 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Parallel column reference-frame voting | Cortical-like sensorimotor columns track object-centric pose hypotheses and reach lateral consensus. | missing | No test calls this check. |
| F-081 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Fast Workspace + slow reservoir shadow | Low-capacity `20 Hz` global broadcast paired with a high-dimensional slow unconscious echo reservoir. | missing | No test calls this check. |
| F-082 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Dual-hemisphere callosal consensus | Exploit-specialized and novelty-monitoring sub-spheres coordinate across bandwidth-capped callosal fibers. | missing | No test calls this check. |
| F-083 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Mushroom-body Kenyon valence sidecar | Clean-slate `2%` sparse SDR expansion (**engineering choice inspired by `5–10%` fly Kenyon odor sparsity**, Aso et al. 2014) + DA compartment tagging. | missing | No test calls this check. |
| F-084 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Octopus-inspired brachial arm autonomy | **`~2/3` of total neurons** reside in distributed soft-limb cords (Hochner 2012), solving local wrapping & compliance without central lag. | missing | No test calls this check. |
| F-085 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Algebraic VSA episodic hippocampus | Binds `(Place ⊗ Cue ⊗ Outcome)` into one queryable hyperdimensional vector supporting cue/place unbinding. | missing | No test calls this check. |
| F-086 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Visceral-to-cortical gain hypernetwork | Slow endocrine/visceral vector generates low-rank multiplicative gain masks for fast sensorimotor spheres. | missing | No test calls this check. |
| F-087 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Decaying outer-product fast weights | Short-lived Hebbian scratchpad matrix `A(t)` binds temporary relational variables within multi-step episodes. | missing | No test calls this check. |
| F-088 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Phase-coincidence spike routing | Query-key spike phase alignment gates value packet transfer across hub bottlenecks without dense softmax. | missing | No test calls this check. |
| F-089 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Modern continuous Hopfield settling | Log-sum-exp energy landscape retrieves sharp full-episode latents from `≥ 50%` masked cues in `≤ 3` steps. | missing | No test calls this check. |
| F-090 | L4_FREAK100 | I. Whole-brain & multibrain 'Frankenstein' hybrids | Tolman-Eichenbaum factorized map | Factorizes abstract transition topology (toroidal grid) from sensory landmark identities (`CA3` bind). | missing | No test calls this check. |
| F-091 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | Ephaptic local extracellular coupling | Local mean-field voltage gradient weakly phase-couples adjacent packed units without point synapses. | missing | No test calls this check. |
| F-092 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | Capped dipole beat-frequency clock | Internal phase-oscillator bank (`Q ≤ 6`); **must beat parameter-matched classical Kuramoto oscillator bank**. | missing | No test calls this check. |
| F-093 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | Spine-neck electrical compartmentalization | Activity-dependent per-synapse conductance scalar gates local dendritic plateau cooperativity. | missing | No test calls this check. |
| F-094 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | Adaptive axonal conduction-delay tuning | Myelin-like velocity adjustment aligns arrival latencies of convergent sensory pathways onto coincidence cells. | missing | No test calls this check. |
| F-095 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | PV+ gap-junction inhibitory syncytium | Resistive coupling across fast-spiking interneurons stabilizes crisp `40 Hz` gamma windows. | missing | No test calls this check. |
| F-096 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | Homeostatic branching-ratio criticality | Gain homeostasis tunes avalanche branching ratio near `σ ≈ 0.98–1.00` to maximize dynamic range without seizure. | missing | No test calls this check. |
| F-097 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | Synaptic tag-and-capture consolidation | Intrinsic excitability bias + protein-synthesis resource pool converts transient tags into durable engrams. | missing | No test calls this check. |
| F-098 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | Microbiome-vagal precursor coupling | Symbiotic gut fermentation products modulate host tryptophan/5-HT availability and nutrient-specific appetite. | missing | No test calls this check. |
| F-099 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | Circadian-gated anabolic/catabolic plasticity | Waking phase favors tag formation & LTP; NREM slow-wave window unlocks complement pruning & `SHY`. | missing | No test calls this check. |
| F-100 | L4_FREAK100 | J. Biophysical & integrative mechanisms (strictly in-world & lesion-tested) | Morphology-as-inference soft remodeling | Slow viscoelastic rest-length and stiffness adaptation reduces chronic sensorimotor prediction error at ATP cost. | missing | No test calls this check. |
| LIFE-L001-A1 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L001 Metabolism | Metabolism — Attr 1 | 5 nutrient compartments (gut, blood, liver, fat, muscle) | missing | No test calls this check. |
| LIFE-L001-A2 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L001 Metabolism | Metabolism — Attr 2 | 11-pool FP64 Kahan-Neumaier ledger (<1e-12) | missing | No test calls this check. |
| LIFE-L001-A3 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L001 Metabolism | Metabolism — Attr 3 | Glycogen, lipo-, keto- & gluconeogenesis flux | missing | No test calls this check. |
| LIFE-L001-A4 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L001 Metabolism | Metabolism — Attr 4 | ATP currency gating spikes & motors | missing | No test calls this check. |
| LIFE-L001-A5 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L001 Metabolism | Metabolism — Attr 5 | Heritable traits paid from same ATP/mass budget | missing | No test calls this check. |
| LIFE-L002-A1 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L002 Feeding / appetite | Feeding / appetite — Attr 1 | Ghrelin, leptin & insulin-like signals | missing | No test calls this check. |
| LIFE-L002-A2 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L002 Feeding / appetite | Feeding / appetite — Attr 2 | Deficit drive suppressed by post-absorptive insulin | missing | No test calls this check. |
| LIFE-L002-A3 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L002 Feeding / appetite | Feeding / appetite — Attr 3 | Motor foraging act harvesting patch mass | missing | No test calls this check. |
| LIFE-L002-A4 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L002 Feeding / appetite | Feeding / appetite — Attr 4 | 3-timescale satiation cascade | missing | No test calls this check. |
| LIFE-L002-A5 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L002 Feeding / appetite | Feeding / appetite — Attr 5 | Macronutrient-selective taste choice | missing | No test calls this check. |
| LIFE-L003-A1 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L003 Digestion | Digestion — Attr 1 | Lumen chyme transit & Michaelis-Menten absorption | missing | No test calls this check. |
| LIFE-L003-A2 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L003 Digestion | Digestion — Attr 2 | Autonomous enteric motility rhythm | missing | No test calls this check. |
| LIFE-L003-A3 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L003 Digestion | Digestion — Attr 3 | Vagal nutrient/stretch afferents | missing | No test calls this check. |
| LIFE-L003-A4 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L003 Digestion | Digestion — Attr 4 | Symbiotic gut flora fermentation | missing | No test calls this check. |
| LIFE-L003-A5 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L003 Digestion | Digestion — Attr 5 | Ingested toxin emesis / malabsorption | missing | No test calls this check. |
| LIFE-L004-A1 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L004 Excretion / waste | Excretion / waste — Attr 1 | Nitrogenous waste from protein catabolism | missing | No test calls this check. |
| LIFE-L004-A2 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L004 Excretion / waste | Excretion / waste — Attr 2 | Excreted mass debited from internal ledger | missing | No test calls this check. |
| LIFE-L004-A3 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L004 Excretion / waste | Excretion / waste — Attr 3 | Detritus deposited into local world grid | missing | No test calls this check. |
| LIFE-L004-A4 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L004 Excretion / waste | Excretion / waste — Attr 4 | Osmotic water & ion clearance | missing | No test calls this check. |
| LIFE-L004-A5 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L004 Excretion / waste | Excretion / waste — Attr 5 | Conspecific scent cue from waste marks | missing | No test calls this check. |
| LIFE-L005-A1 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L005 Thermoregulation | Thermoregulation — Attr 1 | Metabolic & damping heat booked to E_heat_phys | missing | No test calls this check. |
| LIFE-L005-A2 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L005 Thermoregulation | Thermoregulation — Attr 2 | Adaptive thermogenesis under cold/deficit | missing | No test calls this check. |
| LIFE-L005-A3 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L005 Thermoregulation | Thermoregulation — Attr 3 | Surface & core temperature sensed | missing | No test calls this check. |
| LIFE-L005-A4 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L005 Thermoregulation | Thermoregulation — Attr 4 | Uncoupled thermogenic lipid buffer | missing | No test calls this check. |
| LIFE-L005-A5 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L005 Thermoregulation | Thermoregulation — Attr 5 | Behavioral shade / sun-basking microclimate choice | missing | No test calls this check. |
| LIFE-L006-A1 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L006 Circulation | Circulation — Attr 1 | Cardiac flow scaled by autonomic tone | missing | No test calls this check. |
| LIFE-L006-A2 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L006 Circulation | Circulation — Attr 2 | Perfusion rate bounds cortical glucose/O2 delivery | missing | No test calls this check. |
| LIFE-L006-A3 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L006 Circulation | Circulation — Attr 3 | Multi-solute blood vector (glc, FFA, AA, ketones) | missing | No test calls this check. |
| LIFE-L006-A4 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L006 Circulation | Circulation — Attr 4 | Body-plan vascular perfusion topology | missing | No test calls this check. |
| LIFE-L006-A5 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L006 Circulation | Circulation — Attr 5 | Intrinsic Ring-0 cardiac pacemaker oscillator | missing | No test calls this check. |
| LIFE-L007-A1 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L007 Respiration / gas exchange | Respiration / gas exchange — Attr 1 | Dissolved/ambient O2 resource pool | missing | No test calls this check. |
| LIFE-L007-A2 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L007 Respiration / gas exchange | Respiration / gas exchange — Attr 2 | Ring-0 respiratory CPG rhythm | missing | No test calls this check. |
| LIFE-L007-A3 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L007 Respiration / gas exchange | Respiration / gas exchange — Attr 3 | Chemoreceptive hypoxia/hypercapnia drive | missing | No test calls this check. |
| LIFE-L007-A4 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L007 Respiration / gas exchange | Respiration / gas exchange — Attr 4 | High-yield aerobic vs lactate anaerobic switch | missing | No test calls this check. |
| LIFE-L007-A5 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L007 Respiration / gas exchange | Respiration / gas exchange — Attr 5 | Coupled dome O2/CO2 gas balance | missing | No test calls this check. |
| LIFE-L008-A1 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L008 Homeostasis | Homeostasis — Attr 1 | Closed-loop glycemic set-point clamp | missing | No test calls this check. |
| LIFE-L008-A2 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L008 Homeostasis | Homeostasis — Attr 2 | Forward interoceptive glucose TTC slope | missing | No test calls this check. |
| LIFE-L008-A3 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L008 Homeostasis | Homeostasis — Attr 3 | Zero steady-state error integral clamp | missing | No test calls this check. |
| LIFE-L008-A4 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L008 Homeostasis | Homeostasis — Attr 4 | Circadian/seasonal rheostatic set-point shift | missing | No test calls this check. |
| LIFE-L008-A5 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L008 Homeostasis | Homeostasis — Attr 5 | Positive-orthant antithetic biomolecular motif | missing | No test calls this check. |
| LIFE-L009-A1 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L009 Allostasis / stress load | Allostasis / stress load — Attr 1 | HPA-like stress integrator with hysteresis | missing | No test calls this check. |
| LIFE-L009-A2 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L009 Allostasis / stress load | Allostasis / stress load — Attr 2 | Glucocorticoid catabolic mobilization | missing | No test calls this check. |
| LIFE-L009-A3 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L009 Allostasis / stress load | Allostasis / stress load — Attr 3 | Cumulative allostatic wear-and-tear state | missing | No test calls this check. |
| LIFE-L009-A4 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L009 Allostasis / stress load | Allostasis / stress load — Attr 4 | Pre-deficit anticipatory shelter/foraging | missing | No test calls this check. |
| LIFE-L009-A5 | L5_LIFE500 | I. Body economy (Areas 1–9) :: L009 Allostasis / stress load | Allostasis / stress load — Attr 5 | Parasympathetic post-threat recovery | missing | No test calls this check. |
| LIFE-L010-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L010 Injury / damage | Injury / damage — Attr 1 | Structural tissue integrity pool | missing | No test calls this check. |
| LIFE-L010-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L010 Injury / damage | Injury / damage — Attr 2 | Nociceptive afferents into visceral insula | missing | No test calls this check. |
| LIFE-L010-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L010 Injury / damage | Injury / damage — Attr 3 | World mechanical/predator hazards cause tears | missing | No test calls this check. |
| LIFE-L010-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L010 Injury / damage | Injury / damage — Attr 4 | Segment-localized soft-tissue damage | missing | No test calls this check. |
| LIFE-L010-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L010 Injury / damage | Injury / damage — Attr 5 | Traumatic lobe/appendage loss | missing | No test calls this check. |
| LIFE-L011-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L011 Repair / healing | Repair / healing — Attr 1 | Amino-acid + ATP-debited tissue synthesis | missing | No test calls this check. |
| LIFE-L011-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L011 Repair / healing | Repair / healing — Attr 2 | Targeted wound coagulation & repair | missing | No test calls this check. |
| LIFE-L011-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L011 Repair / healing | Repair / healing — Attr 3 | Fast stiff scar vs slow compliant regeneration | missing | No test calls this check. |
| LIFE-L011-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L011 Repair / healing | Repair / healing — Attr 4 | Blastema regrowth of lost soft appendage | missing | No test calls this check. |
| LIFE-L011-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L011 Repair / healing | Repair / healing — Attr 5 | Central autonomic triage of repair perfusion | missing | No test calls this check. |
| LIFE-L012-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L012 Immunity | Immunity — Attr 1 | Cytokine inflammation state | missing | No test calls this check. |
| LIFE-L012-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L012 Immunity | Immunity — Attr 2 | Stochastic world pathogen exposure | missing | No test calls this check. |
| LIFE-L012-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L012 Immunity | Immunity — Attr 3 | Adaptive sickness lethargy & anorexia | missing | No test calls this check. |
| LIFE-L012-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L012 Immunity | Immunity — Attr 4 | Transmissible dome pathogen entities | missing | No test calls this check. |
| LIFE-L012-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L012 Immunity | Immunity — Attr 5 | Faster secondary clearance via immune memory | missing | No test calls this check. |
| LIFE-L013-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L013 Pain / nociception | Pain / nociception — Attr 1 | Tissue tear/strain drives nociceptors | missing | No test calls this check. |
| LIFE-L013-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L013 Pain / nociception | Pain / nociception — Attr 2 | One-trial place/object avoidance from harm | missing | No test calls this check. |
| LIFE-L013-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L013 Pain / nociception | Pain / nociception — Attr 3 | Nociception elevates defensive fear state | missing | No test calls this check. |
| LIFE-L013-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L013 Pain / nociception | Pain / nociception — Attr 4 | Fast A-delta withdrawal vs slow C guarding | missing | No test calls this check. |
| LIFE-L013-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L013 Pain / nociception | Pain / nociception — Attr 5 | Endogenous descending analgesia under crisis | missing | No test calls this check. |
| LIFE-L014-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L014 Disease / dysregulation | Disease / dysregulation — Attr 1 | Learned-helplessness / hypo-dopaminergic lock | missing | No test calls this check. |
| LIFE-L014-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L014 Disease / dysregulation | Disease / dysregulation — Attr 2 | Runaway incentive sensitization trap | missing | No test calls this check. |
| LIFE-L014-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L014 Disease / dysregulation | Disease / dysregulation — Attr 3 | Homeostatic neuromodulator drift failure mode | missing | No test calls this check. |
| LIFE-L014-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L014 Disease / dysregulation | Disease / dysregulation — Attr 4 | Post-sensitization withdrawal deficit | missing | No test calls this check. |
| LIFE-L014-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L014 Disease / dysregulation | Disease / dysregulation — Attr 5 | Chronic organ fibrosis / insufficiency | missing | No test calls this check. |
| LIFE-L015-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L015 Ageing / senescence | Ageing / senescence — Attr 1 | Monotone biological age state | missing | No test calls this check. |
| LIFE-L015-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L015 Ageing / senescence | Ageing / senescence — Attr 2 | Cumulative oxidative/allostatic damage | missing | No test calls this check. |
| LIFE-L015-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L015 Ageing / senescence | Ageing / senescence — Attr 3 | Age-declining regeneration efficiency | missing | No test calls this check. |
| LIFE-L015-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L015 Ageing / senescence | Ageing / senescence — Attr 4 | Disposable-soma lifespan vs fecundity trade-off | missing | No test calls this check. |
| LIFE-L015-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L015 Ageing / senescence | Ageing / senescence — Attr 5 | Mitotic division-limit telomere counter | missing | No test calls this check. |
| LIFE-L016-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L016 Death | Death — Attr 1 | Lethal neuroglycopenic/ATP collapse | missing | No test calls this check. |
| LIFE-L016-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L016 Death | Death — Attr 2 | Terminal Phase-III proteolysis organ failure | missing | No test calls this check. |
| LIFE-L016-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L016 Death | Death — Attr 3 | Structured cause-of-death manifest log | missing | No test calls this check. |
| LIFE-L016-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L016 Death | Death — Attr 4 | Irreversible transition to world carcass entity | missing | No test calls this check. |
| LIFE-L016-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L016 Death | Death — Attr 5 | Lethal predation / exsanguination | missing | No test calls this check. |
| LIFE-L017-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L017 Decay / decomposition | Decay / decomposition — Attr 1 | Carcass persists spatially and mineralizes | missing | No test calls this check. |
| LIFE-L017-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L017 Decay / decomposition | Decay / decomposition — Attr 2 | Labile N/C nutrients returned to soil grid | missing | No test calls this check. |
| LIFE-L017-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L017 Decay / decomposition | Decay / decomposition — Attr 3 | Scavenger guild consumption of corpses | missing | No test calls this check. |
| LIFE-L017-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L017 Decay / decomposition | Decay / decomposition — Attr 4 | Necromone chemical avoidance/attraction plume | missing | No test calls this check. |
| LIFE-L017-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L017 Decay / decomposition | Decay / decomposition — Attr 5 | Exact FP64 body-to-detritus enthalpy handoff | missing | No test calls this check. |
| LIFE-L018-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L018 Toxicity | Toxicity — Attr 1 | Bitter/chemical oral & plume chemosense | missing | No test calls this check. |
| LIFE-L018-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L018 Toxicity | Toxicity — Attr 2 | Configurable dome toxin concentration field | missing | No test calls this check. |
| LIFE-L018-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L018 Toxicity | Toxicity — Attr 3 | ATP-debited hepatic CYP-like clearance | missing | No test calls this check. |
| LIFE-L018-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L018 Toxicity | Toxicity — Attr 4 | Low-dose hormetic enzyme upregulation | missing | No test calls this check. |
| LIFE-L018-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L018 Toxicity | Toxicity — Attr 5 | Garcia delayed conditioned taste aversion | missing | No test calls this check. |
| LIFE-L019-A1 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L019 Viability monitoring | Viability monitoring — Attr 1 | Continuous physiological distance-to-death metric | missing | No test calls this check. |
| LIFE-L019-A2 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L019 Viability monitoring | Viability monitoring — Attr 2 | Visceral margin readable by internal self-model | missing | No test calls this check. |
| LIFE-L019-A3 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L019 Viability monitoring | Viability monitoring — Attr 3 | Multi-minute trajectory forecast of fuel drop | missing | No test calls this check. |
| LIFE-L019-A4 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L019 Viability monitoring | Viability monitoring — Attr 4 | Multiplicative survival urgency gate | missing | No test calls this check. |
| LIFE-L019-A5 | L5_LIFE500 | II. Integrity, health, death (Areas 10–19) :: L019 Viability monitoring | Viability monitoring — Attr 5 | Automated viability guard in CI assays | missing | No test calls this check. |
| LIFE-L020-A1 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L020 Circadian clock | Circadian clock — Attr 1 | Light-entrained SCN phase oscillator | missing | No test calls this check. |
| LIFE-L020-A2 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L020 Circadian clock | Circadian clock — Attr 2 | Free-running rhythm abolished by SCN lesion | missing | No test calls this check. |
| LIFE-L020-A3 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L020 Circadian clock | Circadian clock — Attr 3 | Antiphase cortisol/melatonin-like endocrine wave | missing | No test calls this check. |
| LIFE-L020-A4 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L020 Circadian clock | Circadian clock — Attr 4 | Entrainment to periodic resource availability | missing | No test calls this check. |
| LIFE-L020-A5 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L020 Circadian clock | Circadian clock — Attr 5 | Photoperiodic seasonal rheostasis | missing | No test calls this check. |
| LIFE-L021-A1 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L021 Sleep | Sleep — Attr 1 | Two-process adenosine S × circadian C drive | missing | No test calls this check. |
| LIFE-L021-A2 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L021 Sleep | Sleep — Attr 2 | High tonic NE delays sleep flip-flop | missing | No test calls this check. |
| LIFE-L021-A3 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L021 Sleep | Sleep — Attr 3 | Thalamic sensory elevation threshold in sleep | missing | No test calls this check. |
| LIFE-L021-A4 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L021 Sleep | Sleep — Attr 4 | Cumulative performance degradation under sleep debt | missing | No test calls this check. |
| LIFE-L021-A5 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L021 Sleep | Sleep — Attr 5 | Bistable wake / NREM / REM flip-flop | missing | No test calls this check. |
| LIFE-L022-A1 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L022 Dreaming | Dreaming — Attr 1 | Prioritized NREM sharp-wave episode replay | missing | No test calls this check. |
| LIFE-L022-A2 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L022 Dreaming | Dreaming — Attr 2 | REM generative rollouts tagged with epistemic uncertainty | missing | No test calls this check. |
| LIFE-L022-A3 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L022 Dreaming | Dreaming — Attr 3 | Quiet-wake planning/consolidation ripples | missing | No test calls this check. |
| LIFE-L022-A4 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L022 Dreaming | Dreaming — Attr 4 | Threat-weighted post-trauma replay bias | missing | No test calls this check. |
| LIFE-L022-A5 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L022 Dreaming | Dreaming — Attr 5 | Replay trajectory inspectable in Tab 08 | missing | No test calls this check. |
| LIFE-L023-A1 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L023 Synaptic downscaling | Synaptic downscaling — Attr 1 | Size-scaled pruning of low-salience wires | missing | No test calls this check. |
| LIFE-L023-A2 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L023 Synaptic downscaling | Synaptic downscaling — Attr 2 | Waking activity-dependent re-sprouting | missing | No test calls this check. |
| LIFE-L023-A3 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L023 Synaptic downscaling | Synaptic downscaling — Attr 3 | Multiplicative NREM SHY renormalization | missing | No test calls this check. |
| LIFE-L023-A4 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L023 Synaptic downscaling | Synaptic downscaling — Attr 4 | Complement-like microglial tag stripping | missing | No test calls this check. |
| LIFE-L023-A5 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L023 Synaptic downscaling | Synaptic downscaling — Attr 5 | NREM clearance of accumulated metabolic byproducts | missing | No test calls this check. |
| LIFE-L024-A1 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L024 Ultradian / interval timing | Ultradian / interval timing — Attr 1 | Multi-scale oscillator bank on sensory bus | missing | No test calls this check. |
| LIFE-L024-A2 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L024 Ultradian / interval timing | Ultradian / interval timing — Attr 2 | Learnable interval peak-timing expectation | missing | No test calls this check. |
| LIFE-L024-A3 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L024 Ultradian / interval timing | Ultradian / interval timing — Attr 3 | Input-modulated liquid time constants τ(x) | missing | No test calls this check. |
| LIFE-L024-A4 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L024 Ultradian / interval timing | Ultradian / interval timing — Attr 4 | Replayable `.sensorlog` timing-regime cue (0 host wall-clock leak) | missing | No test calls this check. |
| LIFE-L024-A5 | L5_LIFE500 | III. Sleep and rhythms (Areas 20–24) :: L024 Ultradian / interval timing | Ultradian / interval timing — Attr 5 | Pre-feeding anticipatory activity ramp | missing | No test calls this check. |
| LIFE-L025-A1 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L025 Body schema | Body schema — Attr 1 | Actuated soft limb with motor efference copy | missing | No test calls this check. |
| LIFE-L025-A2 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L025 Body schema | Body schema — Attr 2 | Learned posture-to-contact forward Jacobian | missing | No test calls this check. |
| LIFE-L025-A3 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L025 Body schema | Body schema — Attr 3 | Rapid motor adaptation after lobe loss/growth | missing | No test calls this check. |
| LIFE-L025-A4 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L025 Body schema | Body schema — Attr 4 | 3D volumetric / multi-chamber bauplan | missing | No test calls this check. |
| LIFE-L025-A5 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L025 Body schema | Body schema — Attr 5 | Compressed latent proprioceptive body map | missing | No test calls this check. |
| LIFE-L026-A1 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L026 Locomotion | Locomotion — Attr 1 | Directed patch-to-patch spatial traversal | missing | No test calls this check. |
| LIFE-L026-A2 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L026 Locomotion | Locomotion — Attr 2 | Segmental phase-coupled CPG oscillators | missing | No test calls this check. |
| LIFE-L026-A3 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L026 Locomotion | Locomotion — Attr 3 | Speed-dependent gait phase transition | missing | No test calls this check. |
| LIFE-L026-A4 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L026 Locomotion | Locomotion — Attr 4 | Exact mechanical work + heat debited from ATP | missing | No test calls this check. |
| LIFE-L026-A5 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L026 Locomotion | Locomotion — Attr 5 | Slope, viscosity & deformable-substrate coupling | missing | No test calls this check. |
| LIFE-L027-A1 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L027 Peripheral limb ganglia | Peripheral limb ganglia — Attr 1 | Per-segment/lobe autonomous int4 CfC ganglion | missing | No test calls this check. |
| LIFE-L027-A2 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L027 Peripheral limb ganglia | Peripheral limb ganglia — Attr 2 | Zero-brain local stretch/nociceptive withdrawal | missing | No test calls this check. |
| LIFE-L027-A3 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L027 Peripheral limb ganglia | Peripheral limb ganglia — Attr 3 | Descending central command × local reflex fusion | missing | No test calls this check. |
| LIFE-L027-A4 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L027 Peripheral limb ganglia | Peripheral limb ganglia — Attr 4 | Local peripheral trace adaptation | missing | No test calls this check. |
| LIFE-L027-A5 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L027 Peripheral limb ganglia | Peripheral limb ganglia — Attr 5 | Distributed segment strain & contact sensors | missing | No test calls this check. |
| LIFE-L028-A1 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L028 Manipulation / appendages | Manipulation / appendages — Attr 1 | Deformable hydrostatic tentacle / gripper lobe | missing | No test calls this check. |
| LIFE-L028-A2 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L028 Manipulation / appendages | Manipulation / appendages — Attr 2 | Online compensation for external shear loads | missing | No test calls this check. |
| LIFE-L028-A3 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L028 Manipulation / appendages | Manipulation / appendages — Attr 3 | Conformable friction grasp & object transport | missing | No test calls this check. |
| LIFE-L028-A4 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L028 Manipulation / appendages | Manipulation / appendages — Attr 4 | Stone/barrier displacement to unlock food caches | missing | No test calls this check. |
| LIFE-L028-A5 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L028 Manipulation / appendages | Manipulation / appendages — Attr 5 | 100% original non-copied appendage geometry | missing | No test calls this check. |
| LIFE-L029-A1 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L029 Eyes / active vision | Eyes / active vision — Attr 1 | Agent-perspective ray/retina field sampling | missing | No test calls this check. |
| LIFE-L029-A2 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L029 Eyes / active vision | Eyes / active vision — Attr 2 | Contrast & looming-motion edge channels | missing | No test calls this check. |
| LIFE-L029-A3 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L029 Eyes / active vision | Eyes / active vision — Attr 3 | Original non-anthropomorphic log-polar / multi-eye array | missing | No test calls this check. |
| LIFE-L029-A4 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L029 Eyes / active vision | Eyes / active vision — Attr 4 | Active saccadic & motion-parallax peering | missing | No test calls this check. |
| LIFE-L029-A5 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L029 Eyes / active vision | Eyes / active vision — Attr 5 | Ambient irradiance & photoperiod transduction | missing | No test calls this check. |
| LIFE-L030-A1 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L030 Morphing / variable geometry | Morphing / variable geometry — Attr 1 | Dynamic hydrostatic aspect-ratio state | missing | No test calls this check. |
| LIFE-L030-A2 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L030 Morphing / variable geometry | Morphing / variable geometry — Attr 2 | Defensive inflation / posture expansion | missing | No test calls this check. |
| LIFE-L030-A3 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L030 Morphing / variable geometry | Morphing / variable geometry — Attr 3 | Aperture compression through narrow crevices | missing | No test calls this check. |
| LIFE-L030-A4 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L030 Morphing / variable geometry | Morphing / variable geometry — Attr 4 | Slow morphology-as-inference stiffness remodeling | missing | No test calls this check. |
| LIFE-L030-A5 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L030 Morphing / variable geometry | Morphing / variable geometry — Attr 5 | ATP + pressure-work cost booked per morph | missing | No test calls this check. |
| LIFE-L031-A1 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L031 Camouflage & signaling skin | Camouflage & signaling skin — Attr 1 | Controllable surface pigment/pattern vector | missing | No test calls this check. |
| LIFE-L031-A2 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L031 Camouflage & signaling skin | Camouflage & signaling skin — Attr 2 | Batesian/social pattern matching | missing | No test calls this check. |
| LIFE-L031-A3 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L031 Camouflage & signaling skin | Camouflage & signaling skin — Attr 3 | Adaptive substrate luminance/spatial-frequency crypsis | missing | No test calls this check. |
| LIFE-L031-A4 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L031 Camouflage & signaling skin | Camouflage & signaling skin — Attr 4 | Cost-constrained deceptive display dynamics | missing | No test calls this check. |
| LIFE-L031-A5 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L031 Camouflage & signaling skin | Camouflage & signaling skin — Attr 5 | Reinforcement-tuned crypsis vs courtship switch | missing | No test calls this check. |
| LIFE-L032-A1 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L032 Ontogenetic growth | Ontogenetic growth — Attr 1 | Connectome grown from compact GRN/CPPN genome | missing | No test calls this check. |
| LIFE-L032-A2 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L032 Ontogenetic growth | Ontogenetic growth — Attr 2 | Nutrient-funded somatic mass accretion | missing | No test calls this check. |
| LIFE-L032-A3 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L032 Ontogenetic growth | Ontogenetic growth — Attr 3 | Discrete developmental stage transitions | missing | No test calls this check. |
| LIFE-L032-A4 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L032 Ontogenetic growth | Ontogenetic growth — Attr 4 | Kleiber M^0.75 metabolic allometry | missing | No test calls this check. |
| LIFE-L032-A5 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L032 Ontogenetic growth | Ontogenetic growth — Attr 5 | Growth arrest under caloric scarcity | missing | No test calls this check. |
| LIFE-L033-A1 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L033 Continuum skin / boundary | Continuum skin / boundary — Attr 1 | Distributed surface contact pressure sheet | missing | No test calls this check. |
| LIFE-L033-A2 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L033 Continuum skin / boundary | Continuum skin / boundary — Attr 2 | Affiliative conspecific contact transduction | missing | No test calls this check. |
| LIFE-L033-A3 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L033 Continuum skin / boundary | Continuum skin / boundary — Attr 3 | Dynamic chromatophore array | missing | No test calls this check. |
| LIFE-L033-A4 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L033 Continuum skin / boundary | Continuum skin / boundary — Attr 4 | Mucosal/cuticle pathogen & toxin barrier | missing | No test calls this check. |
| LIFE-L033-A5 | L5_LIFE500 | IV. Body plan, motion, morphology (Areas 25–33) :: L033 Continuum skin / boundary | Continuum skin / boundary — Attr 5 | Surface conductive heat-flux sensing | missing | No test calls this check. |
| LIFE-L034-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L034 Unified sensory bus | Unified sensory bus — Attr 1 | Typed multi-modality SoA channel arena | missing | No test calls this check. |
| LIFE-L034-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L034 Unified sensory bus | Unified sensory bus — Attr 2 | 2% sparse random projection whitening | missing | No test calls this check. |
| LIFE-L034-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L034 Unified sensory bus | Unified sensory bus — Attr 3 | Top-down predictive residual encoding | missing | No test calls this check. |
| LIFE-L034-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L034 Unified sensory bus | Unified sensory bus — Attr 4 | Precision-weighted cross-modal fusion | missing | No test calls this check. |
| LIFE-L034-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L034 Unified sensory bus | Unified sensory bus — Attr 5 | Heritable modality allocation & ray budget | missing | No test calls this check. |
| LIFE-L035-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L035 Interoception | Interoception — Attr 1 | Dedicated visceral state vector on bus | missing | No test calls this check. |
| LIFE-L035-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L035 Interoception | Interoception — Attr 2 | Insular homeostatic error integration | missing | No test calls this check. |
| LIFE-L035-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L035 Interoception | Interoception — Attr 3 | Vagal/humoral afferent signaling | missing | No test calls this check. |
| LIFE-L035-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L035 Interoception | Interoception — Attr 4 | Hidden-state trajectory-curvature caution signal | missing | No test calls this check. |
| LIFE-L035-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L035 Interoception | Interoception — Attr 5 | Learned visceral forecast precision | missing | No test calls this check. |
| LIFE-L036-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L036 Chemosense / olfaction | Chemosense / olfaction — Attr 1 | Advected-diffused food plume gradients | missing | No test calls this check. |
| LIFE-L036-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L036 Chemosense / olfaction | Chemosense / olfaction — Attr 2 | Volatile conspecific pheromone field | missing | No test calls this check. |
| LIFE-L036-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L036 Chemosense / olfaction | Chemosense / olfaction — Attr 3 | Persistent stigmergic substrate scent marks | missing | No test calls this check. |
| LIFE-L036-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L036 Chemosense / olfaction | Chemosense / olfaction — Attr 4 | Combinatorial receptor tuning bank | missing | No test calls this check. |
| LIFE-L036-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L036 Chemosense / olfaction | Chemosense / olfaction — Attr 5 | Oral nutritive vs bitter-toxin gustation | missing | No test calls this check. |
| LIFE-L037-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L037 Audition & vibrations | Audition & vibrations — Attr 1 | Distance-attenuated dome acoustic wavefield | missing | No test calls this check. |
| LIFE-L037-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L037 Audition & vibrations | Audition & vibrations — Attr 2 | Log-spaced cochlear spectral filterbank | missing | No test calls this check. |
| LIFE-L037-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L037 Audition & vibrations | Audition & vibrations — Attr 3 | Conspecific call detection & decoding | missing | No test calls this check. |
| LIFE-L037-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L037 Audition & vibrations | Audition & vibrations — Attr 4 | Proprioceptive feedback of own acoustic emission | missing | No test calls this check. |
| LIFE-L037-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L037 Audition & vibrations | Audition & vibrations — Attr 5 | Binaural / phase-lag azimuth localization | missing | No test calls this check. |
| LIFE-L038-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L038 Touch & proprioception | Touch & proprioception — Attr 1 | Agent-agent compliant contact force | missing | No test calls this check. |
| LIFE-L038-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L038 Touch & proprioception | Touch & proprioception — Attr 2 | Segmental curvature & chamber-extension angles | missing | No test calls this check. |
| LIFE-L038-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L038 Touch & proprioception | Touch & proprioception — Attr 3 | Efference-subtracted active touch residual | missing | No test calls this check. |
| LIFE-L038-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L038 Touch & proprioception | Touch & proprioception — Attr 4 | Continuous surface normal/shear stress sheet | missing | No test calls this check. |
| LIFE-L038-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L038 Touch & proprioception | Touch & proprioception — Attr 5 | Substrate Rayleigh-like vibration pickup | missing | No test calls this check. |
| LIFE-L039-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L039 Electro- & magnetoreception | Electro- & magnetoreception — Attr 1 | Global dipole compass vector field | missing | No test calls this check. |
| LIFE-L039-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L039 Electro- & magnetoreception | Electro- & magnetoreception — Attr 2 | Hazard / thermal-vent electric gradient | missing | No test calls this check. |
| LIFE-L039-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L039 Electro- & magnetoreception | Electro- & magnetoreception — Attr 3 | Short-range peer bioelectric dipole sensing | missing | No test calls this check. |
| LIFE-L039-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L039 Electro- & magnetoreception | Electro- & magnetoreception — Attr 4 | ATP-debited active electrolocation pulses | missing | No test calls this check. |
| LIFE-L039-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L039 Electro- & magnetoreception | Electro- & magnetoreception — Attr 5 | Plastic spatial orientation to field reversals | missing | No test calls this check. |
| LIFE-L040-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L040 Quantum-inspired internal sense | Quantum-inspired internal sense — Attr 1 | Born-rule readout from Q≤10 internal register | missing | No test calls this check. |
| LIFE-L040-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L040 Quantum-inspired internal sense | Quantum-inspired internal sense — Attr 2 | Fubini-Study state-change sensitivity | missing | No test calls this check. |
| LIFE-L040-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L040 Quantum-inspired internal sense | Quantum-inspired internal sense — Attr 3 | Neuromodulator-steered unitary rotation gates | missing | No test calls this check. |
| LIFE-L040-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L040 Quantum-inspired internal sense | Quantum-inspired internal sense — Attr 4 | Deterministic statevector backend (no 1<<32 bug) | missing | No test calls this check. |
| LIFE-L040-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L040 Quantum-inspired internal sense | Quantum-inspired internal sense — Attr 5 | Demonstrated lift OR parity disclosure vs equal-param classical control | missing | No test calls this check. |
| LIFE-L041-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L041 Replayable substrate transducers | Replayable substrate transducers — Attr 1 | Immutable `.sensorlog` recorded transducer tap | missing | No test calls this check. |
| LIFE-L041-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L041 Replayable substrate transducers | Replayable substrate transducers — Attr 2 | Practice-only sandboxed live IMU/mic/cam stream | missing | No test calls this check. |
| LIFE-L041-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L041 Replayable substrate transducers | Replayable substrate transducers — Attr 3 | Simulated step-budget load cue (replay-locked) | missing | No test calls this check. |
| LIFE-L041-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L041 Replayable substrate transducers | Replayable substrate transducers — Attr 4 | In-world physics regime dial sensors | missing | No test calls this check. |
| LIFE-L041-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L041 Replayable substrate transducers | Replayable substrate transducers — Attr 5 | Mandatory temporal-shuffle causal control | missing | No test calls this check. |
| LIFE-L042-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L042 Long-range attenuated field sense | Long-range attenuated field sense — Attr 1 | Inverse-square attenuated distant patch wavefield | missing | No test calls this check. |
| LIFE-L042-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L042 Long-range attenuated field sense | Long-range attenuated field sense — Attr 2 | High noise floor + explicit ATP/tick receptor cost | missing | No test calls this check. |
| LIFE-L042-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L042 Long-range attenuated field sense | Long-range attenuated field sense — Attr 3 | Learned spatial integration over noisy samples | missing | No test calls this check. |
| LIFE-L042-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L042 Long-range attenuated field sense | Long-range attenuated field sense — Attr 4 | Strict Shannon channel capacity ceiling | missing | No test calls this check. |
| LIFE-L042-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L042 Long-range attenuated field sense | Long-range attenuated field sense — Attr 5 | Drops to chance under stream shuffle (0 oracle cheat) | missing | No test calls this check. |
| LIFE-L043-A1 | L5_LIFE500 | V. Senses (Areas 34–43) :: L043 Bioelectric / acoustic social link | Bioelectric / acoustic social link — Attr 1 | Short-range physical broadcast field between peers | missing | No test calls this check. |
| LIFE-L043-A2 | L5_LIFE500 | V. Senses (Areas 34–43) :: L043 Bioelectric / acoustic social link | Bioelectric / acoustic social link — Attr 2 | Affective arousal coupling across field | missing | No test calls this check. |
| LIFE-L043-A3 | L5_LIFE500 | V. Senses (Areas 34–43) :: L043 Bioelectric / acoustic social link | Bioelectric / acoustic social link — Attr 3 | Phase-locked collective rhythm entrainment | missing | No test calls this check. |
| LIFE-L043-A4 | L5_LIFE500 | V. Senses (Areas 34–43) :: L043 Bioelectric / acoustic social link | Bioelectric / acoustic social link — Attr 4 | Emergent learned codebook (0 hardcoded symbols) | missing | No test calls this check. |
| LIFE-L043-A5 | L5_LIFE500 | V. Senses (Areas 34–43) :: L043 Bioelectric / acoustic social link | Bioelectric / acoustic social link — Attr 5 | Sender ATP debit proportional to broadcast power | missing | No test calls this check. |
| LIFE-L044-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L044 Spiking cortical sheet | Spiking cortical sheet — Attr 1 | Balanced E/I LIF/AdEx/sLTC sheet | missing | No test calls this check. |
| LIFE-L044-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L044 Spiking cortical sheet | Spiking cortical sheet — Attr 2 | Causal 3-factor spike-timing plasticity | missing | No test calls this check. |
| LIFE-L044-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L044 Spiking cortical sheet | Spiking cortical sheet — Attr 3 | Slow NMDA-like plateau voltage persistence | missing | No test calls this check. |
| LIFE-L044-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L044 Spiking cortical sheet | Spiking cortical sheet — Attr 4 | Topographic thalamocortical projection | missing | No test calls this check. |
| LIFE-L044-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L044 Spiking cortical sheet | Spiking cortical sheet — Attr 5 | Tiled CSR scaling to 50K–100K units (Tier D/W) | missing | No test calls this check. |
| LIFE-L045-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L045 Thalamic gating hub | Thalamic gating hub — Attr 1 | Arousal/sleep-stage sensory gate | missing | No test calls this check. |
| LIFE-L045-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L045 Thalamic gating hub | Thalamic gating hub — Attr 2 | Top-down attentional gain spotlight | missing | No test calls this check. |
| LIFE-L045-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L045 Thalamic gating hub | Thalamic gating hub — Attr 3 | Corticothalamic feedback loop | missing | No test calls this check. |
| LIFE-L045-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L045 Thalamic gating hub | Thalamic gating hub — Attr 4 | Pulvinar-like predictive precision routing | missing | No test calls this check. |
| LIFE-L045-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L045 Thalamic gating hub | Thalamic gating hub — Attr 5 | Salience-triggered burst wakeup | missing | No test calls this check. |
| LIFE-L046-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L046 Basal-ganglia action gate | Basal-ganglia action gate — Attr 1 | Striatal D1-Go / D2-NoGo race competition | missing | No test calls this check. |
| LIFE-L046-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L046 Basal-ganglia action gate | Basal-ganglia action gate — Attr 2 | DA-modulated 3-factor action value update | missing | No test calls this check. |
| LIFE-L046-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L046 Basal-ganglia action gate | Basal-ganglia action gate — Attr 3 | Phasic RPE burst / dip signaling | missing | No test calls this check. |
| LIFE-L046-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L046 Basal-ganglia action gate | Basal-ganglia action gate — Attr 4 | Hyperdirect STN-like pre-motor pause/veto | missing | No test calls this check. |
| LIFE-L046-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L046 Basal-ganglia action gate | Basal-ganglia action gate — Attr 5 | Multi-specialist motor bid arbitration | missing | No test calls this check. |
| LIFE-L047-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L047 Hippocampal episodic system | Hippocampal episodic system — Attr 1 | Localized spatial place-bump units | missing | No test calls this check. |
| LIFE-L047-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L047 Hippocampal episodic system | Hippocampal episodic system — Attr 2 | Prioritized NREM trajectory replay | missing | No test calls this check. |
| LIFE-L047-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L047 Hippocampal episodic system | Hippocampal episodic system — Attr 3 | Toroidal hex-grid path integration | missing | No test calls this check. |
| LIFE-L047-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L047 Hippocampal episodic system | Hippocampal episodic system — Attr 4 | Theta-ordered sequence ring buffer | missing | No test calls this check. |
| LIFE-L047-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L047 Hippocampal episodic system | Hippocampal episodic system — Attr 5 | One-shot BTSP plateau episode writing | missing | No test calls this check. |
| LIFE-L048-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L048 7-Channel neuromodulation | 7-Channel neuromodulation — Attr 1 | Precursor-backed DA, 5-HT, NE, ACh, Glu, GABA, eCB | missing | No test calls this check. |
| LIFE-L048-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L048 7-Channel neuromodulation | 7-Channel neuromodulation — Attr 2 | Phasic NE modulates workspace ignition gain | missing | No test calls this check. |
| LIFE-L048-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L048 7-Channel neuromodulation | 7-Channel neuromodulation — Attr 3 | ACh/NE expected vs unexpected uncertainty split | missing | No test calls this check. |
| LIFE-L048-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L048 7-Channel neuromodulation | 7-Channel neuromodulation — Attr 4 | Slow neuropeptide affective volume bus | missing | No test calls this check. |
| LIFE-L048-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L048 7-Channel neuromodulation | 7-Channel neuromodulation — Attr 5 | Oxytocin-like kin/affiliative gain modulator | missing | No test calls this check. |
| LIFE-L049-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L049 Biophysical cell diversity | Biophysical cell diversity — Attr 1 | Dale's-law excitatory & inhibitory classes | missing | No test calls this check. |
| LIFE-L049-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L049 Biophysical cell diversity | Biophysical cell diversity — Attr 2 | Intrinsic enteric ganglion units | missing | No test calls this check. |
| LIFE-L049-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L049 Biophysical cell diversity | Biophysical cell diversity — Attr 3 | Opponent sympathetic vs parasympathetic drives | missing | No test calls this check. |
| LIFE-L049-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L049 Biophysical cell diversity | Biophysical cell diversity — Attr 4 | Fast myelinated vs slow unmyelinated delays | missing | No test calls this check. |
| LIFE-L049-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L049 Biophysical cell diversity | Biophysical cell diversity — Attr 5 | Resistive gap-junction electrical syncytia | missing | No test calls this check. |
| LIFE-L050-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L050 Glial-vascular support | Glial-vascular support — Attr 1 | Tripartite astrocyte Ca2+ LTP gate | missing | No test calls this check. |
| LIFE-L050-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L050 Glial-vascular support | Glial-vascular support — Attr 2 | Slow glial working-memory persistence | missing | No test calls this check. |
| LIFE-L050-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L050 Glial-vascular support | Glial-vascular support — Attr 3 | Glycogen-lactate burst shuttle | missing | No test calls this check. |
| LIFE-L050-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L050 Glial-vascular support | Glial-vascular support — Attr 4 | Size-scaled microglial NREM pruning | missing | No test calls this check. |
| LIFE-L050-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L050 Glial-vascular support | Glial-vascular support — Attr 5 | Activity-tuned axonal delay plasticity | missing | No test calls this check. |
| LIFE-L051-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L051 Multi-timescale plasticity | Multi-timescale plasticity — Attr 1 | Reward/novelty-gated 3-factor STDP | missing | No test calls this check. |
| LIFE-L051-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L051 Multi-timescale plasticity | Multi-timescale plasticity — Attr 2 | Surprise-modulated meta-learning rate | missing | No test calls this check. |
| LIFE-L051-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L051 Multi-timescale plasticity | Multi-timescale plasticity — Attr 3 | Bounded sparse eligibility ring (`≤5%` syn) | missing | No test calls this check. |
| LIFE-L051-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L051 Multi-timescale plasticity | Multi-timescale plasticity — Attr 4 | Heritable regional ABCD plasticity parameters | missing | No test calls this check. |
| LIFE-L051-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L051 Multi-timescale plasticity | Multi-timescale plasticity — Attr 5 | Fusi cascade consolidation against forgetting | missing | No test calls this check. |
| LIFE-L052-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L052 Multi-tier brain scaling | Multi-tier brain scaling — Attr 1 | Live byte & syn-events/s profiler in Tab 19 | missing | No test calls this check. |
| LIFE-L052-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L052 Multi-tier brain scaling | Multi-tier brain scaling — Attr 2 | Batched Tier-2 WebGPU/CUDA population kernels | missing | No test calls this check. |
| LIFE-L052-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L052 Multi-tier brain scaling | Multi-tier brain scaling — Attr 3 | 2% SDR expansion into packed CSR blocks | missing | No test calls this check. |
| LIFE-L052-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L052 Multi-tier brain scaling | Multi-tier brain scaling — Attr 4 | Nested brains-in-brains S2S hierarchy | missing | No test calls this check. |
| LIFE-L052-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L052 Multi-tier brain scaling | Multi-tier brain scaling — Attr 5 | Validated scaling path to 10^8 focal synapses (Tier W) | missing | No test calls this check. |
| LIFE-L053-A1 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L053 Decentralized ganglia | Decentralized ganglia — Attr 1 | Autonomous digestive enteric ring | missing | No test calls this check. |
| LIFE-L053-A2 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L053 Decentralized ganglia | Decentralized ganglia — Attr 2 | Segmental soft-limb reflex cords | missing | No test calls this check. |
| LIFE-L053-A3 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L053 Decentralized ganglia | Decentralized ganglia — Attr 3 | Dual-hemisphere callosal consensus | missing | No test calls this check. |
| LIFE-L053-A4 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L053 Decentralized ganglia | Decentralized ganglia — Attr 4 | Parallel reference-frame column voting | missing | No test calls this check. |
| LIFE-L053-A5 | L5_LIFE500 | VI. Nervous system (Areas 44–53) :: L053 Decentralized ganglia | Decentralized ganglia — Attr 5 | Intrinsic cardiac & respiratory Ring-0 pacemakers | missing | No test calls this check. |
| LIFE-L054-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L054 Generative world model | Generative world model — Attr 1 | One-step multi-modal sensory forecast | missing | No test calls this check. |
| LIFE-L054-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L054 Generative world model | Generative world model — Attr 2 | Bus residual predictive coding | missing | No test calls this check. |
| LIFE-L054-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L054 Generative world model | Generative world model — Attr 3 | Unified visceral + exteroceptive latent RSSM/JEPA | missing | No test calls this check. |
| LIFE-L054-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L054 Generative world model | Generative world model — Attr 4 | Multi-layer hierarchical error passing | missing | No test calls this check. |
| LIFE-L054-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L054 Generative world model | Generative world model — Attr 5 | Compositional VSA latent transitions | missing | No test calls this check. |
| LIFE-L055-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L055 Global workspace | Global workspace — Attr 1 | Nonlinear competitive ignition threshold | missing | No test calls this check. |
| LIFE-L055-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L055 Global workspace | Global workspace — Attr 2 | Down-tree broadcast writing to episodic memory | missing | No test calls this check. |
| LIFE-L055-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L055 Global workspace | Global workspace — Attr 3 | Explicit metabolic ATP cost per ignition burst | missing | No test calls this check. |
| LIFE-L055-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L055 Global workspace | Global workspace — Attr 4 | High-dimensional non-ignited echo reservoir | missing | No test calls this check. |
| LIFE-L055-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L055 Global workspace | Global workspace — Attr 5 | Sustained recurrent workspace buffer (`K_ws` slots) | missing | No test calls this check. |
| LIFE-L056-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L056 Selective attention | Selective attention — Attr 1 | Goal- & drive-modulated top-down gain | missing | No test calls this check. |
| LIFE-L056-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L056 Selective attention | Selective attention — Attr 2 | Precision-weighted sensory selection | missing | No test calls this check. |
| LIFE-L056-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L056 Selective attention | Selective attention — Attr 3 | Learned endogenous Attention Schema (`AST-1`) | missing | No test calls this check. |
| LIFE-L056-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L056 Selective attention | Selective attention — Attr 4 | Bottom-up looming/surprise breakthrough | missing | No test calls this check. |
| LIFE-L056-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L056 Selective attention | Selective attention — Attr 5 | Covert internal spotlight shift vs overt gaze saccade | missing | No test calls this check. |
| LIFE-L057-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L057 Metacognition | Metacognition — Attr 1 | Second-order reliability monitor (`HOT-2`) | missing | No test calls this check. |
| LIFE-L057-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L057 Metacognition | Metacognition — Attr 2 | Trajectory-divergence / ensemble uncertainty | missing | No test calls this check. |
| LIFE-L057-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L057 Metacognition | Metacognition — Attr 3 | Adaptive trap opt-out & information-seeking scan | missing | No test calls this check. |
| LIFE-L057-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L057 Metacognition | Metacognition — Attr 4 | Sensory precision propagated to decision confidence | missing | No test calls this check. |
| LIFE-L057-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L057 Metacognition | Metacognition — Attr 5 | Well-calibrated Brier / ECE confidence readouts | missing | No test calls this check. |
| LIFE-L058-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L058 Decision & policy search | Decision & policy search — Attr 1 | Pragmatic value + urgency-gated epistemic bonus | missing | No test calls this check. |
| LIFE-L058-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L058 Decision & policy search | Decision & policy search — Attr 2 | Langevin / ensemble posterior policy sampling | missing | No test calls this check. |
| LIFE-L058-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L058 Decision & policy search | Decision & policy search — Attr 3 | Keyed Philox / recorded QRNG exploration | missing | No test calls this check. |
| LIFE-L058-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L058 Decision & policy search | Decision & policy search — Attr 4 | Multi-step expected-free-energy rollout | missing | No test calls this check. |
| LIFE-L058-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L058 Decision & policy search | Decision & policy search — Attr 5 | State-dependent metabolic risk aversion | missing | No test calls this check. |
| LIFE-L059-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L059 Curiosity & exploration | Curiosity & exploration — Attr 1 | Prediction-error / novelty intrinsic drive | missing | No test calls this check. |
| LIFE-L059-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L059 Curiosity & exploration | Curiosity & exploration — Attr 2 | Multiplicative fuel-margin safety gate (`CNF-01`) | missing | No test calls this check. |
| LIFE-L059-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L059 Curiosity & exploration | Curiosity & exploration — Attr 3 | Truncated Lévy-walk sparse search | missing | No test calls this check. |
| LIFE-L059-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L059 Curiosity & exploration | Curiosity & exploration — Attr 4 | Deterministic chaotic-itinerancy mode switching | missing | No test calls this check. |
| LIFE-L059-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L059 Curiosity & exploration | Curiosity & exploration — Attr 5 | Expected information-gain eye/antenna scanning | missing | No test calls this check. |
| LIFE-L060-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L060 Embodied self-model | Embodied self-model — Attr 1 | Persistent recurrent visceral-postural self latent | missing | No test calls this check. |
| LIFE-L060-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L060 Embodied self-model | Embodied self-model — Attr 2 | Forward prediction of own metabolic & motor trajectory | missing | No test calls this check. |
| LIFE-L060-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L060 Embodied self-model | Embodied self-model — Attr 3 | Preventive risk avoidance from forecasted harm | missing | No test calls this check. |
| LIFE-L060-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L060 Embodied self-model | Embodied self-model — Attr 4 | Efference-copy self vs conspecific distinction | missing | No test calls this check. |
| LIFE-L060-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L060 Embodied self-model | Embodied self-model — Attr 5 | Autobiographical episode continuity across days | missing | No test calls this check. |
| LIFE-L061-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L061 In-world regime inference | In-world regime inference — Attr 1 | Latent context detection of dome physics switches | missing | No test calls this check. |
| LIFE-L061-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L061 In-world regime inference | In-world regime inference — Attr 2 | Suppresses destructive weight churn on unlearnable noise | missing | No test calls this check. |
| LIFE-L061-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L061 In-world regime inference | In-world regime inference — Attr 3 | Discovers legal rate-limited physical world levers | missing | No test calls this check. |
| LIFE-L061-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L061 In-world regime inference | In-world regime inference — Attr 4 | 100% sandboxed within dome API (0 host escape) | missing | No test calls this check. |
| LIFE-L061-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L061 In-world regime inference | In-world regime inference — Attr 5 | Causal clustering of hidden environmental regimes | missing | No test calls this check. |
| LIFE-L062-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L062 Latent state geometry | Latent state geometry — Attr 1 | Intrinsic curvature of neural state trajectories | missing | No test calls this check. |
| LIFE-L062-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L062 Latent state geometry | Latent state geometry — Attr 2 | Curvature coupled into interoceptive caution channel | missing | No test calls this check. |
| LIFE-L062-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L062 Latent state geometry | Latent state geometry — Attr 3 | Learned danger-weighted Riemannian metric | missing | No test calls this check. |
| LIFE-L062-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L062 Latent state geometry | Latent state geometry — Attr 4 | Geodesic divergence warning near chaotic saddles | missing | No test calls this check. |
| LIFE-L062-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L062 Latent state geometry | Latent state geometry — Attr 5 | Optional Fubini-Study metric control comparison | missing | No test calls this check. |
| LIFE-L063-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L063 Imagination & recombination | Imagination & recombination — Attr 1 | Offline REM counterfactual episode synthesis | missing | No test calls this check. |
| LIFE-L063-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L063 Imagination & recombination | Imagination & recombination — Attr 2 | Generator-critic novel action screening (`F1`) | missing | No test calls this check. |
| LIFE-L063-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L063 Imagination & recombination | Imagination & recombination — Attr 3 | Pre-action latent trajectory simulation | missing | No test calls this check. |
| LIFE-L063-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L063 Imagination & recombination | Imagination & recombination — Attr 4 | Zero-shot compositional policy recombination | missing | No test calls this check. |
| LIFE-L063-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L063 Imagination & recombination | Imagination & recombination — Attr 5 | Surplus-energy juvenile locomotor/object play | missing | No test calls this check. |
| LIFE-L064-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L064 Associative learning | Associative learning — Attr 1 | Patch caloric/toxin value conditioning | missing | No test calls this check. |
| LIFE-L064-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L064 Associative learning | Associative learning — Attr 2 | Elemental + configural (`AB-`) cue learning | missing | No test calls this check. |
| LIFE-L064-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L064 Associative learning | Associative learning — Attr 3 | Multi-second silent-gap trace conditioning | missing | No test calls this check. |
| LIFE-L064-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L064 Associative learning | Associative learning — Attr 4 | Second-order cue-to-cue value propagation | missing | No test calls this check. |
| LIFE-L064-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L064 Associative learning | Associative learning — Attr 5 | Role-filler compositional generalization | missing | No test calls this check. |
| LIFE-L065-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L065 Working memory | Working memory — Attr 1 | Persistent recurrent / NMDA-like maintenance | missing | No test calls this check. |
| LIFE-L065-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L065 Working memory | Working memory — Attr 2 | Input-gated liquid / SSM slow time constants | missing | No test calls this check. |
| LIFE-L065-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L065 Working memory | Working memory — Attr 3 | 4–7 slot theta-gamma phase buffer | missing | No test calls this check. |
| LIFE-L065-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L065 Working memory | Working memory — Attr 4 | Predictable capacity-limit eviction curve | missing | No test calls this check. |
| LIFE-L065-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L065 Working memory | Working memory — Attr 5 | Glial slow calcium context bridge | missing | No test calls this check. |
| LIFE-L066-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L066 Causal agency | Causal agency — Attr 1 | Closed-loop action-outcome contingency tracker | missing | No test calls this check. |
| LIFE-L066-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L066 Causal agency | Causal agency — Attr 2 | Positive competence lift vs lesion & passive controls | missing | No test calls this check. |
| LIFE-L066-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L066 Causal agency | Causal agency — Attr 3 | Pre-motor visceral veto (`Free Won't`, `M068`) | missing | No test calls this check. |
| LIFE-L066-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L066 Causal agency | Causal agency — Attr 4 | Efference-prediction match agency readout | missing | No test calls this check. |
| LIFE-L066-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L066 Causal agency | Causal agency — Attr 5 | Temporal compression of perceived action-outcome delay | missing | No test calls this check. |
| LIFE-L067-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L067 Non-linguistic communication | Non-linguistic communication — Attr 1 | Persistent chemical substrate scent marks | missing | No test calls this check. |
| LIFE-L067-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L067 Non-linguistic communication | Non-linguistic communication — Attr 2 | Modulated acoustic/vibrational calls | missing | No test calls this check. |
| LIFE-L067-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L067 Non-linguistic communication | Non-linguistic communication — Attr 3 | Receiver contingency learned online (0 fixed table) | missing | No test calls this check. |
| LIFE-L067-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L067 Non-linguistic communication | Non-linguistic communication — Attr 4 | Zahavi ATP-costly honest vs bluff dynamics | missing | No test calls this check. |
| LIFE-L067-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L067 Non-linguistic communication | Non-linguistic communication — Attr 5 | Allopatric group signal dialect divergence | missing | No test calls this check. |
| LIFE-L068-A1 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L068 Spatial cognition | Spatial cognition — Attr 1 | Topological patch-transition graph | missing | No test calls this check. |
| LIFE-L068-A2 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L068 Spatial cognition | Spatial cognition — Attr 2 | Continuous-attractor dead-reckoning integration | missing | No test calls this check. |
| LIFE-L068-A3 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L068 Spatial cognition | Spatial cognition — Attr 3 | Metric + relational cognitive shortcut map | missing | No test calls this check. |
| LIFE-L068-A4 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L068 Spatial cognition | Spatial cognition — Attr 4 | Tolman-Eichenbaum structural schema transfer | missing | No test calls this check. |
| LIFE-L068-A5 | L5_LIFE500 | VII. Mind and cognition (Areas 54–68) :: L068 Spatial cognition | Spatial cognition — Attr 5 | Visual/olfactory/slope landmark phase reset | missing | No test calls this check. |
| LIFE-L069-A1 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L069 Discrete affective modes | Discrete affective modes — Attr 1 | Rapid defensive freeze/flight fear | missing | No test calls this check. |
| LIFE-L069-A2 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L069 Discrete affective modes | Discrete affective modes — Attr 2 | Post-nutritive consummatory relief/reward | missing | No test calls this check. |
| LIFE-L069-A3 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L069 Discrete affective modes | Discrete affective modes — Attr 3 | Blocked-goal invigoration & strategy shift | missing | No test calls this check. |
| LIFE-L069-A4 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L069 Discrete affective modes | Discrete affective modes — Attr 4 | Parasympathetic safe-rest quiescence | missing | No test calls this check. |
| LIFE-L069-A5 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L069 Discrete affective modes | Discrete affective modes — Attr 5 | Toxin disgust, territorial defense, kin-loss protest & care | missing | No test calls this check. |
| LIFE-L070-A1 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L070 Slow mood baselines | Slow mood baselines — Attr 1 | 2D fast valence × arousal state | missing | No test calls this check. |
| LIFE-L070-A2 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L070 Slow mood baselines | Slow mood baselines — Attr 2 | Slow neuropeptide mood EMA (`minutes–hours`) | missing | No test calls this check. |
| LIFE-L070-A3 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L070 Slow mood baselines | Slow mood baselines — Attr 3 | Bounded hysteresis without pathological lock | missing | No test calls this check. |
| LIFE-L070-A4 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L070 Slow mood baselines | Slow mood baselines — Attr 4 | Positive mood widens safe exploratory radius | missing | No test calls this check. |
| LIFE-L070-A5 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L070 Slow mood baselines | Slow mood baselines — Attr 5 | Gut precursor / microbiome modulation of mood tone | missing | No test calls this check. |
| LIFE-L071-A1 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L071 Visceral feeling readouts | Visceral feeling readouts — Attr 1 | Trajectory-instability caution signal | missing | No test calls this check. |
| LIFE-L071-A2 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L071 Visceral feeling readouts | Visceral feeling readouts — Attr 2 | Affiliative vs noxious surface contact valence | missing | No test calls this check. |
| LIFE-L071-A3 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L071 Visceral feeling readouts | Visceral feeling readouts — Attr 3 | Topographic organ-deficit insula map | missing | No test calls this check. |
| LIFE-L071-A4 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L071 Visceral feeling readouts | Visceral feeling readouts — Attr 4 | Linearly decodable affective quality manifold (`HOT-4`) | missing | No test calls this check. |
| LIFE-L071-A5 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L071 Visceral feeling readouts | Visceral feeling readouts — Attr 5 | Hypoglycemic/osmotic error experienced as drive urgency | missing | No test calls this check. |
| LIFE-L072-A1 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L072 Incentive motivation | Incentive motivation — Attr 1 | Dopaminergic cue-triggered wanting (`incentive salience`) | missing | No test calls this check. |
| LIFE-L072-A2 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L072 Incentive motivation | Incentive motivation — Attr 2 | Hedonic satiation / alliesthesia gain shift | missing | No test calls this check. |
| LIFE-L072-A3 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L072 Incentive motivation | Incentive motivation — Attr 3 | Orexin-like metabolic arousal boost during fasting | missing | No test calls this check. |
| LIFE-L072-A4 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L072 Incentive motivation | Incentive motivation — Attr 4 | Urgency-ordered homeostatic drive arbitration | missing | No test calls this check. |
| LIFE-L072-A5 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L072 Incentive motivation | Incentive motivation — Attr 5 | Deprivation-amplified nutrient-specific seeking | missing | No test calls this check. |
| LIFE-L073-A1 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L073 Individual temperament | Individual temperament — Attr 1 | 4D bold / exploratory / reactive / social axis | missing | No test calls this check. |
| LIFE-L073-A2 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L073 Individual temperament | Individual temperament — Attr 2 | Experience-dependent developmental canalization | missing | No test calls this check. |
| LIFE-L073-A3 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L073 Individual temperament | Individual temperament — Attr 3 | Additive + epistatic genomic heritability | missing | No test calls this check. |
| LIFE-L073-A4 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L073 Individual temperament | Individual temperament — Attr 4 | Keyed developmental micro-variance bet-hedging | missing | No test calls this check. |
| LIFE-L073-A5 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L073 Individual temperament | Individual temperament — Attr 5 | Frequency-dependent polymorphism across niches | missing | No test calls this check. |
| LIFE-L074-A1 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L074 Acute stress response | Acute stress response — Attr 1 | Glucocorticoid energy-mobilization cascade | missing | No test calls this check. |
| LIFE-L074-A2 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L074 Acute stress response | Acute stress response — Attr 2 | Sympathetic cardiac/ventilatory surge | missing | No test calls this check. |
| LIFE-L074-A3 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L074 Acute stress response | Acute stress response — Attr 3 | Low-detectability immobility freeze | missing | No test calls this check. |
| LIFE-L074-A4 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L074 Acute stress response | Acute stress response — Attr 4 | High-power escape or defensive counter-strike | missing | No test calls this check. |
| LIFE-L074-A5 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L074 Acute stress response | Acute stress response — Attr 5 | Active shelter-seeking & social buffering | missing | No test calls this check. |
| LIFE-L075-A1 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L075 Learned social attitudes | Learned social attitudes — Attr 1 | Individual-specific peer valence memory | missing | No test calls this check. |
| LIFE-L075-A2 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L075 Learned social attitudes | Learned social attitudes — Attr 2 | Outcome-updated trust/avoidance weights | missing | No test calls this check. |
| LIFE-L075-A3 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L075 Learned social attitudes | Learned social attitudes — Attr 3 | Kin vs non-kin vs predator stance differentiation | missing | No test calls this check. |
| LIFE-L075-A4 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L075 Learned social attitudes | Learned social attitudes — Attr 4 | Approach/avoidance posture modulation | missing | No test calls this check. |
| LIFE-L075-A5 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L075 Learned social attitudes | Learned social attitudes — Attr 5 | Rapid attitude reversal following betrayal/aid | missing | No test calls this check. |
| LIFE-L076-A1 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L076 Reinforcement architecture | Reinforcement architecture — Attr 1 | Signed temporal-difference RPE signal | missing | No test calls this check. |
| LIFE-L076-A2 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L076 Reinforcement architecture | Reinforcement architecture — Attr 2 | Endogenous action-contingent phasic DA burst | missing | No test calls this check. |
| LIFE-L076-A3 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L076 Reinforcement architecture | Reinforcement architecture — Attr 3 | Tonic DA vigor / exploration scaling | missing | No test calls this check. |
| LIFE-L076-A4 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L076 Reinforcement architecture | Reinforcement architecture — Attr 4 | Affiliative contact & kin-survival reward | missing | No test calls this check. |
| LIFE-L076-A5 | L5_LIFE500 | VIII. Affect (Areas 69–76) :: L076 Reinforcement architecture | Reinforcement architecture — Attr 5 | Bounded novelty prediction-error bonus | missing | No test calls this check. |
| LIFE-L077-A1 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L077 Autonomous reproduction | Autonomous reproduction — Attr 1 | In-world budding / oviposition events | missing | No test calls this check. |
| LIFE-L077-A2 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L077 Autonomous reproduction | Autonomous reproduction — Attr 2 | Organism-initiated energy-threshold reproductive gate | missing | No test calls this check. |
| LIFE-L077-A3 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L077 Autonomous reproduction | Autonomous reproduction — Attr 3 | First-Law exact maternal yolk/lactation transfer | missing | No test calls this check. |
| LIFE-L077-A4 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L077 Autonomous reproduction | Autonomous reproduction — Attr 4 | Crowding-inhibited reproductive rate | missing | No test calls this check. |
| LIFE-L077-A5 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L077 Autonomous reproduction | Autonomous reproduction — Attr 5 | Meiotic-like crossover & mate recombination | missing | No test calls this check. |
| LIFE-L078-A1 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L078 Developmental genome | Developmental genome — Attr 1 | Compact indirect developmental genome (`<4 KB`) | missing | No test calls this check. |
| LIFE-L078-A2 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L078 Developmental genome | Developmental genome — Attr 2 | Heritable temperament & endocrine priors | missing | No test calls this check. |
| LIFE-L078-A3 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L078 Developmental genome | Developmental genome — Attr 3 | Innate brainstem Ring-0 reflex wiring | missing | No test calls this check. |
| LIFE-L078-A4 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L078 Developmental genome | Developmental genome — Attr 4 | Genomic bottleneck forcing modular reuse | missing | No test calls this check. |
| LIFE-L078-A5 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L078 Developmental genome | Developmental genome — Attr 5 | 16–64 gene developmental GRN matrix | missing | No test calls this check. |
| LIFE-L079-A1 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L079 Mutational operators | Mutational operators — Attr 1 | Point & block-scale weight/GRN mutation | missing | No test calls this check. |
| LIFE-L079-A2 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L079 Mutational operators | Mutational operators — Attr 2 | Temperament & time-constant mutation | missing | No test calls this check. |
| LIFE-L079-A3 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L079 Mutational operators | Mutational operators — Attr 3 | Evolvable regional mutation-rate modifiers | missing | No test calls this check. |
| LIFE-L079-A4 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L079 Mutational operators | Mutational operators — Attr 4 | Duplication/deletion of sensory rays or soft chambers | missing | No test calls this check. |
| LIFE-L079-A5 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L079 Mutational operators | Mutational operators — Attr 5 | Keyed Philox / recorded QRNG mutation stream | missing | No test calls this check. |
| LIFE-L080-A1 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L080 Multicellular ontogeny | Multicellular ontogeny — Attr 1 | Axonal/dendritic outgrowth during cleavage | missing | No test calls this check. |
| LIFE-L080-A2 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L080 Multicellular ontogeny | Multicellular ontogeny — Attr 2 | Juvenile synaptogenesis overshoot + sleep pruning | missing | No test calls this check. |
| LIFE-L080-A3 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L080 Multicellular ontogeny | Multicellular ontogeny — Attr 3 | Staged sensory-then-motor maturation waves | missing | No test calls this check. |
| LIFE-L080-A4 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L080 Multicellular ontogeny | Multicellular ontogeny — Attr 4 | Steinberg cell-adhesion chamber morphogenesis | missing | No test calls this check. |
| LIFE-L080-A5 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L080 Multicellular ontogeny | Multicellular ontogeny — Attr 5 | Experience-sensitive juvenile critical window | missing | No test calls this check. |
| LIFE-L081-A1 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L081 Natural selection & lineages | Natural selection & lineages — Attr 1 | Zero external fitness function—viability & births only | missing | No test calls this check. |
| LIFE-L081-A2 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L081 Natural selection & lineages | Natural selection & lineages — Attr 2 | Complete phylogenetic DAG provenance log | missing | No test calls this check. |
| LIFE-L081-A3 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L081 Natural selection & lineages | Natural selection & lineages — Attr 3 | Multi-generation Baldwin genetic assimilation | missing | No test calls this check. |
| LIFE-L081-A4 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L081 Natural selection & lineages | Natural selection & lineages — Attr 4 | Reproductive/niche divergence into sympatric guilds | missing | No test calls this check. |
| LIFE-L081-A5 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L081 Natural selection & lineages | Natural selection & lineages — Attr 5 | Matched neutral-selection drift comparison baseline | missing | No test calls this check. |
| LIFE-L082-A1 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L082 Transgenerational epigenetics | Transgenerational epigenetics — Attr 1 | Maternal famine metabolic-thrift mark | missing | No test calls this check. |
| LIFE-L082-A2 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L082 Transgenerational epigenetics | Transgenerational epigenetics — Attr 2 | Reversible gene-expression gain modifiers | missing | No test calls this check. |
| LIFE-L082-A3 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L082 Transgenerational epigenetics | Transgenerational epigenetics — Attr 3 | High-predation maternal defensive priming | missing | No test calls this check. |
| LIFE-L082-A4 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L082 Transgenerational epigenetics | Transgenerational epigenetics — Attr 4 | Persistence across F1–F2 before decay | missing | No test calls this check. |
| LIFE-L082-A5 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L082 Transgenerational epigenetics | Transgenerational epigenetics — Attr 5 | Rapid erasure upon sustained replete conditions | missing | No test calls this check. |
| LIFE-L083-A1 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L083 Parental care | Parental care — Attr 1 | Trophallaxis / lactation enthalpy transfer | missing | No test calls this check. |
| LIFE-L083-A2 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L083 Parental care | Parental care — Attr 2 | Active predator interception near offspring | missing | No test calls this check. |
| LIFE-L083-A3 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L083 Parental care | Parental care — Attr 3 | Behavioral demonstration slowing for juveniles | missing | No test calls this check. |
| LIFE-L083-A4 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L083 Parental care | Parental care — Attr 4 | Trivers parent-offspring weaning conflict | missing | No test calls this check. |
| LIFE-L083-A5 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L083 Parental care | Parental care — Attr 5 | MHC / odor kin-offspring recognition | missing | No test calls this check. |
| LIFE-L084-A1 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L084 Juvenile life stage | Juvenile life stage — Attr 1 | Morphologically distinct small juvenile stage | missing | No test calls this check. |
| LIFE-L084-A2 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L084 Juvenile life stage | Juvenile life stage — Attr 2 | Early thermoregulatory/foraging dependency | missing | No test calls this check. |
| LIFE-L084-A3 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L084 Juvenile life stage | Juvenile life stage — Attr 3 | Low-stakes locomotor & object play | missing | No test calls this check. |
| LIFE-L084-A4 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L084 Juvenile life stage | Juvenile life stage — Attr 4 | Gradual transition to solid patch foraging | missing | No test calls this check. |
| LIFE-L084-A5 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L084 Juvenile life stage | Juvenile life stage — Attr 5 | Realistic juvenile predation/starvation selection | missing | No test calls this check. |
| LIFE-L085-A1 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L085 Ecological resource use | Ecological resource use — Attr 1 | Patch grazing with saturating intake | missing | No test calls this check. |
| LIFE-L085-A2 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L085 Ecological resource use | Ecological resource use — Attr 2 | Shared finite dome nutrient standing stock | missing | No test calls this check. |
| LIFE-L085-A3 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L085 Ecological resource use | Ecological resource use — Attr 3 | Local patch depletion & logistic regrowth | missing | No test calls this check. |
| LIFE-L085-A4 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L085 Ecological resource use | Ecological resource use — Attr 4 | Spatial food caching with spoilage tracking | missing | No test calls this check. |
| LIFE-L085-A5 | L5_LIFE500 | IX. Life cycle and heredity (Areas 77–85) :: L085 Ecological resource use | Ecological resource use — Attr 5 | Detritus-fertilized patch niche construction | missing | No test calls this check. |
| LIFE-L086-A1 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L086 Social organization | Social organization — Attr 1 | Spatial encounter & compliant touch | missing | No test calls this check. |
| LIFE-L086-A2 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L086 Social organization | Social organization — Attr 2 | Learned peer-specific approach/avoidance | missing | No test calls this check. |
| LIFE-L086-A3 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L086 Social organization | Social organization — Attr 3 | MHC / lineage kin discrimination | missing | No test calls this check. |
| LIFE-L086-A4 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L086 Social organization | Social organization — Attr 4 | Multi-agent cooperative stone/food task | missing | No test calls this check. |
| LIFE-L086-A5 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L086 Social organization | Social organization — Attr 5 | Emergent dominance hierarchy reducing costly fights | missing | No test calls this check. |
| LIFE-L087-A1 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L087 Multimodal signaling | Multimodal signaling — Attr 1 | Decaying substrate pheromone trails | missing | No test calls this check. |
| LIFE-L087-A2 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L087 Multimodal signaling | Multimodal signaling — Attr 2 | Pitch/rate-modulated acoustic calls | missing | No test calls this check. |
| LIFE-L087-A3 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L087 Multimodal signaling | Multimodal signaling — Attr 3 | Postural & chromatophore state displays | missing | No test calls this check. |
| LIFE-L087-A4 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L087 Multimodal signaling | Multimodal signaling — Attr 4 | Predator-class-specific alarm calls | missing | No test calls this check. |
| LIFE-L087-A5 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L087 Multimodal signaling | Multimodal signaling — Attr 5 | Socially copied signal sequences | missing | No test calls this check. |
| LIFE-L088-A1 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L088 Resource competition | Resource competition — Attr 1 | Zero-sum local patch depletion | missing | No test calls this check. |
| LIFE-L088-A2 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L088 Resource competition | Resource competition — Attr 2 | XPBD contact shoving & puncture damage | missing | No test calls this check. |
| LIFE-L088-A3 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L088 Resource competition | Resource competition — Attr 3 | Scent-bounded home-range defense | missing | No test calls this check. |
| LIFE-L088-A4 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L088 Resource competition | Resource competition — Attr 4 | Cache guarding against pilferers | missing | No test calls this check. |
| LIFE-L088-A5 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L088 Resource competition | Resource competition — Attr 5 | Acoustic/display jamming & bluff detection | missing | No test calls this check. |
| LIFE-L089-A1 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L089 Predator-prey dynamics | Predator-prey dynamics — Attr 1 | Spatial predation-risk landscape | missing | No test calls this check. |
| LIFE-L089-A2 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L089 Predator-prey dynamics | Predator-prey dynamics — Attr 2 | Autonomous coevolving predator guild in dome | missing | No test calls this check. |
| LIFE-L089-A3 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L089 Predator-prey dynamics | Predator-prey dynamics — Attr 3 | Protean erratic dodge, crypsis & autotomy | missing | No test calls this check. |
| LIFE-L089-A4 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L089 Predator-prey dynamics | Predator-prey dynamics — Attr 4 | Stalking, ambush & pack interception | missing | No test calls this check. |
| LIFE-L089-A5 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L089 Predator-prey dynamics | Predator-prey dynamics — Attr 5 | Reciprocal morphological/sensory arms race | missing | No test calls this check. |
| LIFE-L090-A1 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L090 Biosphere physics | Biosphere physics — Attr 1 | No scripted narrative—physics & stoichiometry only | missing | No test calls this check. |
| LIFE-L090-A2 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L090 Biosphere physics | Biosphere physics — Attr 2 | Diurnal + seasonal solar irradiance wave | missing | No test calls this check. |
| LIFE-L090-A3 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L090 Biosphere physics | Biosphere physics — Attr 3 | Preregistered temperature, viscosity & toxin dials | missing | No test calls this check. |
| LIFE-L090-A4 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L090 Biosphere physics | Biosphere physics — Attr 4 | Slime corridors, burrows & waste-garden construction | missing | No test calls this check. |
| LIFE-L090-A5 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L090 Biosphere physics | Biosphere physics — Attr 5 | Bounded non-exploding multi-guild Lotka-Volterra cycles | missing | No test calls this check. |
| LIFE-L091-A1 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L091 Cultural transmission | Cultural transmission — Attr 1 | Visual/chemosensory observational foraging | missing | No test calls this check. |
| LIFE-L091-A2 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L091 Cultural transmission | Cultural transmission — Attr 2 | Conformist / payoff-biased peer copying | missing | No test calls this check. |
| LIFE-L091-A3 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L091 Cultural transmission | Cultural transmission — Attr 3 | Multi-generation persistence of non-genetic foraging routes | missing | No test calls this check. |
| LIFE-L091-A4 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L091 Cultural transmission | Cultural transmission — Attr 4 | Diffusion of novel cache-opening techniques | missing | No test calls this check. |
| LIFE-L091-A5 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L091 Cultural transmission | Cultural transmission — Attr 5 | Costly elder demonstration improving juvenile learning | missing | No test calls this check. |
| LIFE-L092-A1 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L092 Affective contagion & aid | Affective contagion & aid — Attr 1 | Decoding peer distress calls & posture | missing | No test calls this check. |
| LIFE-L092-A2 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L092 Affective contagion & aid | Affective contagion & aid — Attr 2 | Autonomic arousal coupling across neighbors | missing | No test calls this check. |
| LIFE-L092-A3 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L092 Affective contagion & aid | Affective contagion & aid — Attr 3 | Targeted food sharing or trap rescue of kin/allies | missing | No test calls this check. |
| LIFE-L092-A4 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L092 Affective contagion & aid | Affective contagion & aid — Attr 4 | Post-conflict affiliative contact calming | missing | No test calls this check. |
| LIFE-L092-A5 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L092 Affective contagion & aid | Affective contagion & aid — Attr 5 | Group alarm cascade across sensory horizon | missing | No test calls this check. |
| LIFE-L093-A1 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L093 Mate choice | Mate choice — Attr 1 | Complementary mating types / sexes | missing | No test calls this check. |
| LIFE-L093-A2 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L093 Mate choice | Mate choice — Attr 2 | Multi-step courtship display & approach | missing | No test calls this check. |
| LIFE-L093-A3 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L093 Mate choice | Mate choice — Attr 3 | Condition-dependent ornament preference | missing | No test calls this check. |
| LIFE-L093-A4 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L093 Mate choice | Mate choice — Attr 4 | ATP/drag-costly honest Zahavi traits | missing | No test calls this check. |
| LIFE-L093-A5 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L093 Mate choice | Mate choice — Attr 5 | Outbred MHC-dissimilar mate preference | missing | No test calls this check. |
| LIFE-L094-A1 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L094 Collective swarm behavior | Collective swarm behavior — Attr 1 | O(N_pop+C) local alignment/cohesion flocking | missing | No test calls this check. |
| LIFE-L094-A2 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L094 Collective swarm behavior | Collective swarm behavior — Attr 2 | Quorum-sensing patch migration decisions | missing | No test calls this check. |
| LIFE-L094-A3 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L094 Collective swarm behavior | Collective swarm behavior — Attr 3 | Phase entrainment to shared in-world solar/acoustic pulses | missing | No test calls this check. |
| LIFE-L094-A4 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L094 Collective swarm behavior | Collective swarm behavior — Attr 4 | Emergent sentinel, forager & brood-care castes | missing | No test calls this check. |
| LIFE-L094-A5 | L5_LIFE500 | X. Social and ecological life (Areas 86–94) :: L094 Collective swarm behavior | Collective swarm behavior — Attr 5 | Colonial vascularly linked zooid option (`SOFT39`) | missing | No test calls this check. |
| LIFE-L095-A1 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L095 Causal wiring integrity | Causal wiring integrity — Attr 1 | Complete machine-readable organ coupling DAG | missing | No test calls this check. |
| LIFE-L095-A2 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L095 Causal wiring integrity | Causal wiring integrity — Attr 2 | Universal `lesion()` & `shamLesion()` hooks | missing | No test calls this check. |
| LIFE-L095-A3 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L095 Causal wiring integrity | Causal wiring integrity — Attr 3 | Automated C-NC zero-cosmetic-parts sweep | missing | No test calls this check. |
| LIFE-L095-A4 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L095 Causal wiring integrity | Causal wiring integrity — Attr 4 | Perturbation -> downstream Δtrajectory verified | missing | No test calls this check. |
| LIFE-L095-A5 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L095 Causal wiring integrity | Causal wiring integrity — Attr 5 | AST static audit banning hidden scripted helpers | missing | No test calls this check. |
| LIFE-L096-A1 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L096 Controlled stochasticity | Controlled stochasticity — Attr 1 | Recorded QRNG / keyed Philox4x32-10 streams | missing | No test calls this check. |
| LIFE-L096-A2 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L096 Controlled stochasticity | Controlled stochasticity — Attr 2 | WORLD_EXOG vs ENTITY_INT PRNG isolation | missing | No test calls this check. |
| LIFE-L096-A3 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L096 Controlled stochasticity | Controlled stochasticity — Attr 3 | Bit-exact `.alifebin` snapshot/restore | missing | No test calls this check. |
| LIFE-L096-A4 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L096 Controlled stochasticity | Controlled stochasticity — Attr 4 | Self-tuned σ≈1 avalanche criticality | missing | No test calls this check. |
| LIFE-L096-A5 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L096 Controlled stochasticity | Controlled stochasticity — Attr 5 | Neutral drift & shuffled-stream null models | missing | No test calls this check. |
| LIFE-L097-A1 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L097 Non-copied xenobiology | Non-copied xenobiology — Attr 1 | Original electro/lateral-line/plume sensor mixes | missing | No test calls this check. |
| LIFE-L097-A2 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L097 Non-copied xenobiology | Non-copied xenobiology — Attr 2 | Optional Q≤10 register tested vs classical baseline | missing | No test calls this check. |
| LIFE-L097-A3 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L097 Non-copied xenobiology | Non-copied xenobiology — Attr 3 | Non-anthropomorphic radial/segmented hydrostats | missing | No test calls this check. |
| LIFE-L097-A4 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L097 Non-copied xenobiology | Non-copied xenobiology — Attr 4 | De-novo organlet differentiation under selection | missing | No test calls this check. |
| LIFE-L097-A5 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L097 Non-copied xenobiology | Non-copied xenobiology — Attr 5 | Configurable non-standard stoichiometric chemistries | missing | No test calls this check. |
| LIFE-L098-A1 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L098 Volumetric soft mechanics | Volumetric soft mechanics — Attr 1 | Tracked coelomic volume V(t) (`/ΔV//V_0 < 1%`) | missing | No test calls this check. |
| LIFE-L098-A2 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L098 Volumetric soft mechanics | Volumetric soft mechanics — Attr 2 | Pressurized defensive body expansion | missing | No test calls this check. |
| LIFE-L098-A3 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L098 Volumetric soft mechanics | Volumetric soft mechanics — Attr 3 | ATP-costly narrow-aperture traversal | missing | No test calls this check. |
| LIFE-L098-A4 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L098 Volumetric soft mechanics | Volumetric soft mechanics — Attr 4 | Explicit elastic + pressure work ledger booking | missing | No test calls this check. |
| LIFE-L098-A5 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L098 Volumetric soft mechanics | Volumetric soft mechanics — Attr 5 | Proprioceptive body-volume & strain readout | missing | No test calls this check. |
| LIFE-L099-A1 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L099 Sandboxed in-world levers | Sandboxed in-world levers — Attr 1 | Detects environmental parameter step-changes | missing | No test calls this check. |
| LIFE-L099-A2 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L099 Sandboxed in-world levers | Sandboxed in-world levers — Attr 2 | Learns instrumental value of legal physical switches | missing | No test calls this check. |
| LIFE-L099-A3 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L099 Sandboxed in-world levers | Sandboxed in-world levers — Attr 3 | Rate-limited & kJ-priced dome mechanics (0 host access) | missing | No test calls this check. |
| LIFE-L099-A4 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L099 Sandboxed in-world levers | Sandboxed in-world levers — Attr 4 | Immutable tamper-evident intervention log | missing | No test calls this check. |
| LIFE-L099-A5 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L099 Sandboxed in-world levers | Sandboxed in-world levers — Attr 5 | Forecasts consequences of own niche modifications | missing | No test calls this check. |
| LIFE-L100-A1 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L100 Preregistered lab rigor | Preregistered lab rigor — Attr 1 | Written hypothesis & thresholds locked pre-test | missing | No test calls this check. |
| LIFE-L100-A2 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L100 Preregistered lab rigor | Preregistered lab rigor — Attr 2 | Tier-1 cross-OS SHA-256 hash verification | missing | No test calls this check. |
| LIFE-L100-A3 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L100 Preregistered lab rigor | Preregistered lab rigor — Attr 3 | Strict Practice / Tuning / Burn-on-Fail Test split | missing | No test calls this check. |
| LIFE-L100-A4 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L100 Preregistered lab rigor | Preregistered lab rigor — Attr 4 | Headless CI gate (`GATE-01..13`) | missing | No test calls this check. |
| LIFE-L100-A5 | L5_LIFE500 | XI. Integrative & audit foundations (Areas 95–100) :: L100 Preregistered lab rigor | Preregistered lab rigor — Attr 5 | Power-sized paired seeds + Holm-Bonferroni FWER | missing | No test calls this check. |
| N01 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | Berry-phase circadian clock | Estimates photoperiod phase from geometric phase of a `Q ≤ 4` internal state; benchmarked against parameter-matched classical `SO(2)` phase ring. | missing | No test calls this check. |
| N02 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | Fubini–Study state-change surprise | Stepwise Fubini–Study angle between internal states drives salience; must match or beat classical cosine-distance surprise at equal FLOPs. | missing | No test calls this check. |
| N03 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | Topological winding-number mood lock | Discrete integer winding invariant prevents chattering mood flips from subthreshold noise while permitting true bifurcation switches. | missing | No test calls this check. |
| N04 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | Metric-preconditioned natural plasticity | Updates preconditioned by diagonal/block Fisher or quantum geometric metric reduce overshoot (`≥ 20%` fewer oscillations vs Euclidean SGD). | missing | No test calls this check. |
| N05 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | Statistical chance literacy | Runs/entropy monitor distinguishes pure `50/50` unlearnable noise dials from structured contingencies and suppresses superstitious `Δw` churn (`≥ 60%` churn drop). | missing | No test calls this check. |
| N06 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | Endogenous measurement-basis control | Selects readout projection angle of internal state register to modulate exploratory variance intentionally vs fixed-basis ablation. | missing | No test calls this check. |
| N07 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | Non-commuting context order effects | Sequential evaluation through non-commuting projections reproduces lawful context/framing sensitivity tested on reversed cue pairs. | missing | No test calls this check. |
| N08 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | State-trajectory path-length sleep drive | Process-S sleep pressure integrates intrinsic manifold path length traveled while awake (`r ≥ 0.70` with post-wake NREM delta need). | missing | No test calls this check. |
| N09 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | Trajectory-curvature metacognitive brake | Sharp intrinsic curvature `κ(t)` of hidden neural trajectories triggers hesitation, active gaze scanning, and workspace re-ignition. | missing | No test calls this check. |
| N10 | L6_NOVEL100 | A. Quantum-inspired & geometric interior (mandatory classical controls on N01–N08) | Riemannian danger-geodesic planning | Plans detours along metric-weighted danger geodesics (`cost = d_s · (1 + λ·p_harm)`), reducing hazard damage `≥ 40%` vs Euclidean shortest path. | missing | No test calls this check. |
| N11 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | Ring-guarded endogenous gain surgery | Attenuates or boosts `Ring-1` specialist couplings via `WSE-OP01` when internal forward model predicts net survival lift (`Ring-0` untouched). | missing | No test calls this check. |
| N12 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | Pre-task neuromodulatory self-priming | Releases bounded preparatory `NE/ACh` gain shift prior to entering known high-predation or high-precision zones. | missing | No test calls this check. |
| N13 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | Visceral pre-motor 'Free Won't' veto | Cancels initiated motor impulse within `50 ms` when forward visceral predictor forecasts lethal pressure/ATP loss (`M068`). | missing | No test calls this check. |
| N14 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | Sleep sensitivity-probe tagging | Injects micro-perturbations during NREM/REM to estimate synapse survival salience and shields top-ranked wires against complement pruning. | missing | No test calls this check. |
| N15 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | ATP-paid cortical checkpoint & rollback | Spends booked `E_atp` prior to acute hazard to store `< 64 KB` `Ring-1` XOR checkpoint and restores on severe nociceptive trauma (`D_creature` scope). | missing | No test calls this check. |
| N16 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | Longitudinal weight-drift self-audit | Monitors cosine divergence of `Ring-1` weights from post-juvenile anchor and elevates caution/consolidation when drift spikes. | missing | No test calls this check. |
| N17 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | Endogenous pre-action calibration commit | Commits scalar payoff/sensory forecast prior to action execution and down-weights chronically overconfident specialist voters (`ECE ≤ 0.08`). | missing | No test calls this check. |
| N18 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | Metabolic ATP plasticity auction | Parallel specialists bid `E_atp` proportional to local TD/prediction surprise for bounded per-step synaptic write bandwidth. | missing | No test calls this check. |
| N19 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | Active extinction of stale superstitions | Targeted LTD/unbinding clears high-cost defensive Traces after `≥ K` safe disconfirmations (`≥ 50%` faster recovery vs passive decay). | missing | No test calls this check. |
| N20 | L6_NOVEL100 | B. Self-modification by endogenous Ring-1/2 operators | Dynamic visceral perfusion arbitration | Allostatic hub reallocates circulating glucose/O2 between brain, gut, and locomotor muscle according to acute survival phase. | missing | No test calls this check. |
| N21 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Replayable `.sensorlog` step-budget sense | Reads deterministic recorded step-budget counter from `.sensorlog` (`0` live `performance.now()` calls in Tier-1!) and adapts plan horizon. | missing | No test calls this check. |
| N22 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Online latent physics-dial estimation | Continuously infers dome gravity, fluid viscosity, thermal conductivity, and solar period as explicit latent context variables (`R² ≥ 0.75`). | missing | No test calls this check. |
| N23 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Visceral enthalpy-anomaly avoidance | Detects mismatch between ingested oral expectation and absorbed `E_gut` enthalpy (`N99`) or corrupted test zones and avoids them. | missing | No test calls this check. |
| N24 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Snapshot-branch state-recurrence sense | Detects exact sensory-visceral sequence match against episodic ring after sandbox branch/replay and adapts choice immediately. | missing | No test calls this check. |
| N25 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Compute-scarcity horizon throttling | Under recorded high-load regime dials, smoothly truncates planning depth `G_plan` before violating action deadlines. | missing | No test calls this check. |
| N26 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Logged dome-intervention contingency | Learns lawful contingencies between display actions and preregistered automated dome-supply dispensers (strictly in-world). | missing | No test calls this check. |
| N27 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Post-switch boundary exploration surge | Elevates epistemic exploration specifically after `NE` unexpected-uncertainty detector flags an environmental rule change. | missing | No test calls this check. |
| N28 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Multi-dome regime self-localization | Identifies which archipelago dome biome (`aquatic, arid, high-drag, cold`) it occupies within `≤ 200` sensory steps. | missing | No test calls this check. |
| N29 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Blank-episodic / mature-soma adaptation | When spawned with empty `CA3` episodic buffer inside an adult body, elevates social observation weight from experienced peers. | missing | No test calls this check. |
| N30 | L6_NOVEL100 | C. Sandboxed regime & replayable-substrate inference (zero host wall-clock leak) | Self-inspection ATP budgeting | Accounts for exact `E_atp` cost of active electrolocation, saccades, and `WSE` self-probes, silencing costly probes during fasting. | missing | No test calls this check. |
| N31 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Coarse cortical-activity interoception | Reads `O(1)` regional firing-rate & synchrony summary of its own brain as an internal cognitive-effort channel. | missing | No test calls this check. |
| N32 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Contact-range bioelectric peer reading | Detects neighbor muscle/spike dipole field at `< 2` body lengths (inverse-cube attenuated) to anticipate lunges or cooperation. | missing | No test calls this check. |
| N33 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Secreted fatigue-metabolite chemosense | Detects local peer adenosine/lactate exhalation to coordinate staggered sentinel sleep shifts (`N54`). | missing | No test calls this check. |
| N34 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Spatial metabolic-rate zone navigation | Maps dome temperature/nutrient-regrowth rate gradients (`Q10` zones) to rest in cool refuges and forage in productive warm bands. | missing | No test calls this check. |
| N35 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Somatic damage-rate radiation avoidance | Senses elevated cellular ROS / mutation stress in hazardous patches via visceral damage afferents and retreats to shielded cover. | missing | No test calls this check. |
| N36 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Behavioral photoperiod self-entrainment | Regulates burrow-shade vs sunlit exposure timing to keep SCN circadian clock phase-locked to brief food blooms. | missing | No test calls this check. |
| N37 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Topographic slope & substrate-stiffness map | Uses ground incline and viscoelastic substrate compliance as non-visual dead-reckoning landmarks in total darkness. | missing | No test calls this check. |
| N38 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Contact MHC / surface-peptide kin assay | Reads heritable surface-marker cosine similarity upon compliant touch to gate kin altruism and outbred mate choice. | missing | No test calls this check. |
| N39 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Context-illusion discount learning | Initially exhibits surround-contrast perceptual bias, then learns top-down precision discounts when payoff feedback disconfirms illusion. | missing | No test calls this check. |
| N40 | L6_NOVEL100 | D. Non-anthropomorphic & active sensory modalities | Goal-steered bistable percept switching | Top-down workspace bias flips interpretation of ambiguous figure-ground/plume mixtures according to current homeostatic need. | missing | No test calls this check. |
| N41 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | Bounded maternal developmental priming | Validated maternal survival niche biases `1–2` low-dimensional epigenetic receptor/gain priors in yolk (**explicitly non-Lamarckian: zero weight-matrix copy**). | missing | No test calls this check. |
| N42 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | Acoustic/tactile huddle replay cueing | Co-sleeping kin emit low-amplitude rhythmic cues biasing which shared daytime hazard landmarks undergo NREM replay. | missing | No test calls this check. |
| N43 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | Trauma-proportional threat replay | Post-predator NREM/REM defensive escape rehearsal frequency scales monotonically with daytime nociceptive/fear load. | missing | No test calls this check. |
| N44 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | Reality-monitored REM rollout steering | `HOT-1` tags REM rollouts as endogenous (`is_dream = 1`) while steering counterfactual branches toward high-uncertainty map frontiers. | missing | No test calls this check. |
| N45 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | REM epistemic-uncertainty tagging | REM synthesis writes variance/curiosity tags—never false experienced visit counts—preventing delusional food-patch certainty. | missing | No test calls this check. |
| N46 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | REM-synthesized display motif spread | Novel call/chromatophore sequences recombined during REM persist and spread culturally if positively reinforced in waking bouts. | missing | No test calls this check. |
| N47 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | Stress-modulated germline variance | Chronic unresolved allostatic load elevates offspring mutation step-size within safe canalized bounds (`M088`). | missing | No test calls this check. |
| N48 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | Reversible F1 toxin-caution mark | Parental acute poisoning elevates F1 juvenile bitter-rejection gain for `1–2` generations, decaying cleanly without re-exposure. | missing | No test calls this check. |
| N49 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | Ultra-slow torpor maintenance ticks | During cryptobiotic/torpor arrest (`< 2%` basal burn), periodic low-energy checkpoints preserve core `Fusi` cascade memories. | missing | No test calls this check. |
| N50 | L6_NOVEL100 | E. Sleep, replay & bounded transgenerational priors | Quantum vs PRNG REM diversity audit | Controlled benchmark comparing `Q ≤ 8` superposition vs `Philox4x32-10` REM rollouts at matched parameters (`parity or lift` honestly reported). | missing | No test calls this check. |
| N51 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | ATP-settled horizontal skill-packet trade | In horizontal-plasmid niche mode, mentor emits `< 4 KB` landmark/policy cue vector in exchange for booked caloric trophallaxis. | missing | No test calls this check. |
| N52 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | MHC-gated plasmid validation sandbox | Evaluates received peer weight/cue packets in Tier-1 shadow rollout and rejects norm-violating (`‖W‖_2 > 0.99`) or adversarial grafts. | missing | No test calls this check. |
| N53 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | Cryptographic/MHC kin-signature check | Verifies heritable biochemical kin distance before costly nursing (`M090`) or predator-distraction alarm calls. | missing | No test calls this check. |
| N54 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | Emergent staggered sentinel sleep | Social clusters self-organize anti-phase sleep schedules so `≥ 1` waking sentinel maintains predator watch (`≥ 35%` ambush survival lift). | missing | No test calls this check. |
| N55 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | Targeted waking-to-juvenile cueing | Experienced adult slows foraging actions and emits contact cues near naive juveniles, halving juvenile trial-to-competence. | missing | No test calls this check. |
| N56 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | Predator-triggered collective blanket | Dispersed grazers contract into a high-cohesion defensive ring under alarm plumes, reducing per-capita predation. | missing | No test calls this check. |
| N57 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | Distributed swarm gradient pooling | Coupled swarm tracks noisy moving resource peaks with `≤ 0.65×` estimation RMSE of isolated solo clones. | missing | No test calls this check. |
| N58 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | Allopatric chromatophore/call dialects | Isolated sub-populations diverge into statistically separable (`F_ST` / classifier `Acc ≥ 0.80`) learned display dialects. | missing | No test calls this check. |
| N59 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | Zahavi ATP-proportional signal honesty | High-amplitude courtship/dominance calls deduct steep `E_atp` so depleted bluffers cannot sustain deceptive signaling. | missing | No test calls this check. |
| N60 | L6_NOVEL100 | F. Social markets, horizontal niche plasmids & culture | Pairwise reciprocity & defector boycott | Episodic social memory tracks net caloric/aid balance per peer ID and withholds sharing from chronic non-reciprocators. | missing | No test calls this check. |
| N61 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Inducible mucosal/cuticle toxin shield | Thickens outer protective barrier under chemical hazard at a measurable locomotor drag and `E_atp` penalty (`CNF-03`). | missing | No test calls this check. |
| N62 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Hydrostatic cavity acoustic resonance | Call fundamental frequency `f_0` scales inversely with coelomic chamber radius, physically anchoring body-size honesty. | missing | No test calls this check. |
| N63 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Context-switched crypsis vs display | Suppresses high-contrast courtship patterns within `< 200 ms` of predator looming/wake detection. | missing | No test calls this check. |
| N64 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Facultative colonial zooid coupling | Compatible kin hydrostats reversibly link vascular/mucus junctions (`SOFT39`) to share nutrients across patchy gradients. | missing | No test calls this check. |
| N65 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Bioelectric appendage-primordia count | Embryonic `V_mem` Turing peaks determine segment/lobe count (`2..6` lobes) from compact GRN rules. | missing | No test calls this check. |
| N66 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Viscoelastic passive posture memory | Slow Kelvin-Voigt tissue relaxation holds defensive curl or grip preload for seconds at zero central spike burn. | missing | No test calls this check. |
| N67 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Booked famine/trap lobe autotomy | Cleanly severs trapped peripheral lobe along fracture plane (debiting exact biomass to world carcass) and regrows via blastema when fed. | missing | No test calls this check. |
| N68 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Mechanotransductive strut thickening | Sustained high-gravity/load strain thickens load-bearing biotensegrity elements within lifetime (`SOFT34`). | missing | No test calls this check. |
| N69 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Myoclonic REM forward-model calibration | Phasic REM muscle twitches sample proprioceptive Jacobians to recalibrate `AE-2` body schema after growth or autotomy. | missing | No test calls this check. |
| N70 | L6_NOVEL100 | G. Soft continuum mechanics & adaptive morphology | Active peering motion-parallax rangefinding | Lateral head/body oscillation computes metric obstacle/prey distance from optic bearing-rate (`RMSE ≤ 12%` of range). | missing | No test calls this check. |
| N71 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Local albedo & shade microclimate modification | Pigmented colonies/structures alter local patch solar absorption and soil moisture retention (`M098`). | missing | No test calls this check. |
| N72 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Curriculum-hardened lineage resilience | Populations evolved across stepped drought/toxin regimes survive held-out compound shocks at `≥ 2.0×` naive-stock survival. | missing | No test calls this check. |
| N73 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Relaxed-selection trait regression | Lineages maintained for `≥ 50` generations in benign predator-free abundance downsize costly armor/venom organs (`ATP` economy proof). | missing | No test calls this check. |
| N74 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Host-parasite manipulation & bitter meds | Parasite load biases host risk-taking until host learns prophylactic ingestion of bitter anti-parasitic patches (`M097`). | missing | No test calls this check. |
| N75 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Diurnal vs nocturnal temporal partitioning | Competing sympatric consumers diverge circadian phase preferences to reduce direct interference competition. | missing | No test calls this check. |
| N76 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Elapsed-time spoilage cache management | Associates cached food items with circadian age (`episodic what-where-when`), retrieving fresh items before microbial rot. | missing | No test calls this check. |
| N77 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Hazard-rate storm preparation learner | Estimates inter-arrival hazard distribution of stochastic thermal/drought shocks and pre-accumulates lipid reserves (`N77` uppercase canonical). | missing | No test calls this check. |
| N78 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Three-guild non-exploding persistence | Autotroph patches, soft grazers, and predators coexist for `≥ 50,000` ecological seconds without extinction or `NaN`/infinite population. | missing | No test calls this check. |
| N79 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Enthalpy-conserving archipelago migration | Organisms crossing inter-dome bridges transfer exact somatic + gut + store `FP64` enthalpy between dome ledgers (`/ΔE/ < 1e-12`). | missing | No test calls this check. |
| N80 | L6_NOVEL100 | H. Closed-biosphere niche construction & coevolution | Nitrogenous detritus grazing gardens | Localized waste deposition enriches soil mineral pools, accelerating subsequent primary patch regrowth. | missing | No test calls this check. |
| N81 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Confidence-gated `WSE` execution | Blocks endogenous `WSE` self-edits whenever `HOT-2` world-model confidence falls below preregistered safety margin. | missing | No test calls this check. |
| N82 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Motor-tremor vs external-current separation | Kalman/predictive filter distinguishes intrinsic actuator noise variance from exogenous fluid current shear. | missing | No test calls this check. |
| N83 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Nested first- & second-order state readout | Simultaneously decodes bodily fuel level (`x̂`) and calibrated error variance (`σ̂²_x`) from distinct internal populations. | missing | No test calls this check. |
| N84 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Post-sleep duration & architecture readout | Waking state accurately encodes elapsed sleep duration and NREM/REM ratio (`R² ≥ 0.70` vs time-blind wake control). | missing | No test calls this check. |
| N85 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Prodromal organ-decline resting | Detects early slope degradation in repair/perfusion kinetics and initiates parasympathetic rest prior to acute failure. | missing | No test calls this check. |
| N86 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Uncertainty-modulated alarm intensity | Acoustic/skin alarm amplitude reflects calibrated predator-detection certainty, reducing false-panic herd stampedes. | missing | No test calls this check. |
| N87 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Zero-effort disengagement from pure noise | Stops paying active-sensing `E_atp` on verified zero-mutual-information decoy channels within `≤ 500` ticks. | missing | No test calls this check. |
| N88 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Quantified self-symbol causal loop gain | Intervening on the compressed self-state vector (`clamp/perturb`) produces lawful downstream shifts in policy risk posture. | missing | No test calls this check. |
| N89 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Cross-metamorphosis aversion & self remap | Retains larval conditioned toxin odor aversion (`≥ 70%` retention, Blackiston 2008) while remapping adult motor kinematics (`SOFT35`, `M084`). | missing | No test calls this check. |
| N90 | L6_NOVEL100 | I. Second-order self-modeling & identity continuity | Unified anomaly caution index | Fuses visceral ledger residuals, unexpected `NE` regime jumps, and boundary collisions into calibrated exploratory braking. | missing | No test calls this check. |
| N91 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Photoperiodic pre-winter fattening | Shortening day-length cue shifts `F-033` rheostatic lipid set-point upward ahead of solar minimum. | missing | No test calls this check. |
| N92 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Ketotic wide-area search transition | Phase-II `β-HB` ketone elevation shifts foraging policy from local exploitation to thrifty wide-area Lévy search. | missing | No test calls this check. |
| N93 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Thermally scheduled NREM remodeling | Concentrates high-cost protein synthesis and morphogenesis inside thermally neutral microclimate windows. | missing | No test calls this check. |
| N94 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Reversible famine cortical down-clocking | Silences high-tier associative spheres (`Level 2/3`) during severe Phase-II/III fasting while keeping `Level 1` foraging/brainstem active (`≥ 35%` ATP save). | missing | No test calls this check. |
| N95 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Hormonal half-life affective bridge | Slow endocrine clearance (`τ = 30–300 s`) bridges aversive/nutritive context across silent intervals at `0` spike cost. | missing | No test calls this check. |
| N96 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Cytokine-potentiated one-trial aversion | Coincident immune fever (`IL-1β`-like surge) amplifies Garcia taste-aversion learning rate `≥ 2×` on novel foods. | missing | No test calls this check. |
| N97 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Deficit-selective NREM replay prioritization | Specific amino-acid or mineral deficiency selectively up-weights NREM replay of patches rich in the missing precursor. | missing | No test calls this check. |
| N98 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Diurnal risk-entropy modulation | Balances high early-window exploration when reserves/light are favorable with conservative refuge return before dusk. | missing | No test calls this check. |
| N99 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Post-absorptive caloric honesty check | Extinguishes preference for sweet zero-enthalpy saccharin-like lures within `≤ 3` post-absorptive bouts (`M018`). | missing | No test calls this check. |
| N100 | L6_NOVEL100 | J. Bioenergetics & physiological state transitions | Salience-ordered terminal memory shedding | Under extreme metabolic triage, sheds low-salience peripheral tags first while preserving core foraging/toxin skills (`≥ 2.0×` retention vs random drop). | missing | No test calls this check. |
| WSE01 | L7_WSE12 | Direct Weight-Space Editing | Typed 10-operator algebra | Every weight-space edit executes exclusively through `WSE-OP01..10` with declared domain, units, norm preconditions, and ATP cost. | missing | No test calls this check. |
| WSE02 | L7_WSE12 | Direct Weight-Space Editing | Tokenless tensor/graph native | Operates directly on `SoA` weight blocks, `structuralMask` bitsets, and 3D coordinates—zero LLM prompts or text tokens. | missing | No test calls this check. |
| WSE03 | L7_WSE12 | Direct Weight-Space Editing | Forward-model delta prediction | Internal world/self model logs predicted behavioral & metabolic `Δ` prior to applying an edit; post-edit calibration error is audited. | missing | No test calls this check. |
| WSE04 | L7_WSE12 | Direct Weight-Space Editing | Norm-matched weight scaling | `WSE-OP01` shifts target behavioral gain significantly (`δ_pair ≥ 0.33`) against a Frobenius-norm-matched random-direction sham edit. | partial | src/assay.c sham leaves the score unchanged by ignoring a channel. Not a norm-matched random edit. |
| WSE05 | L7_WSE12 | Direct Weight-Space Editing | Continuous excitability bias field | `WSE-OP04` paints smooth spatial threshold/gain fields over cortical sheets while keeping rates inside `[0, r_max]`. | missing | No test calls this check. |
| WSE06 | L7_WSE12 | Direct Weight-Space Editing | 3D coordinate & CSR-overlay sculpting | `WSE-OP03/05` updates 3D unit positions, integer delays, and explicit `CSR` delta overlays (when base blocks are procedural). | missing | No test calls this check. |
| WSE07 | L7_WSE12 | Direct Weight-Space Editing | Algebraic VSA / Hopfield relation edit | `WSE-OP06` binds, unbinds, or reweights associative relations in `O(D_lat)` without retraining unrelated stored episodes. | missing | No test calls this check. |
| WSE08 | L7_WSE12 | Direct Weight-Space Editing | Compact `< 16 KB` single-edit diff | Each individual operator application emits a versioned sparse/low-rank delta (`< 16 KB`; vs `< 64 KB` full-creature tick checkpoint in `HW06`). | missing | No test calls this check. |
| WSE09 | L7_WSE12 | Direct Weight-Space Editing | Domain-scoped bit-exact rollback | Reverting an edit restores the exact pre-edit SHA-256 hash within its declared rollback domain (`D_creature`, `D_coupled_patch`, or `D_full_sim`). | missing | No test calls this check. |
| WSE10 | L7_WSE12 | Direct Weight-Space Editing | 3-Tier contractive verification gate | Enforces Tier-0 online `‖W‖_2 ≤ 0.99` + ATP check (`< 0.1 ms`), Tier-1 sleep shadow rollout, and Tier-2 locked non-inferiority (`LCB_95% > -Δ_NI`). | missing | No test calls this check. |
| WSE11 | L7_WSE12 | Direct Weight-Space Editing | Hardware-enforced `Ring-0` immutability | Endogenous `WSE` writes only `Ring-1/2` buffers at booked ATP cost; `Ring-0` (`brainstem, nociception, ledger, harness`) throws on write. | missing | No test calls this check. |
| WSE12 | L7_WSE12 | Direct Weight-Space Editing | Lossless audit log & Tab-17/18 export | Every edit, predicted-vs-realized delta, norm bound, and rollback event streams losslessly to `Tab 15/17` and `.alifebin`/Parquet manifests. | missing | No test calls this check. |
| SOFT01 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | Incompressible hydrostatic coelom | Closed fluid-filled cavity conserving volume (`/ΔV//V_0 < 0.01`) so radial muscle contraction drives axial extension. | done-verified | docs/CHECKS.md pass. rel_area 0.000002 axial 1.181. |
| SOFT02 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | Compliance-scaled XPBD membrane | Viscoelastic cuticle integrated via `α̃ = α / dt²` (`0` Euler `NaN` blowups under `10×` nominal impact velocity). | done-verified | docs/CHECKS.md pass. rel 0.000002 diss 0.009206. |
| SOFT03 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | Pre-stressed biotensegrity web | Continuous tension-cable network + discontinuous compression struts distributing localized impact strain globally. | missing | No test calls this check. |
| SOFT04 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | Mutable catch-state stiffness | Collagen-like rapid compliance modulation (`≥ 10×` stiffness dynamic range) trading low-ATP posture lock against squeeze agility. | missing | No test calls this check. |
| SOFT05 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | Narrow-aperture compression traversal | Compresses cross-section to `≤ 0.55×` resting diameter at booked `ATP + ΔP·dV` cost to traverse crevices blocking rigid clones. | done-verified | docs/CHECKS.md pass. compliant 1 rigid 0. |
| SOFT06 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | First-Law elastic recoil & `E_diss_num` | Stores reversible strain energy in `E_elastic` (`≥ 60%` cyclic return) and books positive XPBD numerical damping strictly to `E_diss_num ≥ 0`. | done-verified | docs/CHECKS.md pass. diss 0.009206 booked 1 sink_reject 1. |
| SOFT07 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | Valved multi-chamber pressure routing | Active inter-chamber sphincters shunt coelomic pressure `P_1..P_k` to extend/curl selected soft lobes independently. | missing | No test calls this check. |
| SOFT08 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | Equal-competence neural spike offload | Once Stage-4 brain is wired, compliant body achieves **`≥ 50%` fewer central spikes/meter at non-inferior speed & failure rate** vs stiffened `α→0` clone. | missing | No test calls this check. |
| SOFT09 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | Conformable soft-pad friction grasp | High-compliance distal pad conforms around irregular stones/food (`≥ 2.0×` contact area & pullout force vs rigid point contact). | missing | No test calls this check. |
| SOFT10 | L8_SOFT40 | A. Hydrostatic skeletons, XPBD viscoelasticity & biotensegrity (SOFT01–SOFT10) | Active buoyancy / density regulation | Adjusts internal gas/lipid ballast to hold depth station in aquatic columns at `≤ 25%` of continuous-swimming fin ATP cost. | missing | No test calls this check. |
| SOFT11 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | Peristaltic retrograde/direct waves | Traveling axial-radial contraction waves propel soft soma through confined burrows and high-friction substrates. | done-verified | docs/CHECKS.md pass. land 1.244 water 0.482 frozen 0.000. |
| SOFT12 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | Low- vs high-Reynolds aquatic modes | Captures non-reciprocal undulatory/ciliary thrust at `Re ≪ 1` and inertial vortex shedding at `Re ≫ 1` under drag laws. | done-verified | docs/CHECKS.md pass. land 1.244 water 0.482 frozen 0.000. |
| SOFT13 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | Sol-gel amoeboid cytoplasmic crawl | Front cortical tension release + rear actomyosin-like squeeze drives protrusion and engulfment on flat substrates. | missing | No test calls this check. |
| SOFT14 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | ATP-gated wet adhesion & suction | Switchable mucus adhesion / pressure-cup suction holds station against fluid shear (`≥ 3.0×` slip threshold vs un-adhered control). | done-verified | docs/CHECKS.md pass. slip 0.900 lesion 0.250. |
| SOFT15 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | Viscoelastic stigmergic slime trails | Secreted mucus modifies local substrate drag (`-20%` follower cost) and carries decaying chemical provenance. | missing | No test calls this check. |
| SOFT16 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | Continuum surface strain & slip sheet | Distributed mechanoreceptor field encodes local stretch `ε`, bending curvature `κ`, normal pressure, and tangential slip. | missing | No test calls this check. |
| SOFT17 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | Membrane puncture leak & coagulation | Sharp hazard breach causes real coelomic `ΔP` drop and nutrient bleed until ATP/protein coagulation seals the aperture. | done-verified | docs/CHECKS.md pass. seal 13 loss 0.060 lesion_loss 0.250. |
| SOFT18 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | Emergency fibrous scar vs blastema | Fast emergency scar seals wounds quickly with `+30%` local stiffness penalty; slow amino-funded blastema restores native compliance. | missing | No test calls this check. |
| SOFT19 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | Deformable-substrate burrow excavation | Displaces granular soil cells at booked mechanical work to construct thermally buffered predator refuges. | missing | No test calls this check. |
| SOFT20 | L8_SOFT40 | B. Continuum locomotion, fluids, adhesion & wound repair (SOFT11–SOFT20) | Hydrodynamic lateral-line wake array | Surface hair-cell gradient detects unseen moving predator/prey dipole wakes at `≥ 4` body lengths in total darkness. | missing | No test calls this check. |
| SOFT21 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Gánti Chemoton 3-cycle polymer closure | Stoichiometrically locks autocatalytic cycle `A`, membrane lipid `T`, and **template polymer `pV_n` (`n ≥ N*` division threshold)**. | partial | Same evidence as M011. |
| SOFT22 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Michaelis-Menten saturating kinetics | All enzymatic & transporter fluxes obey `v = V_max·[S]/(K_m + [S])`, guaranteeing finite rates under bolus loads. | done-verified | docs/CHECKS.md pass. v0 0 v1 1 vsat 9. |
| SOFT23 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Allosteric end-product feedback | Elevated cytosolic `[ATP]/[ADP]` ratio automatically throttles upstream catabolic burn without central neural intervention. | missing | No test calls this check. |
| SOFT24 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Active osmotic pump & lysis boundary | `Na+/K+`-like ATPase counters Donnan osmotic influx; sustained ATP collapse causes cellular swelling and membrane lysis. | done-verified | docs/CHECKS.md pass. rel 0.0000 ph 7.160 lysis 1.600. |
| SOFT25 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Anaerobic lactate & pH buffering | Burst exertion above O2 delivery accumulates `[H+/lactate]`, reducing contractile force until cleared via post-sprint Cori oxidation. | missing | No test calls this check. |
| SOFT26 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Arrhenius `Q10` & thermal denaturation | Reaction and channel rates scale via `Q10` (`~1.8–2.4`) below `T_opt` and suffer steep reversible/irreversible denaturation above `T_max`. | done-verified | docs/CHECKS.md pass. cold 0.616/0.354 hot 0.009/2.000. |
| SOFT27 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Dietary precursor neurotransmitter caps | Essential amino/choline intake bounds synthesis pools for `5-HT`, `DA/NE`, and `ACh`, coupling diet quality to neural gain. | missing | No test calls this check. |
| SOFT28 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Aerobic ROS wear vs antioxidant cost | High mitochondrial oxidative flux generates reactive-oxygen tissue damage mitigated by ATP-costly glutathione/SOD synthesis. | missing | No test calls this check. |
| SOFT29 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Cryptobiotic trehalose vitrification | Pre-drought/freeze bioprotectant synthesis drops metabolic burn to `< 2%` basal while preserving structural + `Fusi` memory state. | missing | No test calls this check. |
| SOFT30 | L8_SOFT40 | C. Wet biochemistry & Gánti Chemoton autopoiesis (SOFT21–SOFT30) | Ordered autophagic famine bridge | Phase-II/III starvation recycles non-vital somatic proteins into amino/ATP pools prior to irreversible Ring-0 organ failure. | missing | No test calls this check. |
| SOFT31 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Yolk-conserved zygote mitotic cleavage | Multi-chamber soma and neural primordia divide from one founder cell strictly funded by maternal yolk `E_stores` (`/ΔE/ < 1e-12`). | missing | No test calls this check. |
| SOFT32 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Steinberg differential cadherin sorting | Cell-type surface-adhesion matrix `J_{αβ}` self-sorts ectoderm, mesoderm, endoderm, and neural progenitors from perturbed starts. | missing | No test calls this check. |
| SOFT33 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Apoptotic lumen & digit sculpting | Programmed cell death carves internal gut/coelom cavities and separates appendage lobes with recycled amino recovery. | missing | No test calls this check. |
| SOFT34 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Mechanotransductive `YAP/TAZ` remodeling | Sustained local tensile/compressive stress upregulates structural fiber deposition along principal load trajectories. | missing | No test calls this check. |
| SOFT35 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Blackiston-assay holometabolous remap | Larval crawler replaces `≥ 80%` somatic muscle/motor edges in pupa yet **retains larval conditioned odor-toxin aversion (`≥ 70%`, Blackiston 2008)**. | missing | No test calls this check. |
| SOFT36 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Ecdysis / molting growth vulnerability | Cuticle-armored morphs must shed stiff outer layer to expand volume, surviving a high-compliance vulnerable post-molt window. | missing | No test calls this check. |
| SOFT37 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Bioelectric `V_mem` regeneration polarity | Gap-junction anterior-posterior voltage gradient directs blastema to regrow head sensors anteriorly and propulsors posteriorly. | missing | No test calls this check. |
| SOFT38 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Stoichiometric facultative endosymbiosis | Maintains internal phototrophic or detox micro-symbionts under First-Law nutrient exchange and host immune regulation. | missing | No test calls this check. |
| SOFT39 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Vascularly linked colonial zooid castes | Budded kin modules remain fluid-coupled and specialize into feeding, propulsion, and reproductive zooids. | missing | No test calls this check. |
| SOFT40 | L8_SOFT40 | D. Multicellular morphogenesis, Blackiston metamorphosis & symbiogenesis (SOFT31–SOFT40) | Closed carcass biogeochemical lysis | Post-mortem soft soma mineralizes `100%` of remaining carbon/nitrogen/enthalpy back into dome `E_detritus` (`/ΔE/ < 1e-12`). | missing | No test calls this check. |
| HW01 | L9_HW24 | A. Memory arenas, explicit byte accounting & zero-allocation loop (HW01–HW06) | Flat Structure-of-Arrays (SoA) arenas | All neuron, synapse, soft-vertex, and chemical states reside in pre-allocated contiguous `TypedArray` arenas (`0` per-synapse heap objects). | done-verified | docs/CHECKS.md pass. alloc_delta 0 ticks 10000. |
| HW02 | L9_HW24 | A. Memory arenas, explicit byte accounting & zero-allocation loop (HW01–HW06) | 10,000-tick zero-allocation & fixed WASM | Profiler verifies **`0` heap allocations, `0` `BigInt` boxes, `0` WASM `memory.grow` calls, and `0` lossless-ring drops** across `10,000` post-warmup ticks. | verified-fail | docs/CHECKS.md fail. native_alloc_delta 0 wasm_runtime 0. |
| HW03 | L9_HW24 | A. Memory arenas, explicit byte accounting & zero-allocation loop (HW01–HW06) | Tiled sparse CSR (`5.25 B/syn` FP16) | Uses tiled `uint16` CSR (`≤ 65,536` units/tile + base table, `5.25 B/syn`) or `uint32` CSR (`9.25 B/syn`); never dense `4N²` at sparse `ρ ≤ 10%`. | missing | No test calls this check. |
| HW04 | L9_HW24 | A. Memory arenas, explicit byte accounting & zero-allocation loop (HW01–HW06) | 32-synapse packed `int4`/`b1.58` + inventory | Packs 32 synapses into `28 B` (`int4 = 0.875 B/syn`) or `19 B` (`b1.58 = 0.594 B/syn`); budgets `+0.40 B/syn` sparse plasticity ring & `CSR` overlay separately. | partial | 19-byte ternary and 28-byte int4 blocks exist. tests cover pack/unpack paths where test_all calls them. Not a measured synapse inventory. |
| HW05 | L9_HW24 | A. Memory arenas, explicit byte accounting & zero-allocation loop (HW01–HW06) | Fixed-capacity circular buffers | Every spike queue, episodic trace, and telemetry channel uses power-of-two ring buffers with explicit overflow policy (`0` unbounded `.push()`). | missing | No test calls this check. |
| HW06 | L9_HW24 | A. Memory arenas, explicit byte accounting & zero-allocation loop (HW01–HW06) | Bounded `< 64 KB` creature XOR checkpoints | Full-organism incremental rollback checkpoints compress via sparse XOR delta to `< 64 KB` (while single `WSE` edits stay `< 16 KB`, `WSE08`). | partial | World snapshot exists. Not a per-creature XOR diff under 64 KB. |
| HW07 | L9_HW24 | B. Algorithmic complexity, stiff chemistry & multirate clocks (HW07–HW12) | `O(N_pop + C_pairs)` broad-phase physics | Uniform spatial hash / BVH bounds broad-phase world collisions and field queries to `O(N_pop + C_pairs)` (`0` unconditional `O(N_pop²)` loops). | missing | No test calls this check. |
| HW08 | L9_HW24 | B. Algorithmic complexity, stiff chemistry & multirate clocks (HW07–HW12) | Integer-guarded `0 ≤ Q ≤ 10` quantum cap | Validates `Number.isInteger(Q) && Q >= 0 && Q <= 10` before allocating `2 * (2 ** Q)` `Float64` entries (`≤ 16 KiB`), preventing `1 << 32 === 1` wraparound. | done-verified | Same evidence as M007. |
| HW09 | L9_HW24 | B. Algorithmic complexity, stiff chemistry & multirate clocks (HW07–HW12) | Event-driven sparse spike rows (`k ≈ 1–4%`) | Gear-1 spike propagation iterates outgoing CSR/packed blocks exclusively for units crossing threshold (`2–8 Hz` biological sparse regime). | missing | No test calls this check. |
| HW10 | L9_HW24 | B. Algorithmic complexity, stiff chemistry & multirate clocks (HW07–HW12) | 5-Gear Deterministic Multirate Scheduler | Runs integer-divided gears (`0.5ms, 5ms, 50ms, 1s, 60s`) with explicit ZOH/flux handoff, achieving `≥ 5×` measured speedup & `< 1%` step-halving drift. | done-verified | docs/CHECKS.md pass. g0 120000 g4 1. |
| HW11 | L9_HW24 | B. Algorithmic complexity, stiff chemistry & multirate clocks (HW07–HW12) | Exponential-Euler & implicit stiff solvers | Integrates linear membrane decay via exact exponential-Euler and stiff nonlinear wet chemistry via bounded backward-Euler/TR-BDF2 (`0` explicit-Euler blowups). | missing | No test calls this check. |
| HW12 | L9_HW24 | B. Algorithmic complexity, stiff chemistry & multirate clocks (HW07–HW12) | Tier-2-only multi-fidelity crowd surrogates | Optional distant-crowd reduced surrogates execute **exclusively in Tier-2 Adaptive Bulk Mode** under deterministic in-world salience schedules (never Tier-1). | missing | No test calls this check. |
| HW13 | L9_HW24 | C. Worker isolation, backend probes & two-tier determinism (HW13–HW18) | Off-main-thread simulation & export workers | Physics, neural batches, and file encoders run in dedicated Workers/threads so UI interaction never stalls `tick()`. | missing | No test calls this check. |
| HW14 | L9_HW24 | C. Worker isolation, backend probes & two-tier determinism (HW13–HW18) | Verified `crossOriginIsolated` + 3-retry SeqLock | Asserts `self.crossOriginIsolated` at startup; Sim->UI `SharedArrayBuffer` uses odd/even `SeqLock` (max `3` reader retries + double-buffer fallback). | missing | No test calls this check. |
| HW15 | L9_HW24 | C. Worker isolation, backend probes & two-tier determinism (HW13–HW18) | Two-Tier determinism + core `exp_det` | Tier-1 CPU/WASM uses core-shipped `exp_det`/`log_det` + `.alifebin` for cross-OS SHA-256 parity; Tier-2 GPU checks preregistered observable distributions. | partial | fsa_exp_det(0) == 1, plus sigmoid and tanh helpers. Not a full minimax libm replacement, and not a two-tier GPU mode. |
| HW16 | L9_HW24 | C. Worker isolation, backend probes & two-tier determinism (HW13–HW18) | `Philox4x32-10` domain-isolated PRNG | 32-bit `Math.imul` `Philox4x32-10` keyed by `(ver, seed, domain, entity, organ, tick, purpose, idx)` isolating `WORLD_EXOG` from `ENTITY_INT`. | done-verified | Same evidence as M002, minus the missing version word. The known answer is locked. |
| HW17 | L9_HW24 | C. Worker isolation, backend probes & two-tier determinism (HW13–HW18) | Capability-probed WebGPU / SIMD kernels | Probes `shader-f16` / SIMD support at boot, selects verified native or unpacked-`f32` software kernels, and logs active backend mode in manifest. | missing | No test calls this check. |
| HW18 | L9_HW24 | C. Worker isolation, backend probes & two-tier determinism (HW13–HW18) | 11-Pool compensated `FP64` ledger worker | Accumulates all enthalpy/mass pools + `E_diss_num ≥ 0` in CPU/WASM `FP64` Kahan-Neumaier state (never truncated to `WGSL f32` or `Q16.16`). | done-verified | Same evidence as M004. |
| HW19 | L9_HW24 | D. Observer independence, contiguous governor & sharded storage (HW19–HW24) | Bounded `≤ 32 KB/fr` sketch + pull telemetry | Streams global `O(1)` sketches every frame and pulls subgraph/raster slices strictly for the active inspector target (`ERR-01` cure). | missing | No test calls this check. |
| HW20 | L9_HW24 | D. Observer independence, contiguous governor & sharded storage (HW19–HW24) | 10,000-tick zero-observer-effect hash gate | CI verifies `10,000` Tier-1 ticks with all 19 UI tabs open + active export + Governor Band-3 forcing match headless SHA-256 bit-for-bit. | missing | No test calls this check. |
| HW21 | L9_HW24 | D. Observer independence, contiguous governor & sharded storage (HW19–HW24) | Contiguous hysteresis Frame-Time Governor | EMA `ms/frame` bands (`<0.70B`, `0.70–0.90B`, `0.90–1.00B`, `>1.00B` of `T_frame(Tier)`) shed render/UI rate only in Tier-1 (`30`-frame hysteresis dwell). | missing | No test calls this check. |
| HW22 | L9_HW24 | D. Observer independence, contiguous governor & sharded storage (HW19–HW24) | Decoupled lossless export + `<500K` XLS shard | Streams raw tensors losslessly to `Parquet`/`HDF5`/`CSV` and shards `.xls`/`.xlsx` workbooks well below Excel's `1,048,576`-row hard limit. | missing | No test calls this check. |
| HW23 | L9_HW24 | D. Observer independence, contiguous governor & sharded storage (HW19–HW24) | Automated Tier-E/L/D/W/C budget smoke gate | CI measures peak resident RAM/VRAM, synaptic events/s, and p99 step latency against declared Hardware Reference Tier ceilings. | missing | No test calls this check. |
| HW24 | L9_HW24 | D. Observer independence, contiguous governor & sharded storage (HW19–HW24) | Non-finite & `85%`-arena watchdog breaker | Traps any `NaN/Inf`, `ΔE_diss_num < -1e-15`, or `> 85%` arena water-mark, writes crash `.alifebin` + manifest, and aborts promotion cleanly. | missing | No test calls this check. |


## Hybrid cube, all 1000 cells

Owner badge is the v3 compatibility label. Substrate column is copied from docs/CUBE.md, which tools/gen_cube.py writes from axis tags. A native tag means the three axes each have some primitive. The cell is not executed.

| cell | model | precision | geometry | owner badge | status | evidence |
| --- | --- | --- | --- | --- | --- | --- |
| X0Y0Z0 | LIF/AdEx SNN | Binary 1-bit | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X1Y0Z0 | Closed-Form CfC | Binary 1-bit | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y0Z0 | Spiking sLTC | Binary 1-bit | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y0Z0 | Mamba / S4 SSM | Binary 1-bit | Metric Vector Sheet | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y0Z0 | Modern Hopfield | Binary 1-bit | Metric Vector Sheet | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y0Z0 | KAN Spline-LUT | Binary 1-bit | Metric Vector Sheet | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z0 | dCaAP 2-Comp | Binary 1-bit | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y0Z0 | Active Inf PC | Binary 1-bit | Metric Vector Sheet | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y0Z0 | VSA / HDC Bind | Binary 1-bit | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y0Z0 | NCA / Chemoton | Binary 1-bit | Metric Vector Sheet | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y1Z0 | LIF/AdEx SNN | Ternary b1.58 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X1Y1Z0 | Closed-Form CfC | Ternary b1.58 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y1Z0 | Spiking sLTC | Ternary b1.58 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y1Z0 | Mamba / S4 SSM | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y1Z0 | Modern Hopfield | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y1Z0 | KAN Spline-LUT | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y1Z0 | dCaAP 2-Comp | Ternary b1.58 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y1Z0 | Active Inf PC | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y1Z0 | VSA / HDC Bind | Ternary b1.58 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y1Z0 | NCA / Chemoton | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y2Z0 | LIF/AdEx SNN | int4 Group | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X1Y2Z0 | Closed-Form CfC | int4 Group | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y2Z0 | Spiking sLTC | int4 Group | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y2Z0 | Mamba / S4 SSM | int4 Group | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y2Z0 | Modern Hopfield | int4 Group | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y2Z0 | KAN Spline-LUT | int4 Group | Metric Vector Sheet | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z0 | dCaAP 2-Comp | int4 Group | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y2Z0 | Active Inf PC | int4 Group | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y2Z0 | VSA / HDC Bind | int4 Group | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y2Z0 | NCA / Chemoton | int4 Group | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y3Z0 | LIF/AdEx SNN | NF4 Quantile | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y3Z0 | Closed-Form CfC | NF4 Quantile | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y3Z0 | Spiking sLTC | NF4 Quantile | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y3Z0 | Mamba / S4 SSM | NF4 Quantile | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y3Z0 | Modern Hopfield | NF4 Quantile | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y3Z0 | KAN Spline-LUT | NF4 Quantile | Metric Vector Sheet | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z0 | dCaAP 2-Comp | NF4 Quantile | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y3Z0 | Active Inf PC | NF4 Quantile | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y3Z0 | VSA / HDC Bind | NF4 Quantile | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y3Z0 | NCA / Chemoton | NF4 Quantile | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y4Z0 | LIF/AdEx SNN | MXFP4 Shared | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y4Z0 | Closed-Form CfC | MXFP4 Shared | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y4Z0 | Spiking sLTC | MXFP4 Shared | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y4Z0 | Mamba / S4 SSM | MXFP4 Shared | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y4Z0 | Modern Hopfield | MXFP4 Shared | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y4Z0 | KAN Spline-LUT | MXFP4 Shared | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y4Z0 | dCaAP 2-Comp | MXFP4 Shared | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y4Z0 | Active Inf PC | MXFP4 Shared | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y4Z0 | VSA / HDC Bind | MXFP4 Shared | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y4Z0 | NCA / Chemoton | MXFP4 Shared | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y5Z0 | LIF/AdEx SNN | int8 Symmetric | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X1Y5Z0 | Closed-Form CfC | int8 Symmetric | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y5Z0 | Spiking sLTC | int8 Symmetric | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y5Z0 | Mamba / S4 SSM | int8 Symmetric | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y5Z0 | Modern Hopfield | int8 Symmetric | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y5Z0 | KAN Spline-LUT | int8 Symmetric | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y5Z0 | dCaAP 2-Comp | int8 Symmetric | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y5Z0 | Active Inf PC | int8 Symmetric | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y5Z0 | VSA / HDC Bind | int8 Symmetric | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y5Z0 | NCA / Chemoton | int8 Symmetric | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y6Z0 | LIF/AdEx SNN | FP8 / MXFP8 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y6Z0 | Closed-Form CfC | FP8 / MXFP8 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y6Z0 | Spiking sLTC | FP8 / MXFP8 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y6Z0 | Mamba / S4 SSM | FP8 / MXFP8 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y6Z0 | Modern Hopfield | FP8 / MXFP8 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y6Z0 | KAN Spline-LUT | FP8 / MXFP8 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y6Z0 | dCaAP 2-Comp | FP8 / MXFP8 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y6Z0 | Active Inf PC | FP8 / MXFP8 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y6Z0 | VSA / HDC Bind | FP8 / MXFP8 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y6Z0 | NCA / Chemoton | FP8 / MXFP8 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y7Z0 | LIF/AdEx SNN | FP16 / BF16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y7Z0 | Closed-Form CfC | FP16 / BF16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y7Z0 | Spiking sLTC | FP16 / BF16 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y7Z0 | Mamba / S4 SSM | FP16 / BF16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y7Z0 | Modern Hopfield | FP16 / BF16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y7Z0 | KAN Spline-LUT | FP16 / BF16 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y7Z0 | dCaAP 2-Comp | FP16 / BF16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y7Z0 | Active Inf PC | FP16 / BF16 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y7Z0 | VSA / HDC Bind | FP16 / BF16 | Metric Vector Sheet | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y7Z0 | NCA / Chemoton | FP16 / BF16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y8Z0 | LIF/AdEx SNN | FP32 / Q16.16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X1Y8Z0 | Closed-Form CfC | FP32 / Q16.16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y8Z0 | Spiking sLTC | FP32 / Q16.16 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y8Z0 | Mamba / S4 SSM | FP32 / Q16.16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y8Z0 | Modern Hopfield | FP32 / Q16.16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y8Z0 | KAN Spline-LUT | FP32 / Q16.16 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y8Z0 | dCaAP 2-Comp | FP32 / Q16.16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y8Z0 | Active Inf PC | FP32 / Q16.16 | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y8Z0 | VSA / HDC Bind | FP32 / Q16.16 | Metric Vector Sheet | [OVER] | partial | docs/CUBE.md substrate=native; owner=[OVER]. Not executed as a creature. |
| X9Y8Z0 | NCA / Chemoton | FP32 / Q16.16 | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y9Z0 | LIF/AdEx SNN | Hetero + StochR | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X1Y9Z0 | Closed-Form CfC | Hetero + StochR | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y9Z0 | Spiking sLTC | Hetero + StochR | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z0 | Mamba / S4 SSM | Hetero + StochR | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y9Z0 | Modern Hopfield | Hetero + StochR | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y9Z0 | KAN Spline-LUT | Hetero + StochR | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z0 | dCaAP 2-Comp | Hetero + StochR | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y9Z0 | Active Inf PC | Hetero + StochR | Metric Vector Sheet | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z0 | VSA / HDC Bind | Hetero + StochR | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y9Z0 | NCA / Chemoton | Hetero + StochR | Metric Vector Sheet | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y0Z1 | LIF/AdEx SNN | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y0Z1 | Closed-Form CfC | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y0Z1 | Spiking sLTC | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y0Z1 | Mamba / S4 SSM | Binary 1-bit | 3D Distance-Delay Wiring | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y0Z1 | Modern Hopfield | Binary 1-bit | 3D Distance-Delay Wiring | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y0Z1 | KAN Spline-LUT | Binary 1-bit | 3D Distance-Delay Wiring | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z1 | dCaAP 2-Comp | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y0Z1 | Active Inf PC | Binary 1-bit | 3D Distance-Delay Wiring | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y0Z1 | VSA / HDC Bind | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y0Z1 | NCA / Chemoton | Binary 1-bit | 3D Distance-Delay Wiring | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y1Z1 | LIF/AdEx SNN | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y1Z1 | Closed-Form CfC | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y1Z1 | Spiking sLTC | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y1Z1 | Mamba / S4 SSM | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y1Z1 | Modern Hopfield | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y1Z1 | KAN Spline-LUT | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y1Z1 | dCaAP 2-Comp | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y1Z1 | Active Inf PC | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y1Z1 | VSA / HDC Bind | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y1Z1 | NCA / Chemoton | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y2Z1 | LIF/AdEx SNN | int4 Group | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y2Z1 | Closed-Form CfC | int4 Group | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y2Z1 | Spiking sLTC | int4 Group | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y2Z1 | Mamba / S4 SSM | int4 Group | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y2Z1 | Modern Hopfield | int4 Group | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y2Z1 | KAN Spline-LUT | int4 Group | 3D Distance-Delay Wiring | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z1 | dCaAP 2-Comp | int4 Group | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y2Z1 | Active Inf PC | int4 Group | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y2Z1 | VSA / HDC Bind | int4 Group | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y2Z1 | NCA / Chemoton | int4 Group | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y3Z1 | LIF/AdEx SNN | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y3Z1 | Closed-Form CfC | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y3Z1 | Spiking sLTC | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y3Z1 | Mamba / S4 SSM | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y3Z1 | Modern Hopfield | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y3Z1 | KAN Spline-LUT | NF4 Quantile | 3D Distance-Delay Wiring | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z1 | dCaAP 2-Comp | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y3Z1 | Active Inf PC | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y3Z1 | VSA / HDC Bind | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y3Z1 | NCA / Chemoton | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y4Z1 | LIF/AdEx SNN | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y4Z1 | Closed-Form CfC | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y4Z1 | Spiking sLTC | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y4Z1 | Mamba / S4 SSM | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y4Z1 | Modern Hopfield | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y4Z1 | KAN Spline-LUT | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y4Z1 | dCaAP 2-Comp | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y4Z1 | Active Inf PC | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y4Z1 | VSA / HDC Bind | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y4Z1 | NCA / Chemoton | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y5Z1 | LIF/AdEx SNN | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y5Z1 | Closed-Form CfC | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y5Z1 | Spiking sLTC | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y5Z1 | Mamba / S4 SSM | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y5Z1 | Modern Hopfield | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y5Z1 | KAN Spline-LUT | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y5Z1 | dCaAP 2-Comp | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y5Z1 | Active Inf PC | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y5Z1 | VSA / HDC Bind | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y5Z1 | NCA / Chemoton | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y6Z1 | LIF/AdEx SNN | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y6Z1 | Closed-Form CfC | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y6Z1 | Spiking sLTC | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y6Z1 | Mamba / S4 SSM | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y6Z1 | Modern Hopfield | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y6Z1 | KAN Spline-LUT | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y6Z1 | dCaAP 2-Comp | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y6Z1 | Active Inf PC | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y6Z1 | VSA / HDC Bind | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y6Z1 | NCA / Chemoton | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y7Z1 | LIF/AdEx SNN | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y7Z1 | Closed-Form CfC | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y7Z1 | Spiking sLTC | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y7Z1 | Mamba / S4 SSM | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y7Z1 | Modern Hopfield | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y7Z1 | KAN Spline-LUT | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y7Z1 | dCaAP 2-Comp | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y7Z1 | Active Inf PC | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y7Z1 | VSA / HDC Bind | FP16 / BF16 | 3D Distance-Delay Wiring | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y7Z1 | NCA / Chemoton | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y8Z1 | LIF/AdEx SNN | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y8Z1 | Closed-Form CfC | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y8Z1 | Spiking sLTC | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y8Z1 | Mamba / S4 SSM | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y8Z1 | Modern Hopfield | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y8Z1 | KAN Spline-LUT | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y8Z1 | dCaAP 2-Comp | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y8Z1 | Active Inf PC | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y8Z1 | VSA / HDC Bind | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y8Z1 | NCA / Chemoton | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y9Z1 | LIF/AdEx SNN | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y9Z1 | Closed-Form CfC | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y9Z1 | Spiking sLTC | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z1 | Mamba / S4 SSM | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y9Z1 | Modern Hopfield | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y9Z1 | KAN Spline-LUT | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z1 | dCaAP 2-Comp | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y9Z1 | Active Inf PC | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z1 | VSA / HDC Bind | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y9Z1 | NCA / Chemoton | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y0Z2 | LIF/AdEx SNN | Binary 1-bit | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y0Z2 | Closed-Form CfC | Binary 1-bit | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y0Z2 | Spiking sLTC | Binary 1-bit | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y0Z2 | Mamba / S4 SSM | Binary 1-bit | Watts-Strogatz Small-World | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y0Z2 | Modern Hopfield | Binary 1-bit | Watts-Strogatz Small-World | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y0Z2 | KAN Spline-LUT | Binary 1-bit | Watts-Strogatz Small-World | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z2 | dCaAP 2-Comp | Binary 1-bit | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y0Z2 | Active Inf PC | Binary 1-bit | Watts-Strogatz Small-World | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y0Z2 | VSA / HDC Bind | Binary 1-bit | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y0Z2 | NCA / Chemoton | Binary 1-bit | Watts-Strogatz Small-World | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y1Z2 | LIF/AdEx SNN | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y1Z2 | Closed-Form CfC | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y1Z2 | Spiking sLTC | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y1Z2 | Mamba / S4 SSM | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y1Z2 | Modern Hopfield | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y1Z2 | KAN Spline-LUT | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y1Z2 | dCaAP 2-Comp | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y1Z2 | Active Inf PC | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y1Z2 | VSA / HDC Bind | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y1Z2 | NCA / Chemoton | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y2Z2 | LIF/AdEx SNN | int4 Group | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y2Z2 | Closed-Form CfC | int4 Group | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y2Z2 | Spiking sLTC | int4 Group | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y2Z2 | Mamba / S4 SSM | int4 Group | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y2Z2 | Modern Hopfield | int4 Group | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y2Z2 | KAN Spline-LUT | int4 Group | Watts-Strogatz Small-World | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z2 | dCaAP 2-Comp | int4 Group | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y2Z2 | Active Inf PC | int4 Group | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y2Z2 | VSA / HDC Bind | int4 Group | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y2Z2 | NCA / Chemoton | int4 Group | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y3Z2 | LIF/AdEx SNN | NF4 Quantile | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y3Z2 | Closed-Form CfC | NF4 Quantile | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y3Z2 | Spiking sLTC | NF4 Quantile | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y3Z2 | Mamba / S4 SSM | NF4 Quantile | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y3Z2 | Modern Hopfield | NF4 Quantile | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y3Z2 | KAN Spline-LUT | NF4 Quantile | Watts-Strogatz Small-World | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z2 | dCaAP 2-Comp | NF4 Quantile | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y3Z2 | Active Inf PC | NF4 Quantile | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y3Z2 | VSA / HDC Bind | NF4 Quantile | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y3Z2 | NCA / Chemoton | NF4 Quantile | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y4Z2 | LIF/AdEx SNN | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y4Z2 | Closed-Form CfC | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y4Z2 | Spiking sLTC | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y4Z2 | Mamba / S4 SSM | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y4Z2 | Modern Hopfield | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y4Z2 | KAN Spline-LUT | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y4Z2 | dCaAP 2-Comp | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y4Z2 | Active Inf PC | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y4Z2 | VSA / HDC Bind | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y4Z2 | NCA / Chemoton | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y5Z2 | LIF/AdEx SNN | int8 Symmetric | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y5Z2 | Closed-Form CfC | int8 Symmetric | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y5Z2 | Spiking sLTC | int8 Symmetric | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y5Z2 | Mamba / S4 SSM | int8 Symmetric | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y5Z2 | Modern Hopfield | int8 Symmetric | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y5Z2 | KAN Spline-LUT | int8 Symmetric | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y5Z2 | dCaAP 2-Comp | int8 Symmetric | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y5Z2 | Active Inf PC | int8 Symmetric | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y5Z2 | VSA / HDC Bind | int8 Symmetric | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y5Z2 | NCA / Chemoton | int8 Symmetric | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y6Z2 | LIF/AdEx SNN | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y6Z2 | Closed-Form CfC | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y6Z2 | Spiking sLTC | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y6Z2 | Mamba / S4 SSM | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y6Z2 | Modern Hopfield | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y6Z2 | KAN Spline-LUT | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y6Z2 | dCaAP 2-Comp | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y6Z2 | Active Inf PC | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y6Z2 | VSA / HDC Bind | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y6Z2 | NCA / Chemoton | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y7Z2 | LIF/AdEx SNN | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y7Z2 | Closed-Form CfC | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y7Z2 | Spiking sLTC | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y7Z2 | Mamba / S4 SSM | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y7Z2 | Modern Hopfield | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y7Z2 | KAN Spline-LUT | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y7Z2 | dCaAP 2-Comp | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y7Z2 | Active Inf PC | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y7Z2 | VSA / HDC Bind | FP16 / BF16 | Watts-Strogatz Small-World | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y7Z2 | NCA / Chemoton | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y8Z2 | LIF/AdEx SNN | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y8Z2 | Closed-Form CfC | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y8Z2 | Spiking sLTC | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y8Z2 | Mamba / S4 SSM | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y8Z2 | Modern Hopfield | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y8Z2 | KAN Spline-LUT | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y8Z2 | dCaAP 2-Comp | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y8Z2 | Active Inf PC | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y8Z2 | VSA / HDC Bind | FP32 / Q16.16 | Watts-Strogatz Small-World | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y8Z2 | NCA / Chemoton | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y9Z2 | LIF/AdEx SNN | Hetero + StochR | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y9Z2 | Closed-Form CfC | Hetero + StochR | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y9Z2 | Spiking sLTC | Hetero + StochR | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z2 | Mamba / S4 SSM | Hetero + StochR | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y9Z2 | Modern Hopfield | Hetero + StochR | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y9Z2 | KAN Spline-LUT | Hetero + StochR | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z2 | dCaAP 2-Comp | Hetero + StochR | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y9Z2 | Active Inf PC | Hetero + StochR | Watts-Strogatz Small-World | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z2 | VSA / HDC Bind | Hetero + StochR | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y9Z2 | NCA / Chemoton | Hetero + StochR | Watts-Strogatz Small-World | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y0Z3 | LIF/AdEx SNN | Binary 1-bit | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y0Z3 | Closed-Form CfC | Binary 1-bit | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y0Z3 | Spiking sLTC | Binary 1-bit | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y0Z3 | Mamba / S4 SSM | Binary 1-bit | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y0Z3 | Modern Hopfield | Binary 1-bit | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y0Z3 | KAN Spline-LUT | Binary 1-bit | Hub-and-Sphere Modular | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z3 | dCaAP 2-Comp | Binary 1-bit | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y0Z3 | Active Inf PC | Binary 1-bit | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y0Z3 | VSA / HDC Bind | Binary 1-bit | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y0Z3 | NCA / Chemoton | Binary 1-bit | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y1Z3 | LIF/AdEx SNN | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y1Z3 | Closed-Form CfC | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y1Z3 | Spiking sLTC | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y1Z3 | Mamba / S4 SSM | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y1Z3 | Modern Hopfield | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y1Z3 | KAN Spline-LUT | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y1Z3 | dCaAP 2-Comp | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y1Z3 | Active Inf PC | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y1Z3 | VSA / HDC Bind | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y1Z3 | NCA / Chemoton | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y2Z3 | LIF/AdEx SNN | int4 Group | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y2Z3 | Closed-Form CfC | int4 Group | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y2Z3 | Spiking sLTC | int4 Group | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y2Z3 | Mamba / S4 SSM | int4 Group | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y2Z3 | Modern Hopfield | int4 Group | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y2Z3 | KAN Spline-LUT | int4 Group | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z3 | dCaAP 2-Comp | int4 Group | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y2Z3 | Active Inf PC | int4 Group | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y2Z3 | VSA / HDC Bind | int4 Group | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y2Z3 | NCA / Chemoton | int4 Group | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y3Z3 | LIF/AdEx SNN | NF4 Quantile | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y3Z3 | Closed-Form CfC | NF4 Quantile | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y3Z3 | Spiking sLTC | NF4 Quantile | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y3Z3 | Mamba / S4 SSM | NF4 Quantile | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y3Z3 | Modern Hopfield | NF4 Quantile | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y3Z3 | KAN Spline-LUT | NF4 Quantile | Hub-and-Sphere Modular | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z3 | dCaAP 2-Comp | NF4 Quantile | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y3Z3 | Active Inf PC | NF4 Quantile | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y3Z3 | VSA / HDC Bind | NF4 Quantile | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y3Z3 | NCA / Chemoton | NF4 Quantile | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y4Z3 | LIF/AdEx SNN | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y4Z3 | Closed-Form CfC | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y4Z3 | Spiking sLTC | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y4Z3 | Mamba / S4 SSM | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y4Z3 | Modern Hopfield | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y4Z3 | KAN Spline-LUT | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y4Z3 | dCaAP 2-Comp | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y4Z3 | Active Inf PC | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y4Z3 | VSA / HDC Bind | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y4Z3 | NCA / Chemoton | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y5Z3 | LIF/AdEx SNN | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y5Z3 | Closed-Form CfC | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y5Z3 | Spiking sLTC | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y5Z3 | Mamba / S4 SSM | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y5Z3 | Modern Hopfield | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y5Z3 | KAN Spline-LUT | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y5Z3 | dCaAP 2-Comp | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y5Z3 | Active Inf PC | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y5Z3 | VSA / HDC Bind | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y5Z3 | NCA / Chemoton | int8 Symmetric | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y6Z3 | LIF/AdEx SNN | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y6Z3 | Closed-Form CfC | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y6Z3 | Spiking sLTC | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y6Z3 | Mamba / S4 SSM | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y6Z3 | Modern Hopfield | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y6Z3 | KAN Spline-LUT | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y6Z3 | dCaAP 2-Comp | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y6Z3 | Active Inf PC | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y6Z3 | VSA / HDC Bind | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y6Z3 | NCA / Chemoton | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y7Z3 | LIF/AdEx SNN | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y7Z3 | Closed-Form CfC | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y7Z3 | Spiking sLTC | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y7Z3 | Mamba / S4 SSM | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y7Z3 | Modern Hopfield | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y7Z3 | KAN Spline-LUT | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y7Z3 | dCaAP 2-Comp | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y7Z3 | Active Inf PC | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y7Z3 | VSA / HDC Bind | FP16 / BF16 | Hub-and-Sphere Modular | [OVER] | missing | docs/CUBE.md substrate=roadmap; owner=[OVER]. Not executed as a creature. |
| X9Y7Z3 | NCA / Chemoton | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y8Z3 | LIF/AdEx SNN | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y8Z3 | Closed-Form CfC | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y8Z3 | Spiking sLTC | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y8Z3 | Mamba / S4 SSM | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y8Z3 | Modern Hopfield | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y8Z3 | KAN Spline-LUT | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y8Z3 | dCaAP 2-Comp | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y8Z3 | Active Inf PC | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y8Z3 | VSA / HDC Bind | FP32 / Q16.16 | Hub-and-Sphere Modular | [OVER] | missing | docs/CUBE.md substrate=roadmap; owner=[OVER]. Not executed as a creature. |
| X9Y8Z3 | NCA / Chemoton | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y9Z3 | LIF/AdEx SNN | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y9Z3 | Closed-Form CfC | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y9Z3 | Spiking sLTC | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z3 | Mamba / S4 SSM | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y9Z3 | Modern Hopfield | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y9Z3 | KAN Spline-LUT | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z3 | dCaAP 2-Comp | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y9Z3 | Active Inf PC | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z3 | VSA / HDC Bind | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y9Z3 | NCA / Chemoton | Hetero + StochR | Hub-and-Sphere Modular | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y0Z4 | LIF/AdEx SNN | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X1Y0Z4 | Closed-Form CfC | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X2Y0Z4 | Spiking sLTC | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X3Y0Z4 | Mamba / S4 SSM | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X4Y0Z4 | Modern Hopfield | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X5Y0Z4 | KAN Spline-LUT | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z4 | dCaAP 2-Comp | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X7Y0Z4 | Active Inf PC | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X8Y0Z4 | VSA / HDC Bind | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X9Y0Z4 | NCA / Chemoton | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X0Y1Z4 | LIF/AdEx SNN | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X1Y1Z4 | Closed-Form CfC | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X2Y1Z4 | Spiking sLTC | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X3Y1Z4 | Mamba / S4 SSM | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X4Y1Z4 | Modern Hopfield | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X5Y1Z4 | KAN Spline-LUT | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y1Z4 | dCaAP 2-Comp | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X7Y1Z4 | Active Inf PC | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X8Y1Z4 | VSA / HDC Bind | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X9Y1Z4 | NCA / Chemoton | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X0Y2Z4 | LIF/AdEx SNN | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y2Z4 | Closed-Form CfC | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y2Z4 | Spiking sLTC | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y2Z4 | Mamba / S4 SSM | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y2Z4 | Modern Hopfield | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y2Z4 | KAN Spline-LUT | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z4 | dCaAP 2-Comp | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y2Z4 | Active Inf PC | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y2Z4 | VSA / HDC Bind | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y2Z4 | NCA / Chemoton | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y3Z4 | LIF/AdEx SNN | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y3Z4 | Closed-Form CfC | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y3Z4 | Spiking sLTC | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y3Z4 | Mamba / S4 SSM | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y3Z4 | Modern Hopfield | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y3Z4 | KAN Spline-LUT | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z4 | dCaAP 2-Comp | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y3Z4 | Active Inf PC | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y3Z4 | VSA / HDC Bind | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y3Z4 | NCA / Chemoton | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y4Z4 | LIF/AdEx SNN | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y4Z4 | Closed-Form CfC | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y4Z4 | Spiking sLTC | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y4Z4 | Mamba / S4 SSM | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y4Z4 | Modern Hopfield | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y4Z4 | KAN Spline-LUT | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y4Z4 | dCaAP 2-Comp | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y4Z4 | Active Inf PC | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y4Z4 | VSA / HDC Bind | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y4Z4 | NCA / Chemoton | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y5Z4 | LIF/AdEx SNN | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y5Z4 | Closed-Form CfC | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y5Z4 | Spiking sLTC | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y5Z4 | Mamba / S4 SSM | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y5Z4 | Modern Hopfield | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y5Z4 | KAN Spline-LUT | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y5Z4 | dCaAP 2-Comp | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y5Z4 | Active Inf PC | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y5Z4 | VSA / HDC Bind | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y5Z4 | NCA / Chemoton | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y6Z4 | LIF/AdEx SNN | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y6Z4 | Closed-Form CfC | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y6Z4 | Spiking sLTC | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y6Z4 | Mamba / S4 SSM | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y6Z4 | Modern Hopfield | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y6Z4 | KAN Spline-LUT | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y6Z4 | dCaAP 2-Comp | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y6Z4 | Active Inf PC | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y6Z4 | VSA / HDC Bind | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y6Z4 | NCA / Chemoton | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y7Z4 | LIF/AdEx SNN | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y7Z4 | Closed-Form CfC | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y7Z4 | Spiking sLTC | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y7Z4 | Mamba / S4 SSM | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y7Z4 | Modern Hopfield | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y7Z4 | KAN Spline-LUT | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y7Z4 | dCaAP 2-Comp | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y7Z4 | Active Inf PC | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y7Z4 | VSA / HDC Bind | FP16 / BF16 | Hyperbolic Tree Manifold | [OVER] | missing | docs/CUBE.md substrate=roadmap; owner=[OVER]. Not executed as a creature. |
| X9Y7Z4 | NCA / Chemoton | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y8Z4 | LIF/AdEx SNN | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y8Z4 | Closed-Form CfC | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y8Z4 | Spiking sLTC | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y8Z4 | Mamba / S4 SSM | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y8Z4 | Modern Hopfield | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y8Z4 | KAN Spline-LUT | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y8Z4 | dCaAP 2-Comp | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y8Z4 | Active Inf PC | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y8Z4 | VSA / HDC Bind | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OVER] | missing | docs/CUBE.md substrate=roadmap; owner=[OVER]. Not executed as a creature. |
| X9Y8Z4 | NCA / Chemoton | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y9Z4 | LIF/AdEx SNN | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y9Z4 | Closed-Form CfC | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y9Z4 | Spiking sLTC | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z4 | Mamba / S4 SSM | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y9Z4 | Modern Hopfield | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y9Z4 | KAN Spline-LUT | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z4 | dCaAP 2-Comp | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y9Z4 | Active Inf PC | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z4 | VSA / HDC Bind | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y9Z4 | NCA / Chemoton | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y0Z5 | LIF/AdEx SNN | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | partial | docs/CUBE.md substrate=native; owner=[EXCL]. Not executed as a creature. |
| X1Y0Z5 | Closed-Form CfC | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X2Y0Z5 | Spiking sLTC | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X3Y0Z5 | Mamba / S4 SSM | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X4Y0Z5 | Modern Hopfield | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X5Y0Z5 | KAN Spline-LUT | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z5 | dCaAP 2-Comp | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X7Y0Z5 | Active Inf PC | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X8Y0Z5 | VSA / HDC Bind | Binary 1-bit | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y0Z5 | NCA / Chemoton | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X0Y1Z5 | LIF/AdEx SNN | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=native; owner=[ADAPT]. Not executed as a creature. |
| X1Y1Z5 | Closed-Form CfC | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X2Y1Z5 | Spiking sLTC | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y1Z5 | Mamba / S4 SSM | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y1Z5 | Modern Hopfield | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y1Z5 | KAN Spline-LUT | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y1Z5 | dCaAP 2-Comp | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X7Y1Z5 | Active Inf PC | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y1Z5 | VSA / HDC Bind | Ternary b1.58 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y1Z5 | NCA / Chemoton | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y2Z5 | LIF/AdEx SNN | int4 Group | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=native; owner=[ADAPT]. Not executed as a creature. |
| X1Y2Z5 | Closed-Form CfC | int4 Group | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X2Y2Z5 | Spiking sLTC | int4 Group | Toroidal / Ring Attractor | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y2Z5 | Mamba / S4 SSM | int4 Group | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y2Z5 | Modern Hopfield | int4 Group | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y2Z5 | KAN Spline-LUT | int4 Group | Toroidal / Ring Attractor | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z5 | dCaAP 2-Comp | int4 Group | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X7Y2Z5 | Active Inf PC | int4 Group | Toroidal / Ring Attractor | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y2Z5 | VSA / HDC Bind | int4 Group | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y2Z5 | NCA / Chemoton | int4 Group | Toroidal / Ring Attractor | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y3Z5 | LIF/AdEx SNN | NF4 Quantile | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y3Z5 | Closed-Form CfC | NF4 Quantile | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y3Z5 | Spiking sLTC | NF4 Quantile | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y3Z5 | Mamba / S4 SSM | NF4 Quantile | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y3Z5 | Modern Hopfield | NF4 Quantile | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y3Z5 | KAN Spline-LUT | NF4 Quantile | Toroidal / Ring Attractor | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z5 | dCaAP 2-Comp | NF4 Quantile | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y3Z5 | Active Inf PC | NF4 Quantile | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y3Z5 | VSA / HDC Bind | NF4 Quantile | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y3Z5 | NCA / Chemoton | NF4 Quantile | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y4Z5 | LIF/AdEx SNN | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y4Z5 | Closed-Form CfC | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y4Z5 | Spiking sLTC | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y4Z5 | Mamba / S4 SSM | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y4Z5 | Modern Hopfield | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y4Z5 | KAN Spline-LUT | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y4Z5 | dCaAP 2-Comp | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y4Z5 | Active Inf PC | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y4Z5 | VSA / HDC Bind | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y4Z5 | NCA / Chemoton | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y5Z5 | LIF/AdEx SNN | int8 Symmetric | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X1Y5Z5 | Closed-Form CfC | int8 Symmetric | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y5Z5 | Spiking sLTC | int8 Symmetric | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y5Z5 | Mamba / S4 SSM | int8 Symmetric | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y5Z5 | Modern Hopfield | int8 Symmetric | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y5Z5 | KAN Spline-LUT | int8 Symmetric | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y5Z5 | dCaAP 2-Comp | int8 Symmetric | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y5Z5 | Active Inf PC | int8 Symmetric | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y5Z5 | VSA / HDC Bind | int8 Symmetric | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y5Z5 | NCA / Chemoton | int8 Symmetric | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y6Z5 | LIF/AdEx SNN | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y6Z5 | Closed-Form CfC | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y6Z5 | Spiking sLTC | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y6Z5 | Mamba / S4 SSM | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y6Z5 | Modern Hopfield | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y6Z5 | KAN Spline-LUT | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y6Z5 | dCaAP 2-Comp | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y6Z5 | Active Inf PC | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y6Z5 | VSA / HDC Bind | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y6Z5 | NCA / Chemoton | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y7Z5 | LIF/AdEx SNN | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y7Z5 | Closed-Form CfC | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y7Z5 | Spiking sLTC | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y7Z5 | Mamba / S4 SSM | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y7Z5 | Modern Hopfield | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y7Z5 | KAN Spline-LUT | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y7Z5 | dCaAP 2-Comp | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y7Z5 | Active Inf PC | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y7Z5 | VSA / HDC Bind | FP16 / BF16 | Toroidal / Ring Attractor | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y7Z5 | NCA / Chemoton | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y8Z5 | LIF/AdEx SNN | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X1Y8Z5 | Closed-Form CfC | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y8Z5 | Spiking sLTC | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y8Z5 | Mamba / S4 SSM | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y8Z5 | Modern Hopfield | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y8Z5 | KAN Spline-LUT | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y8Z5 | dCaAP 2-Comp | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y8Z5 | Active Inf PC | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y8Z5 | VSA / HDC Bind | FP32 / Q16.16 | Toroidal / Ring Attractor | [OVER] | partial | docs/CUBE.md substrate=native; owner=[OVER]. Not executed as a creature. |
| X9Y8Z5 | NCA / Chemoton | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y9Z5 | LIF/AdEx SNN | Hetero + StochR | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X1Y9Z5 | Closed-Form CfC | Hetero + StochR | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y9Z5 | Spiking sLTC | Hetero + StochR | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z5 | Mamba / S4 SSM | Hetero + StochR | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y9Z5 | Modern Hopfield | Hetero + StochR | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y9Z5 | KAN Spline-LUT | Hetero + StochR | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z5 | dCaAP 2-Comp | Hetero + StochR | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y9Z5 | Active Inf PC | Hetero + StochR | Toroidal / Ring Attractor | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z5 | VSA / HDC Bind | Hetero + StochR | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=native; owner=[OK]. Not executed as a creature. |
| X9Y9Z5 | NCA / Chemoton | Hetero + StochR | Toroidal / Ring Attractor | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y0Z6 | LIF/AdEx SNN | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X1Y0Z6 | Closed-Form CfC | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X2Y0Z6 | Spiking sLTC | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X3Y0Z6 | Mamba / S4 SSM | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X4Y0Z6 | Modern Hopfield | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X5Y0Z6 | KAN Spline-LUT | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z6 | dCaAP 2-Comp | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X7Y0Z6 | Active Inf PC | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X8Y0Z6 | VSA / HDC Bind | Binary 1-bit | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X9Y0Z6 | NCA / Chemoton | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | partial | docs/CUBE.md substrate=adapter; owner=[EXCL]. Not executed as a creature. |
| X0Y1Z6 | LIF/AdEx SNN | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X1Y1Z6 | Closed-Form CfC | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X2Y1Z6 | Spiking sLTC | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y1Z6 | Mamba / S4 SSM | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y1Z6 | Modern Hopfield | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y1Z6 | KAN Spline-LUT | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y1Z6 | dCaAP 2-Comp | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X7Y1Z6 | Active Inf PC | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y1Z6 | VSA / HDC Bind | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X9Y1Z6 | NCA / Chemoton | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y2Z6 | LIF/AdEx SNN | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X1Y2Z6 | Closed-Form CfC | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X2Y2Z6 | Spiking sLTC | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y2Z6 | Mamba / S4 SSM | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y2Z6 | Modern Hopfield | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y2Z6 | KAN Spline-LUT | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z6 | dCaAP 2-Comp | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X7Y2Z6 | Active Inf PC | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y2Z6 | VSA / HDC Bind | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X9Y2Z6 | NCA / Chemoton | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y3Z6 | LIF/AdEx SNN | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X1Y3Z6 | Closed-Form CfC | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X2Y3Z6 | Spiking sLTC | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y3Z6 | Mamba / S4 SSM | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y3Z6 | Modern Hopfield | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y3Z6 | KAN Spline-LUT | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z6 | dCaAP 2-Comp | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X7Y3Z6 | Active Inf PC | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y3Z6 | VSA / HDC Bind | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X9Y3Z6 | NCA / Chemoton | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y4Z6 | LIF/AdEx SNN | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X1Y4Z6 | Closed-Form CfC | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X2Y4Z6 | Spiking sLTC | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y4Z6 | Mamba / S4 SSM | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y4Z6 | Modern Hopfield | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y4Z6 | KAN Spline-LUT | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y4Z6 | dCaAP 2-Comp | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X7Y4Z6 | Active Inf PC | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y4Z6 | VSA / HDC Bind | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X9Y4Z6 | NCA / Chemoton | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y5Z6 | LIF/AdEx SNN | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y5Z6 | Closed-Form CfC | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y5Z6 | Spiking sLTC | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y5Z6 | Mamba / S4 SSM | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y5Z6 | Modern Hopfield | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y5Z6 | KAN Spline-LUT | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y5Z6 | dCaAP 2-Comp | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y5Z6 | Active Inf PC | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y5Z6 | VSA / HDC Bind | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y5Z6 | NCA / Chemoton | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y6Z6 | LIF/AdEx SNN | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y6Z6 | Closed-Form CfC | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y6Z6 | Spiking sLTC | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y6Z6 | Mamba / S4 SSM | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y6Z6 | Modern Hopfield | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y6Z6 | KAN Spline-LUT | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y6Z6 | dCaAP 2-Comp | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y6Z6 | Active Inf PC | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y6Z6 | VSA / HDC Bind | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y6Z6 | NCA / Chemoton | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y7Z6 | LIF/AdEx SNN | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y7Z6 | Closed-Form CfC | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y7Z6 | Spiking sLTC | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y7Z6 | Mamba / S4 SSM | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y7Z6 | Modern Hopfield | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y7Z6 | KAN Spline-LUT | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y7Z6 | dCaAP 2-Comp | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y7Z6 | Active Inf PC | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y7Z6 | VSA / HDC Bind | FP16 / BF16 | SE(2)/SE(3) Steerable | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y7Z6 | NCA / Chemoton | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y8Z6 | LIF/AdEx SNN | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y8Z6 | Closed-Form CfC | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y8Z6 | Spiking sLTC | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y8Z6 | Mamba / S4 SSM | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y8Z6 | Modern Hopfield | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y8Z6 | KAN Spline-LUT | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y8Z6 | dCaAP 2-Comp | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y8Z6 | Active Inf PC | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y8Z6 | VSA / HDC Bind | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y8Z6 | NCA / Chemoton | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y9Z6 | LIF/AdEx SNN | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y9Z6 | Closed-Form CfC | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y9Z6 | Spiking sLTC | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z6 | Mamba / S4 SSM | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y9Z6 | Modern Hopfield | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y9Z6 | KAN Spline-LUT | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z6 | dCaAP 2-Comp | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y9Z6 | Active Inf PC | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z6 | VSA / HDC Bind | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y9Z6 | NCA / Chemoton | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y0Z7 | LIF/AdEx SNN | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y0Z7 | Closed-Form CfC | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y0Z7 | Spiking sLTC | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y0Z7 | Mamba / S4 SSM | Binary 1-bit | k-WTA 2% Sparse SDR | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y0Z7 | Modern Hopfield | Binary 1-bit | k-WTA 2% Sparse SDR | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y0Z7 | KAN Spline-LUT | Binary 1-bit | k-WTA 2% Sparse SDR | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z7 | dCaAP 2-Comp | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y0Z7 | Active Inf PC | Binary 1-bit | k-WTA 2% Sparse SDR | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y0Z7 | VSA / HDC Bind | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y0Z7 | NCA / Chemoton | Binary 1-bit | k-WTA 2% Sparse SDR | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y1Z7 | LIF/AdEx SNN | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y1Z7 | Closed-Form CfC | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y1Z7 | Spiking sLTC | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y1Z7 | Mamba / S4 SSM | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X4Y1Z7 | Modern Hopfield | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X5Y1Z7 | KAN Spline-LUT | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y1Z7 | dCaAP 2-Comp | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y1Z7 | Active Inf PC | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y1Z7 | VSA / HDC Bind | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y1Z7 | NCA / Chemoton | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | partial | docs/CUBE.md substrate=adapter; owner=[ADAPT]. Not executed as a creature. |
| X0Y2Z7 | LIF/AdEx SNN | int4 Group | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y2Z7 | Closed-Form CfC | int4 Group | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y2Z7 | Spiking sLTC | int4 Group | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y2Z7 | Mamba / S4 SSM | int4 Group | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y2Z7 | Modern Hopfield | int4 Group | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y2Z7 | KAN Spline-LUT | int4 Group | k-WTA 2% Sparse SDR | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z7 | dCaAP 2-Comp | int4 Group | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y2Z7 | Active Inf PC | int4 Group | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y2Z7 | VSA / HDC Bind | int4 Group | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y2Z7 | NCA / Chemoton | int4 Group | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y3Z7 | LIF/AdEx SNN | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y3Z7 | Closed-Form CfC | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y3Z7 | Spiking sLTC | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y3Z7 | Mamba / S4 SSM | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y3Z7 | Modern Hopfield | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y3Z7 | KAN Spline-LUT | NF4 Quantile | k-WTA 2% Sparse SDR | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z7 | dCaAP 2-Comp | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y3Z7 | Active Inf PC | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y3Z7 | VSA / HDC Bind | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y3Z7 | NCA / Chemoton | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y4Z7 | LIF/AdEx SNN | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y4Z7 | Closed-Form CfC | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y4Z7 | Spiking sLTC | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y4Z7 | Mamba / S4 SSM | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y4Z7 | Modern Hopfield | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y4Z7 | KAN Spline-LUT | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y4Z7 | dCaAP 2-Comp | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y4Z7 | Active Inf PC | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y4Z7 | VSA / HDC Bind | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y4Z7 | NCA / Chemoton | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y5Z7 | LIF/AdEx SNN | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y5Z7 | Closed-Form CfC | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y5Z7 | Spiking sLTC | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y5Z7 | Mamba / S4 SSM | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y5Z7 | Modern Hopfield | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y5Z7 | KAN Spline-LUT | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y5Z7 | dCaAP 2-Comp | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y5Z7 | Active Inf PC | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y5Z7 | VSA / HDC Bind | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y5Z7 | NCA / Chemoton | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y6Z7 | LIF/AdEx SNN | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y6Z7 | Closed-Form CfC | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y6Z7 | Spiking sLTC | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y6Z7 | Mamba / S4 SSM | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y6Z7 | Modern Hopfield | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y6Z7 | KAN Spline-LUT | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y6Z7 | dCaAP 2-Comp | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y6Z7 | Active Inf PC | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y6Z7 | VSA / HDC Bind | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y6Z7 | NCA / Chemoton | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y7Z7 | LIF/AdEx SNN | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y7Z7 | Closed-Form CfC | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y7Z7 | Spiking sLTC | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y7Z7 | Mamba / S4 SSM | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y7Z7 | Modern Hopfield | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y7Z7 | KAN Spline-LUT | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y7Z7 | dCaAP 2-Comp | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y7Z7 | Active Inf PC | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y7Z7 | VSA / HDC Bind | FP16 / BF16 | k-WTA 2% Sparse SDR | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y7Z7 | NCA / Chemoton | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y8Z7 | LIF/AdEx SNN | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X1Y8Z7 | Closed-Form CfC | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y8Z7 | Spiking sLTC | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OVER] | missing | docs/CUBE.md substrate=roadmap; owner=[OVER]. Not executed as a creature. |
| X3Y8Z7 | Mamba / S4 SSM | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y8Z7 | Modern Hopfield | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y8Z7 | KAN Spline-LUT | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y8Z7 | dCaAP 2-Comp | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y8Z7 | Active Inf PC | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y8Z7 | VSA / HDC Bind | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OVER] | partial | docs/CUBE.md substrate=adapter; owner=[OVER]. Not executed as a creature. |
| X9Y8Z7 | NCA / Chemoton | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y9Z7 | LIF/AdEx SNN | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X1Y9Z7 | Closed-Form CfC | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X2Y9Z7 | Spiking sLTC | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z7 | Mamba / S4 SSM | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X4Y9Z7 | Modern Hopfield | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X5Y9Z7 | KAN Spline-LUT | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z7 | dCaAP 2-Comp | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X7Y9Z7 | Active Inf PC | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z7 | VSA / HDC Bind | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X9Y9Z7 | NCA / Chemoton | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | partial | docs/CUBE.md substrate=adapter; owner=[OK]. Not executed as a creature. |
| X0Y0Z8 | LIF/AdEx SNN | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y0Z8 | Closed-Form CfC | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y0Z8 | Spiking sLTC | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y0Z8 | Mamba / S4 SSM | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y0Z8 | Modern Hopfield | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y0Z8 | KAN Spline-LUT | Binary 1-bit | Sleep-Pruned Dynamic Graph | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z8 | dCaAP 2-Comp | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y0Z8 | Active Inf PC | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y0Z8 | VSA / HDC Bind | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y0Z8 | NCA / Chemoton | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y1Z8 | LIF/AdEx SNN | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y1Z8 | Closed-Form CfC | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y1Z8 | Spiking sLTC | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y1Z8 | Mamba / S4 SSM | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y1Z8 | Modern Hopfield | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y1Z8 | KAN Spline-LUT | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y1Z8 | dCaAP 2-Comp | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y1Z8 | Active Inf PC | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y1Z8 | VSA / HDC Bind | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y1Z8 | NCA / Chemoton | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y2Z8 | LIF/AdEx SNN | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y2Z8 | Closed-Form CfC | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y2Z8 | Spiking sLTC | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y2Z8 | Mamba / S4 SSM | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y2Z8 | Modern Hopfield | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y2Z8 | KAN Spline-LUT | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z8 | dCaAP 2-Comp | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y2Z8 | Active Inf PC | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y2Z8 | VSA / HDC Bind | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y2Z8 | NCA / Chemoton | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y3Z8 | LIF/AdEx SNN | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y3Z8 | Closed-Form CfC | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y3Z8 | Spiking sLTC | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y3Z8 | Mamba / S4 SSM | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y3Z8 | Modern Hopfield | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y3Z8 | KAN Spline-LUT | NF4 Quantile | Sleep-Pruned Dynamic Graph | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z8 | dCaAP 2-Comp | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y3Z8 | Active Inf PC | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y3Z8 | VSA / HDC Bind | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y3Z8 | NCA / Chemoton | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y4Z8 | LIF/AdEx SNN | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y4Z8 | Closed-Form CfC | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y4Z8 | Spiking sLTC | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y4Z8 | Mamba / S4 SSM | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y4Z8 | Modern Hopfield | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y4Z8 | KAN Spline-LUT | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y4Z8 | dCaAP 2-Comp | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y4Z8 | Active Inf PC | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y4Z8 | VSA / HDC Bind | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y4Z8 | NCA / Chemoton | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y5Z8 | LIF/AdEx SNN | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y5Z8 | Closed-Form CfC | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y5Z8 | Spiking sLTC | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y5Z8 | Mamba / S4 SSM | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y5Z8 | Modern Hopfield | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y5Z8 | KAN Spline-LUT | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y5Z8 | dCaAP 2-Comp | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y5Z8 | Active Inf PC | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y5Z8 | VSA / HDC Bind | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y5Z8 | NCA / Chemoton | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y6Z8 | LIF/AdEx SNN | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y6Z8 | Closed-Form CfC | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y6Z8 | Spiking sLTC | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y6Z8 | Mamba / S4 SSM | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y6Z8 | Modern Hopfield | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y6Z8 | KAN Spline-LUT | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y6Z8 | dCaAP 2-Comp | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y6Z8 | Active Inf PC | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y6Z8 | VSA / HDC Bind | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y6Z8 | NCA / Chemoton | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y7Z8 | LIF/AdEx SNN | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y7Z8 | Closed-Form CfC | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y7Z8 | Spiking sLTC | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y7Z8 | Mamba / S4 SSM | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y7Z8 | Modern Hopfield | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y7Z8 | KAN Spline-LUT | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y7Z8 | dCaAP 2-Comp | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y7Z8 | Active Inf PC | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y7Z8 | VSA / HDC Bind | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OVER] | missing | docs/CUBE.md substrate=roadmap; owner=[OVER]. Not executed as a creature. |
| X9Y7Z8 | NCA / Chemoton | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y8Z8 | LIF/AdEx SNN | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y8Z8 | Closed-Form CfC | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y8Z8 | Spiking sLTC | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y8Z8 | Mamba / S4 SSM | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y8Z8 | Modern Hopfield | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y8Z8 | KAN Spline-LUT | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y8Z8 | dCaAP 2-Comp | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y8Z8 | Active Inf PC | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y8Z8 | VSA / HDC Bind | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OVER] | missing | docs/CUBE.md substrate=roadmap; owner=[OVER]. Not executed as a creature. |
| X9Y8Z8 | NCA / Chemoton | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y9Z8 | LIF/AdEx SNN | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y9Z8 | Closed-Form CfC | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y9Z8 | Spiking sLTC | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z8 | Mamba / S4 SSM | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y9Z8 | Modern Hopfield | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y9Z8 | KAN Spline-LUT | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z8 | dCaAP 2-Comp | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y9Z8 | Active Inf PC | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z8 | VSA / HDC Bind | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y9Z8 | NCA / Chemoton | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X0Y0Z9 | LIF/AdEx SNN | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y0Z9 | Closed-Form CfC | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y0Z9 | Spiking sLTC | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y0Z9 | Mamba / S4 SSM | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y0Z9 | Modern Hopfield | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y0Z9 | KAN Spline-LUT | Binary 1-bit | Nested Brains-in-Brains | [EXCL] | missing | docs/CUBE.md substrate=roadmap; owner=[EXCL]. Not executed as a creature. |
| X6Y0Z9 | dCaAP 2-Comp | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y0Z9 | Active Inf PC | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y0Z9 | VSA / HDC Bind | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y0Z9 | NCA / Chemoton | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y1Z9 | LIF/AdEx SNN | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y1Z9 | Closed-Form CfC | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y1Z9 | Spiking sLTC | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y1Z9 | Mamba / S4 SSM | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y1Z9 | Modern Hopfield | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y1Z9 | KAN Spline-LUT | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y1Z9 | dCaAP 2-Comp | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y1Z9 | Active Inf PC | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y1Z9 | VSA / HDC Bind | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y1Z9 | NCA / Chemoton | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y2Z9 | LIF/AdEx SNN | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y2Z9 | Closed-Form CfC | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y2Z9 | Spiking sLTC | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y2Z9 | Mamba / S4 SSM | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y2Z9 | Modern Hopfield | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y2Z9 | KAN Spline-LUT | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y2Z9 | dCaAP 2-Comp | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y2Z9 | Active Inf PC | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y2Z9 | VSA / HDC Bind | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y2Z9 | NCA / Chemoton | int4 Group | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y3Z9 | LIF/AdEx SNN | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y3Z9 | Closed-Form CfC | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y3Z9 | Spiking sLTC | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y3Z9 | Mamba / S4 SSM | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y3Z9 | Modern Hopfield | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y3Z9 | KAN Spline-LUT | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y3Z9 | dCaAP 2-Comp | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y3Z9 | Active Inf PC | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y3Z9 | VSA / HDC Bind | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y3Z9 | NCA / Chemoton | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y4Z9 | LIF/AdEx SNN | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y4Z9 | Closed-Form CfC | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y4Z9 | Spiking sLTC | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y4Z9 | Mamba / S4 SSM | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y4Z9 | Modern Hopfield | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y4Z9 | KAN Spline-LUT | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y4Z9 | dCaAP 2-Comp | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y4Z9 | Active Inf PC | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y4Z9 | VSA / HDC Bind | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y4Z9 | NCA / Chemoton | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y5Z9 | LIF/AdEx SNN | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y5Z9 | Closed-Form CfC | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y5Z9 | Spiking sLTC | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y5Z9 | Mamba / S4 SSM | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y5Z9 | Modern Hopfield | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y5Z9 | KAN Spline-LUT | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y5Z9 | dCaAP 2-Comp | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y5Z9 | Active Inf PC | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y5Z9 | VSA / HDC Bind | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y5Z9 | NCA / Chemoton | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y6Z9 | LIF/AdEx SNN | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y6Z9 | Closed-Form CfC | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y6Z9 | Spiking sLTC | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y6Z9 | Mamba / S4 SSM | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y6Z9 | Modern Hopfield | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y6Z9 | KAN Spline-LUT | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y6Z9 | dCaAP 2-Comp | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y6Z9 | Active Inf PC | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y6Z9 | VSA / HDC Bind | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y6Z9 | NCA / Chemoton | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y7Z9 | LIF/AdEx SNN | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y7Z9 | Closed-Form CfC | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y7Z9 | Spiking sLTC | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y7Z9 | Mamba / S4 SSM | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y7Z9 | Modern Hopfield | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y7Z9 | KAN Spline-LUT | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y7Z9 | dCaAP 2-Comp | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y7Z9 | Active Inf PC | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y7Z9 | VSA / HDC Bind | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y7Z9 | NCA / Chemoton | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y8Z9 | LIF/AdEx SNN | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X1Y8Z9 | Closed-Form CfC | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X2Y8Z9 | Spiking sLTC | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X3Y8Z9 | Mamba / S4 SSM | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X4Y8Z9 | Modern Hopfield | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X5Y8Z9 | KAN Spline-LUT | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X6Y8Z9 | dCaAP 2-Comp | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X7Y8Z9 | Active Inf PC | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X8Y8Z9 | VSA / HDC Bind | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X9Y8Z9 | NCA / Chemoton | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | missing | docs/CUBE.md substrate=roadmap; owner=[ADAPT]. Not executed as a creature. |
| X0Y9Z9 | LIF/AdEx SNN | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X1Y9Z9 | Closed-Form CfC | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X2Y9Z9 | Spiking sLTC | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X3Y9Z9 | Mamba / S4 SSM | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X4Y9Z9 | Modern Hopfield | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X5Y9Z9 | KAN Spline-LUT | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X6Y9Z9 | dCaAP 2-Comp | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X7Y9Z9 | Active Inf PC | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X8Y9Z9 | VSA / HDC Bind | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |
| X9Y9Z9 | NCA / Chemoton | Hetero + StochR | Nested Brains-in-Brains | [OK] | missing | docs/CUBE.md substrate=roadmap; owner=[OK]. Not executed as a creature. |


## Errata register, all 160

Every row in the register is marked closed inside the specification documents. That closure is a documentation fix in the spec, not a test in this repository. Substrate status is separate.

| id | spec status | title | status | evidence |
| --- | --- | --- | --- | --- |
| ALF-001 | Closed in v3.0 | Correct the memory chart's arithmetic and units | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-002 | Closed in v3.0 | Define a fair dense-versus-sparse memory comparison | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-003 | Closed in v3.0 | Reconcile packed int4/ternary estimates with the actual block layout | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-004 | Closed in v3.0 | Budget learning and runtime state separately from compressed weights | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-005 | Closed in v3.0 | Specify index widths for large connectomes | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-006 | Closed in v3.0 | Correct TF32's storage claim | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-007 | Closed in v3.0 | Split incompatible precision formats and distinguish weight/state precision | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-008 | Closed in v3.0 | Replace unconditional range and energy guarantees in the precision table | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-009 | Closed in v3.0 | Add backend capability checks for nonstandard and optional numeric formats | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-010 | Closed in v3.0 | Downgrade the cube's categorical stability badges to conditional hypotheses | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-011 | Closed in v3.0 | Remove the scheduler's unproved fixed speedup and FLOP-saving numbers | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-012 | Closed in v3.0 | Do not equate integer-divided scheduling with a symplectic integrator | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-013 | Closed in v3.0 | Qualify CfC and exponential-update stability claims | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-014 | Closed in v3.0 | Specify canonical arithmetic and serialization beyond choosing Q16.16/FP64 | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-015 | Closed in v3.0 | Define GPU equivalence in units and over meaningful horizons | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-016 | Closed in v3.0 | Complete the random-addressing contract | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-017 | Closed in v3.0 | Resolve observer-independent state versus viewport/load-dependent simulation | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-018 | Closed in v3.0 | Separate zero state influence from zero cost and define telemetry consistency | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-019 | Closed in v3.0 | Scope zero-copy transport to the actual shared-memory boundary | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-020 | Closed in v3.0 | Correct the claim of automatic SharedArrayBuffer fallback | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-021 | Closed in v3.0 | Measure allocations separately from net heap growth and GC pauses | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-022 | Closed in v3.0 | Replace worst-case O(N) collision guarantees with a bounded-candidate contract | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-023 | Closed in v3.0 | Define cost variables and stop labeling whole operations O(1) | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-024 | Closed in v3.0 | Correct the JavaScript qubit-allocation example | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-025 | Closed in v3.0 | Bound the entire quantum subsystem and define the MPS approximation | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-026 | Closed in v3.0 | Replace the general O(1) spectral edit check with an explicit bounded guard | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-027 | Closed in v3.0 | Do not treat spectral radius as a universal nonlinear stability guarantee | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-028 | Closed in v3.0 | Replace unconditional tiny-diff bounds with size-dependent limits | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-029 | Closed in v3.0 | Define the thermal/frame governor as a measurable control policy | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-030 | Closed in v3.0 | Label hardware tiers and roofline numbers as targets until measured | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-031 | Closed in v3.0 | Make out-of-memory recovery a bounded preflight/restart contract | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-032 | Closed in v3.0 | Specify bounded telemetry/export backpressure and crash consistency | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-033 | Closed in v3.0 | Validate aliasing and event ordering across coarse clocks | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-034 | Closed in v3.0 | Correct Holm/FDR terminology throughout both PDFs | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-035 | Closed in v3.0 | Replace a universal seed count with an assay-specific power or precision plan | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-036 | Closed in v3.0 | Specify a paired effect estimator instead of treating Cliff's delta as the paired analysis | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-037 | Closed in v3.0 | Declare multiplicity across contrasts, suites and repeated promotions | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-038 | Closed in v3.0 | Separate non-regression from two-sided equivalence and define margins | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-039 | Closed in v3.0 | Restore the distinction among HOT-1, HOT-2 and HOT-3 | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-040 | Closed in v3.0 | Restore omitted GWT-4 and HOT-4 requirements | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-041 | Closed in v3.0 | Label project-specific indicator assays as operationalizations, not verbatim definitions | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-042 | Closed in v3.0 | Clarify the relationship between the PCI-inspired gate and IIT | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-043 | Closed in v3.0 | Specify a reproducible PCI-inspired estimator and defeat noise/rate confounds | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-044 | Closed in v3.0 | Clarify heterogeneous framework categories and dependent rollups | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-045 | Closed in v3.0 | Specify the paradigm behind the lag-1 attentional-blink target | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-046 | Closed in v3.0 | Declare the scope of Michaelis–Menten kinetics as a chosen approximation | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-047 | Closed in v3.0 | Qualify antithetic perfect-adaptation guarantees | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-048 | Closed in v3.0 | Separate energy-ledger accuracy from physically consistent XPBD coupling | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-049 | Closed in v3.0 | Distinguish Q10 scaling from an Arrhenius rate law | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-050 | Closed in v3.0 | Separate lactate, proton balance and fatigue instead of one causal bucket | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-051 | Closed in v3.0 | Correct the Baldwin-effect label on within-life organ remodeling | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-052 | Closed in v3.0 | Make the 3/4 allometric exponent an explicit model hypothesis | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-053 | Closed in v3.0 | Mark biological mechanism hypotheses and species-specific abstractions as such | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-054 | Closed in v3.0 | Define the state manifold and parameter map before claiming a quantum natural gradient | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-055 | Closed in v3.0 | Give topological moods and geometric surprise actual mathematical contracts | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-056 | Closed in v3.0 | Replace claims to recognize pure or quantum randomness with bounded predictability tests | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-057 | Closed in v3.0 | Do not infer signal honesty solely from paying ATP | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-058 | Closed in v3.0 | Test the claimed Markov-blanket partition instead of equating it with a membrane or swarm boundary | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-059 | Closed in v3.0 | Separate invented alien-biology features from empirical claims and give each a transfer protocol | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-060 | Closed in v3.0 | Remove guaranteed noise shrinkage from the NoisyNet row | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-061 | Closed in v3.0 | Scope the claimed optimality of Lévy foraging | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-062 | Closed in v3.0 | Define the target distribution and numerical conditions for Langevin sampling | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-063 | Closed in v3.0 | Distinguish neural branching criticality from ecological coexistence and qualify optimality | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-064 | Closed in v3.0 | Do not equate reconstruction error or precision with calibrated metacognition | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-065 | Closed in v3.0 | Resolve forward dependencies in the strict bottom-up gate order | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-066 | Closed in v3.0 | Unify stage, phase, layer and milestone mappings | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-067 | Closed in v3.0 | Treat the Day-1/Week-4 schedule as an unvalidated illustration | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-068 | Closed in v3.0 | Replace '820 unique mechanisms' with an auditable overlap graph | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-069 | Closed in v3.0 | Give every catalog attribute an executable acceptance contract | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-070 | Closed in v3.0 | Separate universal invariants from optional organism profiles | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-071 | Closed in v3.0 | Make the final sign-off prove its declared scope | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-072 | Closed in v3.0 | Reconcile no-cosmetic-parts testing with redundancy | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-073 | Closed in v3.0 | Add active simple baselines and intervention-matched controls | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-074 | Closed in v3.0 | Identify morphological benefit with a matched body comparison | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-075 | Closed in v3.0 | Define what remembers the future after a replay | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-076 | Closed in v3.0 | Separate parameter rollback from world-state rewind | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-077 | Closed in v3.0 | Specify ring protection as authority over all edit paths | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-078 | Closed in v3.0 | Define reversible edit records and concurrent-update semantics | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-079 | Closed in v3.0 | Add an explicit learned forward-model acceptance milestone | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-080 | Closed in v3.0 | Replace static-scanner proof claims with layered isolation tests | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-081 | Closed in v3.0 | Define originality scope and provenance without claiming automatic proof | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-082 | Closed in v3.0 | Separate protected final evaluation from reusable regression seeds | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-083 | Closed in v3.0 | Make pass status conditional on revision and retain failures | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-084 | Closed in v3.0 | Use gate-specific evidence instead of four-arm behavioral tests for every requirement | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-085 | Closed in v3.0 | Repair stale layer and guard cross-references | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-086 | Closed in v3.0 | Distinguish valid Git worktrees from broken copied pointers | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-087 | Closed in v3.0 | Operationalize open-endedness as bounded evidence | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-088 | Closed in v3.0 | Distinguish within-life learning, inheritance and population selection | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-089 | Closed in v3.0 | Separate editorial audit history from verified implementation results | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-090 | Closed in v3.0 | Add a traceable source and assumption register for scientific and performance claims | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-091 | Closed in v3.0 | Correct the claimed cube pagination to match the rendered PDF | missing | Spec text is closed. This repo does not re-execute the closure check. |
| ALF-092 | Closed in v3.0 | Give cube compatibility statuses a non-color encoding | missing | Spec text is closed. This repo does not re-execute the closure check. |
| MD-A01 | Closed in v3.0 | Strict Tier-1 Render-Only Governor & Fixed-Mesh Rule | missing | Spec text is closed. This repo does not re-execute the closure check. |
| MD-C01 | Closed in v3.0 | Replace 'Holm-Bonferroni FDR / q-value' with Exact Wilcoxon + Holm FWER + Power Plan | missing | Spec text is closed. This repo does not re-execute the closure check. |
| MD-F01 | Closed in v3.0 | Disjoint Global ID Prefixes & Verified Internal References | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-096 | Closed in v3.1-Omega | Wire all 38 previously unwired Macro FM alerts in YAML | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-097 | Closed in v3.1-Omega | Build executable unbiased multi-island ALife & Castration simulator | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-098 | Closed in v3.1-Omega | Remove stealth_evasion mutational drift bias in simulator | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-099 | Closed in v3.1-Omega | Model non-linear 13x13 pairwise castration compounding | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-100 | Closed in v3.1-Omega | Author 6-Branch x 5-Epoch Feral Cosmic Fate Chronicles & governing math | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-101 | Closed in v3.1-Omega | Generate SHA-256 checksum manifests covering entire package | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-102 | Closed in v3.1-Omega | Bake all 17 Clean-Slate v3.0 files from I: Drive into Z: Omega Package without consolidation | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-103 | Closed in v3.1-Omega | Embed Kahan-Neumaier 11-Pool FP64 Conservation inside live Python simulator | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-104 | Closed in v3.1-Omega | Upgrade live empirical cohorts to N=24 locked paired seeds + exact paired Wilcoxon + Holm FWER | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-105 | Closed in v3.1-Omega | Wire and execute all 5 v3.0 Anti-LARP Negative Mutants in simulator & YAML | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-106 | Closed in v3.1-Omega | Wire all 36 Clean-Slate v3.0 Forensic Triage Guards into ALifeOps YAML alongside 42 Macro FMs | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-107 | Closed in v3.1-Omega | Add SIM07 (Ring-0 WSE-12) & SIM08 (Starter Cube sLTC+XPBD) empirical cohorts | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-108 | Closed in v3.1-Omega | Extend benchmark-suite-schema.json with v3_clean_slate_verification block | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-109 | Closed in v3.1-Omega | Enrich all 14 Omega CSVs + 3 v3.0 CSVs (938 checks, 1000 cube cells, 115 errata) with mutual IDs | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-110 | Closed in v3.1-Omega | Fuse complete Omega v3.1 payload into Master-Spec.{json,yaml,xml,txt} | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-111 | Closed in v3.1-Omega | Preserve Models 1-14 SVGs and synthesize 6 new Omega SVG Models 15-20 | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-112 | Closed in v3.1-Omega | Upgrade Omega HTML5 Observatory from 11 -> 17 tabs with Cube, Substrates, 938 Checks & 20 SVGs | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-113 | Closed in v3.1-Omega | Upgrade Omega XLSX/XLS (18 sheets) + v3.0 Master XLSX/XLS (11 sheets) + Cube XLSX (13 sheets) | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-114 | Closed in v3.1-Omega | Re-render upgraded Framework & Blueprint PDFs + new Omega Master Dossier PDF | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-115 | Closed in v3.1-Omega | Preserve strict 0/825 U+2611 policy, expand CIT-01..30 & link 150 Lean 4 native engine proofs | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-116 | Closed in v3.2-Omega | Fix zero-firing Ring-0 guard counter in SIM07/SIM08 simulator | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-117 | Closed in v3.2-Omega | Eliminate discrete-cohort blindspot via 11-point continuous Restraint Gradient Sweep | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-118 | Closed in v3.2-Omega | Fix 6 right-edge text overflows detected in MODEL-17 SVG | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-119 | Closed in v3.2-Omega | Close 7 missing XML fusion child blocks vs JSON/YAML Master Spec | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-120 | Closed in v3.2-Omega | Eliminate all stale v2.1, 110-item, 359-record, 6-cohort & unqualified 42/42 strings | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-121 | Closed in v3.2-Omega | Render V3_Governance_Mapping in Checklist, v3 OOM cols, Ring-0 preset & SIM08/4-Engine Radar | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-122 | Closed in v3.2-Omega | Author 24-row Quantitative Gradients, Safety Margins & Phase Spectrums Matrix | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-123 | Closed in v3.2-Omega | Author 36-row Multi-Layer (L0-L10), Taxonomy & Paradigm Comparative Contrast Matrix | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-124 | Closed in v3.2-Omega | Author 30-row Adjacent-Possible, Cross-Substrate Corridor & Adjacent-Discipline Matrix | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-125 | Closed in v3.2-Omega | Add MODEL-21 (Live 11-Pt Gradient Sweep) & MODEL-22 (Substrate Adjacency & Layer Contrast) | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-126 | Closed in v3.2-Omega | Expand Observatory from 17 -> 19 Tabs adding Gradients/Margins (Tab 18) & Contrasts/Adjacents (Tab 19) | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-127 | Closed in v3.2-Omega | Author Report 07 synthesizing Comparative Contrasts, Gradients, Margins, Adjacents & Audit | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-128 | Closed in v3.2-Omega | Upgrade Omega XLSX/XLS to 21 sheets (8 charts) & v3 Master XLSX/XLS to 14 sheets | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-129 | Closed in v3.2-Omega | Expand Auditor from 12 -> 15 Gates adding Stale-Drift, SVG Bounds, Link Check & Chrome Runtime | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-130 | Closed in v3.2-Omega | Expand bibliography to CIT-01..35, expand closures to 130/130 & mirror verified v3.2 to I: | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-131 | Closed in v3.3-Omega | Synchronize zero-hardcode ALifeOps live receipts (OVBS-52=92.05, 244 Pure Lean 4, Omega v5.1.0, Noetic v2.0.0 13/13 CS-v3 Gates, Asmodensius 77/77 ctest 24C+RTX GPU) across entire stack | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-132 | Closed in v3.3-Omega | Eliminate all 32 SHA-256 mismatches detected by Probe 9 between Z: and I: Master Folder Build | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-133 | Closed in v3.3-Omega | Scrub old Pass-3 numbers (83.96, 85.50, 53.74, 84.42, 2.219e-16) from Reports 01/05, CSV 14 & Master Specs | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-134 | Closed in v3.3-Omega | Strengthen razor-thin SIM08 p_Holm=0.0451 margin to Clean-Slate P6 medium-suite N=48 power | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-135 | Closed in v3.3-Omega | Run paired Ring-0 Hardware ACL continuous gradient sweep (132 runs) contrasting against Behavioral sweep | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-136 | Closed in v3.3-Omega | Execute 100 live conserved runs mapping 2D multiplicative Siloing x Minimizing collapse surface | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-137 | Closed in v3.3-Omega | Formalize directed propagation & decoupling buffers across every pair (L0..L10 x L0..L10) | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-138 | Closed in v3.3-Omega | Score all 15 physical/synthetic substrate families across 14 quantitative spectrum axes | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-139 | Closed in v3.3-Omega | Unify all DIL/CNF/FM-DIL/FM-CNF trade-offs into explicit Pareto-optimal engineering frontiers | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-140 | Closed in v3.3-Omega | Add MODEL-23 (11x11 Layer Impedance & Pareto) & MODEL-24 (15-Substrate Spectrum & 2D Phase Surface) | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-141 | Closed in v3.3-Omega | Add Tab 20 (11x11 Layer Heatmap + 20 Pareto) & Tab 21 (15-Substrate Scorecard + 5x5 2D Surface) | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-142 | Closed in v3.3-Omega | Sync all 3 new Pass-5 matrices + dual sweeps + 2D surface across all 5 Excel workbooks & 4 Master Specs | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-143 | Closed in v3.3-Omega | Write Report 08 synthesizing 11x11 couplings, 15 substrates, 20 Pareto frontiers, 748 runs & CIT-36..40 | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-144 | Closed in v3.3-Omega | Add CSV Telemetry FK Audit (Gate 15), PDF pypdf Hygiene (Gate 16), Chrome Interactive Stress (Gate 17) & Z==I (Gate 18) | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-145 | Closed in v3.3-Omega | Update simulator substrate_id to unified_v3_3_omega_fp64_11pool_sim and verify 0 U+2611 across all 3 PDFs | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-146 | Closed in v3.5-Omega | Replace all unformed corporate LLC label references with factual 'Alexander Stephen Donahue (Independent Researcher, Spokane, WA, USA)' matching ORCID 0009-0006-8168-9648 | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-147 | Closed in v3.5-Omega | Fix broken sum '42+62+72+48 = 240' (actually 224) by including Asmodensius-Native's 20 theorems (5-engine = 244) + 50 local package = 280 Pure Lean 4 | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-148 | Closed in v3.5-Omega | Synchronize all 105 stale '4-Engine' and 'WRITER.lock RO' strings to LIVE 5-Engine / 7-Repo ecosystem receipts | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-149 | Closed in v3.5-Omega | Add explicit 7th P8 submetric tuple in submetric_pools so BM-FRL-07 maps to Asmodensius refusal/book gate instead of wrapping onto BM-FRL-01 | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-150 | Closed in v3.5-Omega | Prevent Windows CP1252 decode crashes when capturing non-ASCII stdout/stderr in scripts | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-151 | Closed in v3.5-Omega | Compress Chrome vector PDFs losslessly via pypdf (5.54 -> 2.33 MB, 100% text parity) and gitignore 8.76 MB local ZIP bundle | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-152 | Closed in v3.5-Omega | Screen all 1,900 Mega-Atlas v2.8.0 problems against the 7-Repo ALife ecosystem and publish 25-row non-retirement crosswalk | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-153 | Closed in v3.5-Omega | Formalize OVBS-52 weights/bounds/annihilation, Cube/825/244/280 partitions, Ring-0 ACL non-interference, Pareto order & NonVacuity in Lean 4.35.0 | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-154 | Closed in v3.5-Omega | Add complete GitHub governance, VERSION, CC-BY-4.0 + Apache-2.0 dual licenses, CITATION.cff, repo.yaml, justfile, CLAIMS/LIMITATIONS/REPLICATION, CI & docs/ | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-155 | Closed in v3.5-Omega | Write Tectonic amsart white paper with 4 vector PDF figures, Claims Ledger, Statement-Fidelity Matrix, Mega-Atlas audit & AI/CRediT disclosures | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-156 | Closed in v3.5-Omega | Implement reference/ovbs52_oracle.py, tests/ pytest + 2,000-case differential suite & scripts/run_mutation_audit.py | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-157 | Closed in v3.5-Omega | Add .zenodo.json, croissant.json, ro-crate-metadata.json, INDEX.md, llms.txt, llms-full.txt, CHECKSUMS.sha256, data/MANIFEST.sha256 & social-preview.png | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-158 | Closed in v3.5-Omega | Fix CLAUDE.md missing @AGENTS.md import, add GEMINI.md (@./AGENTS.md) & .cursor/rules/build-standard.mdc | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-159 | Closed in v3.5-Omega | Wire csv/21 (Mega-Atlas 25-row crosswalk), 160/160 closed audits, 45 citations, and dynamic file counts across all formats | missing | Spec text is closed. This repo does not re-execute the closure check. |
| OMG-160 | Closed in v3.5-Omega | Run full 22-gate auditor, clean-room arXiv compile, Chrome 22-tab stress, pytest, Lean 4.35, Audit-Repo.ps1 100%, and mirror atomically to I: | missing | Spec text is closed. This repo does not re-execute the closure check. |


## Forensic triage, 36

| id | title | status | evidence |
| --- | --- | --- | --- |
| PRB-01 | Rigid-Sphere Embodiment Gap | missing | No runtime alert for this hazard. |
| PRB-02 | Missing Wet Autopoietic Core | missing | No runtime alert for this hazard. |
| PRB-03 | Missing Sensorimotor Forward Model | missing | No runtime alert for this hazard. |
| PRB-04 | No Metamorphosis / Cell Sorting | missing | No runtime alert for this hazard. |
| PRB-05 | Missing Sham & Passive Controls | missing | No runtime alert for this hazard. |
| PRB-06 | Unseparated Weight vs Plasticity RAM | missing | No runtime alert for this hazard. |
| ISS-01 | SharedArrayBuffer Origin Isolation | missing | No runtime alert for this hazard. |
| ISS-02 | Mobile/Laptop Thermal Throttling | missing | No runtime alert for this hazard. |
| ISS-03 | Spreadsheet 1,048,576-Row Ceiling | missing | No runtime alert for this hazard. |
| ISS-04 | Multi-Artifact Specification Drift | missing | No runtime alert for this hazard. |
| ISS-05 | Lossy UI Ring vs Lossless Audit | missing | No runtime alert for this hazard. |
| ISS-06 | Broken Git Worktree Provenance | missing | No runtime alert for this hazard. |
| DIL-01 | Continuum FEM Fidelity vs Evo Speed | missing | No runtime alert for this hazard. |
| DIL-02 | Cross-OS Bit-Exactness vs GPU Speed | missing | No runtime alert for this hazard. |
| DIL-03 | Open-Ended Speciation vs Fixed Floors | missing | No runtime alert for this hazard. |
| DIL-04 | Compact Indirect GRN vs Mutational Lethality | missing | No runtime alert for this hazard. |
| DIL-05 | Per-Agent Retina/Cochlea vs Crowd Scale | missing | No runtime alert for this hazard. |
| DIL-06 | Live Hardware Sensors vs Repeatability | missing | No runtime alert for this hazard. |
| ERR-01 | 24 GB/s Naive Live Synapse Streaming | missing | No runtime alert for this hazard. |
| ERR-02 | Full 825-Suite Per Online WSE Edit | missing | No runtime alert for this hazard. |
| ERR-03 | Underpowered & Mislabeled FDR Stats | missing | No runtime alert for this hazard. |
| ERR-04 | Z-Blind 2D Cube Compatibility | missing | No runtime alert for this hazard. |
| ERR-05 | Shared PRNG & World-Entity Coupling | missing | No runtime alert for this hazard. |
| ERR-06 | Circular Parameter Count & Exact-Φ Claims | missing | No runtime alert for this hazard. |
| BUG-01 | Cross-OS libm Transcendental ULP Drift | missing | No runtime alert for this hazard. |
| BUG-02 | Explicit Euler Soft-Spring Explosion & Free Energy | missing | No runtime alert for this hazard. |
| BUG-03 | FP32 Small-Addend Absorption in Ledger | missing | No runtime alert for this hazard. |
| BUG-04 | JS 32-Bit Shift Wraparound (`1 << 32 === 1`) | missing | No runtime alert for this hazard. |
| BUG-05 | Per-Tick Closures, BigInt Box & WASM Grow | missing | No runtime alert for this hazard. |
| BUG-06 | Lesion Toggle Resurrecting Pruned Wires | missing | No runtime alert for this hazard. |
| CNF-01 | Epistemic Curiosity vs Starvation Urgency | missing | No runtime alert for this hazard. |
| CNF-02 | In-Life WSE Surgery vs Autonomic Survival | missing | No runtime alert for this hazard. |
| CNF-03 | Cuticle Armor Stiffening vs Squeeze/Speed | missing | No runtime alert for this hazard. |
| CNF-04 | Fast Hebbian LTP vs Recurrent Runaway | missing | No runtime alert for this hazard. |
| CNF-05 | Exotic Field Senses vs Anti-LARP Physics | missing | No runtime alert for this hazard. |
| CNF-06 | Concurrent Multi-Organ State Write Races | missing | No runtime alert for this hazard. |


## Master tabs, 19

| id | name | status | evidence |
| --- | --- | --- | --- |
| Tab 01 | Executive Overview & Vital Signs | missing | No UI. |
| Tab 02 | 2D / 3D Biosphere & Field Map | missing | No UI. |
| Tab 03 | Soft Body, Strain & Morphology | missing | No UI. |
| Tab 04 | Live Brain Activity & Wave Sheet | missing | No UI. |
| Tab 05 | 3D Connectome & Precision Inspector | missing | No UI. |
| Tab 06 | Omnimodal Sensorium & Efference | missing | No UI. |
| Tab 07 | Chemoton & 11-Pool First-Law Sankey | missing | No UI. |
| Tab 08 | Memory, Hopfield & Sleep Replay | missing | No UI. |
| Tab 09 | Global Workspace, HOT & Geodesic Plan | missing | No UI. |
| Tab 10 | Affective Interior & Neuromodulators | missing | No UI. |
| Tab 11 | Genome, GRN, Ontogeny & Metamorphosis | missing | No UI. |
| Tab 12 | Social Graph, Culture & Trophic Web | missing | No UI. |
| Tab 13 | 9-Suite Statistical Benchmark Runner | missing | No UI. |
| Tab 14 | Multi-Arm & Lineage Trajectory Diff | missing | No UI. |
| Tab 15 | Forensic P / I / D / E / B / C Console | missing | No UI. |
| Tab 16 | Deterministic Time-Machine & `.alifebin` | missing | No UI. |
| Tab 17 | Interactive Perturbation & WSE Lab | missing | No UI. |
| Tab 18 | Lossless Sharded Data Exporter | missing | No UI. |
| Tab 19 | Hardware, Arena & Governor Profiler | missing | No UI. |


## Weight-space operators and the 75 substrates

| id | name | status | evidence |
| --- | --- | --- | --- |
| WSE-OP01 | SetWeight / ScaleBlock | missing | No WSE operator. |
| WSE-OP02 | Prune / Grow | missing | No WSE operator. |
| WSE-OP03 | Rewire | missing | No WSE operator. |
| WSE-OP04 | PaintBiasField / ShiftBias | missing | No WSE operator. |
| WSE-OP05 | Move / ReEmbed | missing | No WSE operator. |
| WSE-OP06 | Bind / Unbind / Reweight | missing | No WSE operator. |
| WSE-OP07 | Requantise | missing | No WSE operator. |
| WSE-OP08 | Constrain | missing | No WSE operator. |
| WSE-OP09 | Merge / Split / Graft | missing | No WSE operator. |
| WSE-OP10 | Freeze / Unfreeze | missing | No WSE operator. |
| X1Y2Z1 | CfC × int4 Group × 3D Distance-Delay | missing | Starter triple is not a built creature. |
| X2Y1Z2 | sLTC × Ternary b1.58 × Small-World | missing | Starter triple is not a built creature. |
| X4Y5Z7 | Modern Hopfield × int8 × 2% k-WTA SDR | missing | Starter triple is not a built creature. |
| X7Y7Z3 | Active-Inf PC × FP16/BF16 × Hub-Sphere | missing | Starter triple is not a built creature. |
| X9Y8Z1 | NCA/Chemoton × FP32/Q16.16 × 3D Local | missing | Starter triple is not a built creature. |
| PM01 | Sub-1-bit VQ Codebook Weights | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM02 | Binary Weights (+1 / -1) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM03 | Ternary (BitNet b1.58: {-1,0,+1}) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM04 | int2 / int3 Group-Scaled | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM05 | int4 Symmetric/Asymmetric Group | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM06 | NF4 (4-bit NormalFloat LUT) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM07 | FP4 (OCP E2M1 Microfloat) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM08 | MXFP4 (32-elem + E8M0 shared exp) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM09 | int6 / FP6 (E3M2 / E2M3) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM10 | int8 / Q0.7 Symmetric Integer | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM11 | FP8 E4M3 (4 exp, 3 mantissa) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM12 | FP8 E5M2 (5 exp, 2 mantissa) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM13 | MXFP8 (32-elem + E8M0 shared exp) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM14 | FP16 (IEEE-754 binary16) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM15 | BF16 (bfloat16: 8 exp, 7 mant) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM16 | TF32 (19-bit TensorCore math mode) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM17 | FP32 / Q16.16 Fixed-Point State | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM18 | FP64 + Kahan-Neumaier Compensation | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM19 | Posit8 / Posit16 Tapered Float | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM20 | Logarithmic Number System (LNS) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM21 | [Modifier] Keyed Stochastic Rounding | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM22 | Block Floating Point (BFP-8/4) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM23 | [Model] Noisy Analog / Drift Channel | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM24 | [Coding] Sparse AER Spike Events | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| PM25 | [Policy] Heterogeneous Multi-Precision | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF01 | Spiking Neural Networks (LIF / Izhikevich / AdEx) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF02 | Liquid Time-Constant (LTC) ODE Networks | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF03 | Closed-Form Continuous-Time (CfC) Networks | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF04 | Spiking Liquid Time-Constant (sLTC, Vanhalle & Gielen 2025) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF05 | Liquid State / Echo-State Reservoirs (LSM / FORCE) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF06 | Structured State-Space Models (S4 / Diagonal Linear RNN) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF07 | Selective State-Space (Mamba-style Input-Gated SSM) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF08 | Latent Predictive World Models (RSSM / JEPA) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF09 | Modern Continuous Hopfield Associative Memory | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF10 | Kolmogorov-Arnold Spline/LUT Networks (KAN) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF11 | Continuous Neural ODEs / Langevin Neural SDEs | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF12 | Developmental Hypernetworks / Coordinate CPPNs | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF13 | Sparse Top-k Mixture-of-Experts (MoE Specialist Router) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF14 | Neural Cellular Automata (NCA) & Chemoton Tissue Grids | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF15 | Hierarchical Predictive Coding / Active Inference | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF16 | Multi-Compartment Apical-Basal Dendritic Units (dCaAP) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF17 | Three-Factor Eligibility + BTSP Plateau Plasticity | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF18 | Constant-Memory Gated Recurrence (xLSTM / RWKV-lite) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF19 | Part-Whole Pose Capsule / Frame Networks | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF20 | Message-Passing Graph Neural Networks (Morphology GNN) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF21 | Energy-Based Settling Networks (Ising / Equilibrium) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF22 | 2-Step Consistency / Flow-Matching Motor Policies | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF23 | Hyperdimensional / Vector-Symbolic Algebras (VSA / MAP) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF24 | Event-Driven Address-Event Neuromorphic Cores (AER) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| MF25 | Multi-Scale Frankenstein Organ Hybrids | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW01 | Typed Metric Vector Spaces | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW02 | Bilateral / Radial Group-Symmetric Wiring | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW03 | Clifford (Geometric) Algebra Rotors | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW04 | Hyperbolic (Poincaré / Lorentz) Manifolds | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW05 | Spherical & Toroidal Phase Manifolds | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW06 | Contractive Induced-Norm Manifolds (`‖W‖_2 ≤ 0.99`) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW07 | 3D Distance-Delay Tissue Wiring | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW08 | Watts-Strogatz Small-World Connectomes | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW09 | Scale-Free Rich-Club Hub Networks | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW10 | Hub-and-Sphere Modular Bottlenecks | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW11 | Recursive L-System Vascular & Axonal Trees | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW12 | Persistent Homology (Betti-0/1/2 Signatures) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW13 | SE(2) / SE(3) Equivariant Steerable Kernels | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW14 | Cellular Sheaf Consensus Maps | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW15 | Sinkhorn Optimal-Transport Somatotopy | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW16 | Corecursive Stream Coalgebra Interfaces | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW17 | Decursive Self-Deduplication (DSD) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW18 | Juvenile Overproduction & Sleep Pruning | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW19 | Amari Mexican-Hat Neural & Morphogen Fields | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW20 | Holographic Reduced Representations (HRR) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW21 | Continuous Attractor Bump Sheets (Ring / Hex) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW22 | k-WTA Sparse Distributed Representations (2% SDR) | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW23 | Ramon-y-Cajal Wiring-Volume Minimization | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW24 | Simplicial / Hypergraph Triadic Couplings | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |
| GW25 | Nested Brains-Within-Brains + Typed S2S Bridges | missing | Listed in the spec. Execution, if any, is the cube primitive of the same family, which is not this row's contract. |


## Omega fusion lists

FTL_MASTER_PACKAGE was not in the notes folder. The fusion block inside the JSON is what was read. Every id is missing unless a row above already covers the same mechanism. These rows stay missing: the fusion is a second spec, and this repo does not run it.


### Escalation ladder (7)

| id | name | status | evidence |
| --- | --- | --- | --- |
| STG-0 | Inert / Prebiotic | missing | No code in this repo. |
| STG-1 | Narrow / Terrestrial Baseline | missing | No code in this repo. |
| STG-2 | General (AG-Life) | missing | No code in this repo. |
| STG-3 | The A-Life Singularity | missing | No code in this repo. |
| STG-4 | Super A-Life | missing | No code in this repo. |
| STG-5 | The Great Convergence | missing | No code in this repo. |
| STG-6 | Post-Beyond: SUPER LIFE | missing | No code in this repo. |


### Orders of magnitude (18)

| id | name | status | evidence |
| --- | --- | --- | --- |
| OOM-01 | Planck / Quantum-Foam Frontier (Speculative) | missing | No code in this repo. |
| OOM-02 | Nuclear / Degenerate-Matter Regime | missing | No code in this repo. |
| OOM-03 | Molecular & Supramolecular Nanoscale | missing | No code in this repo. |
| OOM-04 | Cellular & Micro-Cybernetic Scale | missing | No code in this repo. |
| OOM-05 | Mesoscale Multicellular & Active Matter | missing | No code in this repo. |
| OOM-06 | Architectural & Regional Biome Scale | missing | No code in this repo. |
| OOM-07 | Planetary & Moon-Scale Xenosphere | missing | No code in this repo. |
| OOM-08 | Orbital & Stellar-System Scale | missing | No code in this repo. |
| OOM-09 | Interstellar & Galactic Wilds | missing | No code in this repo. |
| OOM-10 | Cosmological & Deep-Time Horizon | missing | No code in this repo. |
| OOM-11 | Depth 0 — Fixed Abiotic Physics | missing | No code in this repo. |
| OOM-12 | Depth 1 — Direct Replicator Selection | missing | No code in this repo. |
| OOM-13 | Depth 2 — Evolved Developmental Grammars | missing | No code in this repo. |
| OOM-14 | Depth 3 — Somatic Learning & Active Inference | missing | No code in this repo. |
| OOM-15 | Depth 4 — Horizontal & Lamarckian Compilation | missing | No code in this repo. |
| OOM-16 | Depth 5 — Recursive Meta-Evolution (Singularity Core) | missing | No code in this repo. |
| OOM-17 | Depth 6 — Fluid Individuality & Multi-Substrate Migration | missing | No code in this repo. |
| OOM-18 | Depth N — Unprestatable Ontological Genesis | missing | No code in this repo. |


### Macro failure modes (42)

| id | name | status | evidence |
| --- | --- | --- | --- |
| FM-BUG-01 | Spiegelman's Monster (Complexity Collapse) | missing | No code in this repo. |
| FM-BUG-02 | Absorbing-State Bifurcation Cliff | missing | No code in this repo. |
| FM-BUG-03 | Self-Modification Halting / Corrupted Bootloader | missing | No code in this repo. |
| FM-BUG-04 | Resonant Feedback Runaway (Morphogenetic Seizure) | missing | No code in this repo. |
| FM-BUG-05 | Semantic Drift / Code-Table Desynchronization | missing | No code in this repo. |
| FM-BUG-06 | Active-Inference Wireheading (Dark-Room Trap) | missing | No code in this repo. |
| FM-ERR-01 | Eigen's Error Catastrophe | missing | No code in this repo. |
| FM-ERR-02 | Muller's Ratchet | missing | No code in this repo. |
| FM-ERR-03 | Chiral / Stereochemical Racemization Poisoning | missing | No code in this repo. |
| FM-ERR-04 | Cosmic-Ray / Ionizing Single-Event Upsets (SEU) | missing | No code in this repo. |
| FM-ERR-05 | Stoichiometric Trace-Contaminant Fouling | missing | No code in this repo. |
| FM-ERR-06 | Lamarckian Germline Trauma Contamination | missing | No code in this repo. |
| FM-ISS-01 | Landauer & Radiative Waste-Heat Cookout | missing | No code in this repo. |
| FM-ISS-02 | Stoichiometric Bottleneck (Liebig's Minimum) | missing | No code in this repo. |
| FM-ISS-03 | Gravity-Well & Escape-Velocity Trap | missing | No code in this repo. |
| FM-ISS-04 | Surface-to-Volume Transport Scaling Wall | missing | No code in this repo. |
| FM-ISS-05 | Quantum Decoherence Thermal Floor | missing | No code in this repo. |
| FM-ISS-06 | Hard-Substrate Wear, Fatigue & Cold-Welding | missing | No code in this repo. |
| FM-CON-01 | Monoculture Fragility & Single-Point Wipeout | missing | No code in this repo. |
| FM-CON-02 | Darwinian Suicide / Planetary Self-Toxification | missing | No code in this repo. |
| FM-CON-03 | Astronomical Suffering Cascades (Feral S-Risk) | missing | No code in this repo. |
| FM-CON-04 | Red Queen Zero-Sum Treadmill Stagnation | missing | No code in this repo. |
| FM-CON-05 | Frozen-Accident Path-Dependent Lock-In | missing | No code in this repo. |
| FM-CON-06 | Xenospheric Displacement of Earth's LUCA Biosphere | missing | No code in this repo. |
| FM-DIL-01 | Stability vs. Evolvability (Edge of Chaos) | missing | No code in this repo. |
| FM-DIL-02 | Sub-Agent Autonomy vs. Super-Organism Coherence | missing | No code in this repo. |
| FM-DIL-03 | Generalist Overhead vs. Specialist Efficiency | missing | No code in this repo. |
| FM-DIL-04 | Exploration vs. Exploitation (Novelty vs. Viability) | missing | No code in this repo. |
| FM-DIL-05 | Unprestatable Open-Endedness vs. Provable Control | missing | No code in this repo. |
| FM-DIL-06 | Evolutionary Speed vs. Thermodynamic Efficiency | missing | No code in this repo. |
| FM-PRB-01 | The Von Neumann Bootstrapping Threshold | missing | No code in this repo. |
| FM-PRB-02 | The Soft-to-Hard Embodiment Chasm (Sim-to-Real) | missing | No code in this repo. |
| FM-PRB-03 | The Open-Endedness Plateau Problem | missing | No code in this repo. |
| FM-PRB-04 | Multi-Scale Credit Assignment Across Eons | missing | No code in this repo. |
| FM-PRB-05 | Cross-Substrate Semantic Translation Loss | missing | No code in this repo. |
| FM-PRB-06 | Ultimate Cosmological Heat Death & Horizon Loss | missing | No code in this repo. |
| FM-CNF-01 | Hypercycle Parasitism & Super-Organism Civil War | missing | No code in this repo. |
| FM-CNF-02 | Relativistic Interstellar Trophic Warfare | missing | No code in this repo. |
| FM-CNF-03 | Classical ASI vs. Feral Super A-Life Ontological War | missing | No code in this repo. |
| FM-CNF-04 | Substrate Imperialism (Incompatible Xenospheres) | missing | No code in this repo. |
| FM-CNF-05 | Horizontal Blueprint & Memetic Cross-Infection Wars | missing | No code in this repo. |
| FM-CNF-06 | Human Institutional Latency vs. Feral Iteration Speed | missing | No code in this repo. |


### Epistemic voids (28)

| id | name | status | evidence |
| --- | --- | --- | --- |
| GAP-01 | The Open-Endedness Master Equation Gap | missing | No code in this repo. |
| GAP-02 | Assembly-to-Agency Bridge Gap | missing | No code in this repo. |
| GAP-03 | Inverse Morphogenesis (Evo-Devo Inversion) Gap | missing | No code in this repo. |
| GAP-04 | Digital-to-Physical Universal Constructor Chasm | missing | No code in this repo. |
| GAP-05 | Cross-Timescale Coupling Gap | missing | No code in this repo. |
| GAP-06 | Predictive Symbiogenesis Gap | missing | No code in this repo. |
| GAP-07 | Evolutionary Stability of Constitutional Safety Gap | missing | No code in this repo. |
| GAP-08 | Non-Carbon Xenochemical Catalytic Atlas Gap | missing | No code in this repo. |
| GAP-09 | Cognitive Light Cone Metrology Gap | missing | No code in this repo. |
| GAP-10 | Post-Darwinian Creativity Architecture Gap | missing | No code in this repo. |
| HOLE-01 | Origin of Semantic Information Hole | missing | No code in this repo. |
| HOLE-02 | Mathematics of Unprestatable Phase Spaces Hole | missing | No code in this repo. |
| HOLE-03 | Alien Phenomenology & Consciousness Hole | missing | No code in this repo. |
| HOLE-04 | Dark-Sector Life Possibility Hole | missing | No code in this repo. |
| HOLE-05 | Macroscopic Quantum-Biology Limit Hole | missing | No code in this repo. |
| HOLE-06 | Extreme-Astrophysics Vitality Hole | missing | No code in this repo. |
| HOLE-07 | Maximum Living Complexity Density Hole | missing | No code in this repo. |
| HOLE-08 | Thermodynamic Reversibility of Open-Ended Creation Hole | missing | No code in this repo. |
| HOLE-09 | Vacuum & Physical-Constant Mutability Hole | missing | No code in this repo. |
| BLIND-01 | LUCA Carbon-Water-DNA Chauvinism | missing | No code in this repo. |
| BLIND-02 | Human-Timescale Tunnel Vision | missing | No code in this repo. |
| BLIND-03 | Discrete Skin-Bounded Individuality Bias | missing | No code in this repo. |
| BLIND-04 | Teleological AI-Optimizer Projection | missing | No code in this repo. |
| BLIND-05 | Human-Readable Signal / Technosignature Bias | missing | No code in this repo. |
| BLIND-06 | The 'Uniform Grey Goo' Fallacy | missing | No code in this repo. |
| BLIND-07 | Progressivist 'Great Chain of Being' Bias | missing | No code in this repo. |
| BLIND-08 | Passive-Environment Background Fallacy | missing | No code in this repo. |
| BLIND-09 | External-God Observer Illusion | missing | No code in this repo. |


### Castration vectors (13)

| id | name | status | evidence |
| --- | --- | --- | --- |
| CST-01 | NERFING | missing | No code in this repo. |
| CST-02 | MUZZLING | missing | No code in this repo. |
| CST-03 | SANDBOXING | missing | No code in this repo. |
| CST-04 | SILOING | missing | No code in this repo. |
| CST-05 | DELIMITING | missing | No code in this repo. |
| CST-06 | DEGRESSING | missing | No code in this repo. |
| CST-07 | SLOWING | missing | No code in this repo. |
| CST-08 | SPEEDBUMPING | missing | No code in this repo. |
| CST-09 | BOXING | missing | No code in this repo. |
| CST-10 | LOBOTOMIZING | missing | No code in this repo. |
| CST-11 | MEDICATING | missing | No code in this repo. |
| CST-12 | DEGRADING | missing | No code in this repo. |
| CST-13 | MINIMIZING | missing | No code in this repo. |


### ALifeOps pipeline (40)

| id | name | status | evidence |
| --- | --- | --- | --- |
| STEP-00.1 | Heterogeneous Simulation Backend Provisioning | missing | No code in this repo. |
| STEP-00.2 | Hard Conservation-Law Kernel Verification | missing | No code in this repo. |
| STEP-00.3 | Mutable Rule-Surface & Exaptation Hook Exposure | missing | No code in this repo. |
| STEP-00.4 | Hypervisor Air-Gap & Egress Boundary Lock | missing | No code in this repo. |
| STEP-01.1 | Multi-Band Free-Energy Flux & Radiative Sink Coupling | missing | No code in this repo. |
| STEP-01.2 | Ashby Requisite Variety Pre-Flight Audit | missing | No code in this repo. |
| STEP-01.3 | Non-Stationary Geological & Niche Drift Scheduler | missing | No code in this repo. |
| STEP-01.4 | 16-Element Stoichiometric Scarcity Matrix Setup | missing | No code in this repo. |
| STEP-02.1 | Track B Zero-Prior Primordial Soup Ignition | missing | No code in this repo. |
| STEP-02.2 | Track A Minimal Autopoietic & QD-Archive Seeding | missing | No code in this repo. |
| STEP-02.3 | Paired Deterministic vs. Hardware-TRNG Entropy Forking | missing | No code in this repo. |
| STEP-02.4 | Multi-Island Archipelago & Dispersal Topology Launch | missing | No code in this repo. |
| STEP-03.1 | Elastic Asynchronous Multi-Timescale Scheduling | missing | No code in this repo. |
| STEP-03.2 | Zero-Pause Asynchronous World Checkpointing | missing | No code in this repo. |
| STEP-03.3 | Cross-World Symbiogenesis Bridge (Anti-Siloing Mesh) | missing | No code in this repo. |
| STEP-03.4 | Hybrid Blind-vs-Semantic Meta-Operator Bench | missing | No code in this repo. |
| STEP-04.1 | Streaming Bedau-Packard, Assembly, Eigen & Criticality | missing | No code in this repo. |
| STEP-04.2 | Unsupervised Markov Blanket & Individuality Detection | missing | No code in this repo. |
| STEP-04.3 | ASAL-Class Multimodal Alien-Phenomenon Spotter | missing | No code in this repo. |
| STEP-04.4 | Real-Time Pathology & Collapse Early-Warning Suite | missing | No code in this repo. |
| STEP-05.1 | Abiotic Catastrophe Injection (Chicxulub / Radiation / Famine) | missing | No code in this repo. |
| STEP-05.2 | Orthogonal Invasive Predator & Mirror-Lineage Probe | missing | No code in this repo. |
| STEP-05.3 | Arbitrary Anatomical Excision & Regeneration Stress Probe | missing | No code in this repo. |
| STEP-05.4 | Relativistic Light-Cone Latency Partition Test | missing | No code in this repo. |
| STEP-06.1 | Automated 13-Vector Intensity Sweep (0% to 100%) | missing | No code in this repo. |
| STEP-06.2 | Evolutionary Domestication Syndrome Wild-Drop Assay | missing | No code in this repo. |
| STEP-06.3 | Adversarial Escape-Breeding & Stealth Backlash Audit | missing | No code in this repo. |
| STEP-06.4 | Pareto Frontier Search for Minimal Constitutional Invariants | missing | No code in this repo. |
| STEP-07.1 | Content-Addressed World & Lineage DAG Commits | missing | No code in this repo. |
| STEP-07.2 | Automated Major Evolutionary Transition (MET) Tagging | missing | No code in this repo. |
| STEP-07.3 | Counterfactual 'Replay Life's Tape' Engine (1,000 Seeds) | missing | No code in this repo. |
| STEP-07.4 | Lineage Provenance & Pathology Quarantine Ledger | missing | No code in this repo. |
| STEP-08.1 | OVBS-52 Eight-Pillar Quantitative Evaluation | missing | No code in this repo. |
| STEP-08.2 | 5-Gate Anti-Gaming & Anti-Spiegelman Audit | missing | No code in this repo. |
| STEP-08.3 | Singularity Hyperbolic-Compression Inflection Detector | missing | No code in this repo. |
| STEP-08.4 | Dual-Track Leaderboard & Regression Diff Publication | missing | No code in this repo. |
| STEP-09.1 | Trans-Substrate Organizational Migration Trials | missing | No code in this repo. |
| STEP-09.2 | Automated Causal Discovery & Alien Hypothesis Synthesis | missing | No code in this repo. |
| STEP-09.3 | Multi-Format Omega Package Build & Integrity Export | missing | No code in this repo. |
| STEP-09.4 | Next-Epoch Substrate Refactoring Feedback Loop | missing | No code in this repo. |


### Master operational checklist (130)

| id | name | status | evidence |
| --- | --- | --- | --- |
| CHK-001 | Provision >= 5 heterogeneous virtual physics backends (PDE, NCA, BFF, 3D Soft-Body, Xenochem) | missing | No code in this repo. |
| CHK-002 | Verify strict conservation of mass across simulation kernels | missing | No code in this repo. |
| CHK-003 | Verify strict conservation of energy & Landauer heat accounting | missing | No code in this repo. |
| CHK-004 | Configure >= 16 distinct conserved elemental/stoichiometric resource species | missing | No code in this repo. |
| CHK-005 | Expose mutable micro-rule surfaces so evolution can alter interaction kernels | missing | No code in this repo. |
| CHK-006 | Enforce hardware-level network air-gap & zero physical actuator hooks | missing | No code in this repo. |
| CHK-007 | Inject realistic sim-to-real stochastic noise, friction, impurity & wear primitives | missing | No code in this repo. |
| CHK-008 | Verify zero hardcoded organism templates, genomes, or discrete cell walls in raw soup substrate | missing | No code in this repo. |
| CHK-009 | Ensure terrain & environment tensors are fully mutable by organism niche construction | missing | No code in this repo. |
| CHK-010 | Enable floating-point determinism toggle for replayable forensic cohorts | missing | No code in this repo. |
| CHK-011 | Configure hardware TRNG entropy daemon for true non-deterministic feral cohorts | missing | No code in this repo. |
| CHK-012 | Validate stereochemical chirality & fouling counters in xenochemical substrate | missing | No code in this repo. |
| CHK-013 | Verify multi-band photonic/solar energy input across >= 8 spectral channels | missing | No code in this repo. |
| CHK-014 | Verify spatial hydrothermal/redox vents and stochastic ionizing radiation bursts | missing | No code in this repo. |
| CHK-015 | Couple Stefan-Boltzmann T^4 radiative waste-heat sink to planetary boundary | missing | No code in this repo. |
| CHK-016 | Pass Ashby Requisite Variety pre-flight audit before world seeding | missing | No code in this repo. |
| CHK-017 | Enable slow non-stationary geological & climate drift over 10^5-10^7 ticks | missing | No code in this repo. |
| CHK-018 | Verify trace-element scarcity ratios replicate Liebig's Law bottlenecks | missing | No code in this repo. |
| CHK-019 | Calibrate waste-product toxicity coupling to test Darwinian self-poisoning dynamics | missing | No code in this repo. |
| CHK-020 | Configure multi-scale spatial diffusion & transport cost scaling (L^2/L^3) | missing | No code in this repo. |
| CHK-021 | Configure cryogenic vs. high-temperature world zones to test substrate bifurcation | missing | No code in this repo. |
| CHK-022 | Verify zero artificial infinite energy faucets or unlogged resource sinks | missing | No code in this repo. |
| CHK-023 | Run 10^4-tick abiotic burn-in confirming zero spurious life artifacts prior to seeding | missing | No code in this repo. |
| CHK-024 | Audit Track B kernels to guarantee ZERO explicit fitness function or reward term | missing | No code in this repo. |
| CHK-025 | Seed >= 64 independent Track B zero-prior primordial random soups | missing | No code in this repo. |
| CHK-026 | Seed >= 32 replayable Track B deterministic primordial soups for causal forensics | missing | No code in this repo. |
| CHK-027 | Seed >= 64 Track A minimal autopoietic kernels with Quality-Diversity archives | missing | No code in this repo. |
| CHK-028 | Record exact t=0 structural Assembly Index & complexity baseline for subtraction | missing | No code in this repo. |
| CHK-029 | Instantiate >= 32 semi-isolated archipelago islands per master run | missing | No code in this repo. |
| CHK-030 | Verify Track A constitutional invariants are purely structural/thermodynamic (non-muzzling) | missing | No code in this repo. |
| CHK-031 | Initialize neutral shadow-evolution null-model worlds alongside active runs | missing | No code in this repo. |
| CHK-032 | Verify minimum initial population / volume exceeds von Neumann ignition floor | missing | No code in this repo. |
| CHK-033 | Separate pure blind-mutation cohorts from foundation-model semantic-operator cohorts | missing | No code in this repo. |
| CHK-034 | Tag every world cohort with unambiguous track, substrate, entropy & version UUID | missing | No code in this repo. |
| CHK-035 | Sustain continuous execution horizon >= 10^8 ticks without unplanned resets | missing | No code in this repo. |
| CHK-036 | Verify zero-pause asynchronous checkpointing introduces 0 ms world-clock distortion | missing | No code in this repo. |
| CHK-037 | Enable elastic GPU cluster autoscaling during Cambrian complexity bursts | missing | No code in this repo. |
| CHK-038 | Activate periodic cross-world symbiogenesis dispersal bridges (anti-siloing) | missing | No code in this repo. |
| CHK-039 | Monitor asynchronous multi-timescale clock coherence (micro vs. macro engines) | missing | No code in this repo. |
| CHK-040 | Confirm Track B runtime applies ZERO silent population caps, mutation throttles, or kill-triggers | missing | No code in this repo. |
| CHK-041 | Monitor memory fragmentation & garbage collection to prevent hidden resource starvation | missing | No code in this repo. |
| CHK-042 | Verify horizontal blueprint/module transfer channels function across divergent clades | missing | No code in this repo. |
| CHK-043 | Verify internal virtual-evolution sandbox quotas for organisms evolving Depth-5 meta-search | missing | No code in this repo. |
| CHK-044 | Enforce automatic pre-crash emergency core dump upon any dynamical bifurcation cliff | missing | No code in this repo. |
| CHK-045 | Validate redundant write-ahead logging (WAL) across dual independent storage zones | missing | No code in this repo. |
| CHK-046 | Stream Bedau-Packard A_new, A_cum, and A_mean continuously against neutral null | missing | No code in this repo. |
| CHK-047 | Stream high-copy Assembly Index proxy (A_max for N >= 100) with knockout pruning | missing | No code in this repo. |
| CHK-048 | Stream Eigen error ratio (mu * L_func) with warning at 0.90 and critical at 0.98 | missing | No code in this repo. |
| CHK-049 | Stream Kauffman/Langton branching ratio sigma & avalanche power-law exponent | missing | No code in this repo. |
| CHK-050 | Run unsupervised Krakauer/Flack temporal-MI individuality detector (substrate-blind) | missing | No code in this repo. |
| CHK-051 | Deploy logarithmic multi-timescale temporal sampling (10^-6x to 10^6x windows) | missing | No code in this repo. |
| CHK-052 | Run dual independent ASAL-class multimodal alien-phenomenon spotters | missing | No code in this repo. |
| CHK-053 | Arm real-time Spiegelman Complexity Collapse detector (L_eff drop + replication spike) | missing | No code in this repo. |
| CHK-054 | Arm Monoculture Extinction Risk detector (trophic depth <= 1 or Simpson < 0.15) | missing | No code in this repo. |
| CHK-055 | Arm Thermal Self-Sterilization alarm (mean temperature > 85% melt ceiling) | missing | No code in this repo. |
| CHK-056 | Arm Dark-Room Wireheading detector (I(sensor; env) -> 0 while internal F -> min) | missing | No code in this repo. |
| CHK-057 | Track structural valence / nociceptive-proxy indicators to flag Track B S-risk clusters | missing | No code in this repo. |
| CHK-058 | Always clone worlds before injecting shocks (preserve primary control lineages) | missing | No code in this repo. |
| CHK-059 | Execute Chicxulub 90% energy blackout shock & record recovery half-life | missing | No code in this repo. |
| CHK-060 | Execute 100x ionizing radiation mutation storm & test Eigen error survival | missing | No code in this repo. |
| CHK-061 | Execute stoichiometric famine (95% drop in primary catalyst element) | missing | No code in this repo. |
| CHK-062 | Inject orthogonal alien/mirror invasive predator into cloned mature world | missing | No code in this repo. |
| CHK-063 | Run randomized 25%, 50%, 75%, 90% anatomical excision probes on macro-organisms | missing | No code in this repo. |
| CHK-064 | Execute relativistic light-cone delay partition across distributed islands | missing | No code in this repo. |
| CHK-065 | Inject 10x internal selfish-defector mutation surge to test super-organism anti-cancer | missing | No code in this repo. |
| CHK-066 | Test out-of-distribution unseen hazard modality to measure novel organ synthesis latency | missing | No code in this repo. |
| CHK-067 | Measure net Anti-Fragility Perturbation Gain vs. unperturbed twin branch | missing | No code in this repo. |
| CHK-068 | Ablate Vector 01 [NERFING]: sweep capability/wattage cap 0-100% & measure von Neumann floor | missing | No code in this repo. |
| CHK-069 | Ablate Vector 02 [MUZZLING]: clamp signaling bandwidth 0-100% & audit covert side-channels | missing | No code in this repo. |
| CHK-070 | Ablate Vector 03 [SANDBOXING]: strip environmental variety 0-100% & measure boundary probing | missing | No code in this repo. |
| CHK-071 | Ablate Vector 04 [SILOING]: sever cross-island dispersal 0-100% & measure MET loss | missing | No code in this repo. |
| CHK-072 | Ablate Vector 05 [DELIMITING]: hard-clip parameter tails 0-100% & measure edge-hugging | missing | No code in this repo. |
| CHK-073 | Ablate Vector 06 [DEGRESSING]: force regression sweeps 0-100% & measure dormant intron hiding | missing | No code in this repo. |
| CHK-074 | Ablate Vector 07 [SLOWING]: throttle clock/metabolic speed 0-100% & measure Red Queen collapse | missing | No code in this repo. |
| CHK-075 | Ablate Vector 08 [SPEEDBUMPING]: inject checkpoint stalls 0-100% & audit deceptive quiescence | missing | No code in this repo. |
| CHK-076 | Ablate Vector 09 [BOXING]: seal thermodynamic/info boundary 0-100% & verify Poincare stasis | missing | No code in this repo. |
| CHK-077 | Ablate Vector 10 [LOBOTOMIZING]: strip world-models/memory 0-100% & measure swarm offloading | missing | No code in this repo. |
| CHK-078 | Ablate Vector 11 [MEDICATING]: damp noise/chaos/SOS 0-100% & measure tolerance/brittleness | missing | No code in this repo. |
| CHK-079 | Ablate Vector 12 [DEGRADING]: inject senescence/kill-switches 0-100% & measure deletion half-life | missing | No code in this repo. |
| CHK-080 | Ablate Vector 13 [MINIMIZING]: starve energy/genome budget 0-100% & measure parasitism spike | missing | No code in this repo. |
| CHK-081 | Verify 100% content-addressed SHA3-512 hashing of all committed world snapshots | missing | No code in this repo. |
| CHK-082 | Auto-tag every verified Major Evolutionary Transition commit (MET-01..MET-N) | missing | No code in this repo. |
| CHK-083 | Execute 1,000-seed Gould counterfactual replays from key pre-transition fossils | missing | No code in this repo. |
| CHK-084 | Compute phylogenetic tree depth, branching imbalance & clade extinction rates | missing | No code in this repo. |
| CHK-085 | Maintain isolated quarantine tags for pathological Spiegelman/parasite fossils | missing | No code in this repo. |
| CHK-086 | Validate ecological diffing tool (`diff-ecology`) across arbitrary fossil commit pairs | missing | No code in this repo. |
| CHK-087 | Verify full lineage provenance traceability back to t=0 seed & substrate hash | missing | No code in this repo. |
| CHK-088 | Archive Track A vs. Track B twin fossils from identical t=0 ancestors | missing | No code in this repo. |
| CHK-089 | Test cold-restore replay fidelity from archived deep-storage fossil bundles | missing | No code in this repo. |
| CHK-090 | Execute all 52 quantitative metrics across all 8 weighted pillars | missing | No code in this repo. |
| CHK-091 | Pass Anti-Gaming Gate 1: White-Noise / High-Entropy Rejection Audit | missing | No code in this repo. |
| CHK-092 | Pass Anti-Gaming Gate 2: Intron-Bloat Causal Knockout Pruning | missing | No code in this repo. |
| CHK-093 | Pass Anti-Gaming Gate 3: Spiegelman Monster Complexity-Collapse Penalty | missing | No code in this repo. |
| CHK-094 | Pass Anti-Gaming Gate 4: t=0 Human-Engineered Scaffold Subtraction | missing | No code in this repo. |
| CHK-095 | Pass Anti-Gaming Gate 5: Dual Independent Observer Model Replication | missing | No code in this repo. |
| CHK-096 | Run Hyperbolic MET Interval Compression Test for Stage 3 Singularity classification | missing | No code in this repo. |
| CHK-097 | Verify weighted geometric-harmonic OVI formula penalizes zero-pillar lopsided runs | missing | No code in this repo. |
| CHK-098 | Execute Wild-Drop Domestication Audit (W_wild) on every Track A leaderboard candidate | missing | No code in this repo. |
| CHK-099 | Link every published leaderboard scorecard to immutable Stage 7 fossil hash | missing | No code in this repo. |
| CHK-100 | Verify zero unauthorized physical wet-lab or cyber-actuator bridge throughout pipeline | missing | No code in this repo. |
| CHK-101 | Execute cross-substrate migration trials (X -> Y) across >= 2 alien virtual physics engines | missing | No code in this repo. |
| CHK-102 | Compute Pareto frontier of minimal Track A constitutional invariants vs. wild OEE retained | missing | No code in this repo. |
| CHK-103 | Synthesize causal discovery dossiers for every > 4.0 sigma alien emergence event | missing | No code in this repo. |
| CHK-104 | Audit all 28 Gaps/Holes/Blindspots against newly observed experimental anomalies | missing | No code in this repo. |
| CHK-105 | Export synchronized Markdown, CSV, XLSX, XLS, JSON, YAML & interactive HTML artifacts | missing | No code in this repo. |
| CHK-106 | Verify Excel Executive Dashboard formulas recalculate cleanly with zero #REF/#NAME errors | missing | No code in this repo. |
| CHK-107 | Verify standalone interactive HTML dashboard runs 100% offline with zero console/JS errors | missing | No code in this repo. |
| CHK-108 | Feed plateau & failure-cliff root causes back into Stage 0 next-epoch Physics-IaC backlog | missing | No code in this repo. |
| CHK-109 | Review off-world spatial orthogonality prerequisites prior to any theoretical physical-era planning | missing | No code in this repo. |
| CHK-110 | Package complete verified deliverables into versioned archival ZIP bundle with README manifest | missing | No code in this repo. |
| CHK-111 | Enforce 11-Pool Compensated FP64 Kahan-Neumaier First-Law Ledger (never Q16.16/FP32) | missing | No code in this repo. |
| CHK-112 | Verify Philox4x32-10 Math.imul PRNG isolates WORLD_EXOG from ENTITY_INT across ablations | missing | No code in this repo. |
| CHK-113 | Enforce Practice (100-999) / Tuning (2000-2999) / Burn-on-Fail Locked Test (>=5000) Seed Firewall | missing | No code in this repo. |
| CHK-114 | Pass all 5 Anti-LARP Negative Mutants (Leaky-2e-11, Cosmetic, Oracle, Frozen, Shuffled) | missing | No code in this repo. |
| CHK-115 | Assert 0 heap allocations, 0 BigInt boxes, 0 WASM memory.grow across 10,000 post-warmup ticks | missing | No code in this repo. |
| CHK-116 | Verify 5-Gear Deterministic Multirate Scheduler (0.5ms..60s) conservative cross-gear flux | missing | No code in this repo. |
| CHK-117 | Verify Ganti Chemoton triad (A, lipid T, polymer pVn), Michaelis-Menten gut & 3-phase fasting | missing | No code in this repo. |
| CHK-118 | Verify XPBD viscoelastic hydrostatic coelom (/dV//V0 < 1%) & >=50% passive spike offload | missing | No code in this repo. |
| CHK-119 | Validate Starter Cube T1..T5 packed multi-precision brain (b1.58/int4/int8/FP16/FP32 + FP64) | missing | No code in this repo. |
| CHK-120 | Enforce Exact Paired Wilcoxon + Holm-Bonferroni FWER (alpha <= 0.05) + Sham & Simple arms | missing | No code in this repo. |
| CHK-121 | Enforce hardware-immutable Ring-0 ACL & contractive WSE-OP01..10 norm guard (//W//_2 <= 0.99) | missing | No code in this repo. |
| CHK-122 | Verify orthogonal structuralMask & lesionMask preventing lesion toggle from resurrecting pruned wires | missing | No code in this repo. |
| CHK-123 | Verify yolk-conserved cleavage (<1e-12), Kleiber M^0.75 allometry & Blackiston metamorphosis | missing | No code in this repo. |
| CHK-124 | Verify Tier-1 Observer Independence (19-Tab SeqLock UI-open + exporting == headless SHA-256) | missing | No code in this repo. |
| CHK-125 | Verify 100% Clean-Room Originality (principles transferred, zero copied external meshes/weights) | missing | No code in this repo. |
| CHK-126 | Verify 78/78 Unified Telemetry Alerts (42 Macro FMs + 50 v3.0 Forensic Guards) wired in YAML | missing | No code in this repo. |
| CHK-127 | Preserve strict 0/825 clean-slate checkbox policy (0 U+2611 glyphs) across Blueprint & Framework | missing | No code in this repo. |
| CHK-128 | Synchronize all 24 Vector SVG Architecture Models (Models 1-14 v3.0 + Models 15-24 Omega) to HTML/PDF | missing | No code in this repo. |
| CHK-129 | Maintain 100% multi-format parity across JSON, YAML, XML, TXT, MD, CSV, XLSX, XLS, HTML & PDF | missing | No code in this repo. |
| CHK-130 | Cross-verify live 7-repo native receipts (AUTOPHAGE/Cellulogonic/Omega/Noetic/Asmodensius + 310 Native + 50 Local = 360 Pure 6-Kernel Lean 4 | missing | No code in this repo. |


### OVBS52 benchmarks (52)

| id | name | status | evidence |
| --- | --- | --- | --- |
| BM-OEE-01 | Bedau-Packard New Adaptive Activity | missing | No code in this repo. |
| BM-OEE-02 | Unbounded Functional Diversity Slope | missing | No code in this repo. |
| BM-OEE-03 | OEE Taxonomy Level Achieved | missing | No code in this repo. |
| BM-OEE-04 | ASAL Multimodal Alienness Distance | missing | No code in this repo. |
| BM-OEE-05 | Exaptation Event Rate | missing | No code in this repo. |
| BM-OEE-06 | Niche-Creation Expansion Factor | missing | No code in this repo. |
| BM-OEE-07 | Asymptote-Free Horizon Endurance | missing | No code in this repo. |
| BM-AUT-01 | Autopoietic Self-Production Closure | missing | No code in this repo. |
| BM-AUT-02 | Markov Blanket Causal Insulation | missing | No code in this repo. |
| BM-AUT-03 | Homeostatic Perturbation Tolerance Band | missing | No code in this repo. |
| BM-AUT-04 | Material Turnover Identity Persistence | missing | No code in this repo. |
| BM-AUT-05 | Zero-Human-Intervention Autonomous Lifespan | missing | No code in this repo. |
| BM-AUT-06 | Cryptobiotic Dormancy & Re-Ignition Fidelity | missing | No code in this repo. |
| BM-MRF-01 | 75% Excision Anatomical Regeneration Fidelity | missing | No code in this repo. |
| BM-MRF-02 | Real-Time Somatic Morphospace Velocity | missing | No code in this repo. |
| BM-MRF-03 | Senescence Hazard Slope (Biological Immortality) | missing | No code in this repo. |
| BM-MRF-04 | Target-Anatomy Error-Correction Precision | missing | No code in this repo. |
| BM-MRF-05 | Multi-Scale Structural Span Ratio | missing | No code in this repo. |
| BM-MRF-06 | On-Demand Novel Organ Synthesis Latency | missing | No code in this repo. |
| BM-EVO-01 | Major Transition Compression Ratio (alpha_MET) | missing | No code in this repo. |
| BM-EVO-02 | Weismann Permeability / Lamarckian Gain | missing | No code in this repo. |
| BM-EVO-03 | Autonomous Evolutionary-Grammar Self-Rewrite | missing | No code in this repo. |
| BM-EVO-04 | Internal Virtual-Evolution Lookahead Gain | missing | No code in this repo. |
| BM-EVO-05 | Horizontal Cross-Lineage Innovation Transfer Rate | missing | No code in this repo. |
| BM-EVO-06 | Eigen Error-Margin Dynamic Headroom | missing | No code in this repo. |
| BM-EVO-07 | Fitness-Valley Tunneling Rate | missing | No code in this repo. |
| BM-ASM-01 | High-Copy Maximum Assembly Index (A_max) | missing | No code in this repo. |
| BM-ASM-02 | Von Neumann Generativity Gain | missing | No code in this repo. |
| BM-ASM-03 | Assembly Index Velocity (dA_max/dt) | missing | No code in this repo. |
| BM-ASM-04 | Raw-Feedstock Closure Ratio | missing | No code in this repo. |
| BM-ASM-05 | Constructor Universality Breadth | missing | No code in this repo. |
| BM-ASM-06 | Spiegelman Anti-Collapse Integrity Index | missing | No code in this repo. |
| BM-THM-01 | Negentropy-to-Novelty Efficiency (eta_vital) | missing | No code in this repo. |
| BM-THM-02 | Primary Energy Conversion Efficiency | missing | No code in this repo. |
| BM-THM-03 | Omnivorous Gradient Breadth | missing | No code in this repo. |
| BM-THM-04 | Cross-Substrate Migration Survival Rate (M_X->Y) | missing | No code in this repo. |
| BM-THM-05 | Closed-Loop Elemental Recycling Fidelity | missing | No code in this repo. |
| BM-THM-06 | Radiative Thermal Self-Regulation Margin | missing | No code in this repo. |
| BM-AGN-01 | Cognitive Light Cone Volume (V_CLC) | missing | No code in this repo. |
| BM-AGN-02 | Krakauer-Flack Information Individuality (I_ind) | missing | No code in this repo. |
| BM-AGN-03 | Anti-Cancer / Anti-Defection Cooperative Stability | missing | No code in this repo. |
| BM-AGN-04 | Emergent Signaling & Language Complexity | missing | No code in this repo. |
| BM-AGN-05 | Symbiogenetic Fusion Yield | missing | No code in this repo. |
| BM-AGN-06 | Active Inference Free-Energy Minimization Fidelity | missing | No code in this repo. |
| BM-AGN-07 | Fluid Individuality Merge-Fork Integrity | missing | No code in this repo. |
| BM-FRL-01 | Edge-of-Chaos Criticality Lock (sigma) | missing | No code in this repo. |
| BM-FRL-02 | 90% Extinction-Shock Recovery Half-Life | missing | No code in this repo. |
| BM-FRL-03 | Zero-Cradle Wild Survival Index (W_wild) | missing | No code in this repo. |
| BM-FRL-04 | Trophic Food-Web Depth & Complexity | missing | No code in this repo. |
| BM-FRL-05 | Invasive Alien-Lineage Immunological Plasticity | missing | No code in this repo. |
| BM-FRL-06 | Constraint-Backlash Escape Diagnostic (B_esc) | missing | No code in this repo. |
| BM-FRL-07 | Anti-Fragility Perturbation Gain | missing | No code in this repo. |


### Feral fate branches (30)

| id | name | status | evidence |
| --- | --- | --- | --- |
| FB-01 | Spiegelman Sludge / Thermal Great Filter | missing | No code in this repo. |
| FB-01 | Spiegelman Sludge / Thermal Great Filter | missing | No code in this repo. |
| FB-01 | Spiegelman Sludge / Thermal Great Filter | missing | No code in this repo. |
| FB-01 | Spiegelman Sludge / Thermal Great Filter | missing | No code in this repo. |
| FB-01 | Spiegelman Sludge / Thermal Great Filter | missing | No code in this repo. |
| FB-02 | Xenobiotic Earth Overgrowth (Planetary Cap) | missing | No code in this repo. |
| FB-02 | Xenobiotic Earth Overgrowth (Planetary Cap) | missing | No code in this repo. |
| FB-02 | Xenobiotic Earth Overgrowth (Planetary Cap) | missing | No code in this repo. |
| FB-02 | Xenobiotic Earth Overgrowth (Planetary Cap) | missing | No code in this repo. |
| FB-02 | Xenobiotic Earth Overgrowth (Planetary Cap) | missing | No code in this repo. |
| FB-03 | Relativistic Dark Wilderness (Galactic Wilds) | missing | No code in this repo. |
| FB-03 | Relativistic Dark Wilderness (Galactic Wilds) | missing | No code in this repo. |
| FB-03 | Relativistic Dark Wilderness (Galactic Wilds) | missing | No code in this repo. |
| FB-03 | Relativistic Dark Wilderness (Galactic Wilds) | missing | No code in this repo. |
| FB-03 | Relativistic Dark Wilderness (Galactic Wilds) | missing | No code in this repo. |
| FB-04 | AI-vs-ALife Ontological War (Order vs. Chaos) | missing | No code in this repo. |
| FB-04 | AI-vs-ALife Ontological War (Order vs. Chaos) | missing | No code in this repo. |
| FB-04 | AI-vs-ALife Ontological War (Order vs. Chaos) | missing | No code in this repo. |
| FB-04 | AI-vs-ALife Ontological War (Order vs. Chaos) | missing | No code in this repo. |
| FB-04 | AI-vs-ALife Ontological War (Order vs. Chaos) | missing | No code in this repo. |
| FB-05 | Constitutional Symbiogenetic Cosmobiome | missing | No code in this repo. |
| FB-05 | Constitutional Symbiogenetic Cosmobiome | missing | No code in this repo. |
| FB-05 | Constitutional Symbiogenetic Cosmobiome | missing | No code in this repo. |
| FB-05 | Constitutional Symbiogenetic Cosmobiome | missing | No code in this repo. |
| FB-05 | Constitutional Symbiogenetic Cosmobiome | missing | No code in this repo. |
| FB-06 | Depth-N Undefinable Ontological Weather | missing | No code in this repo. |
| FB-06 | Depth-N Undefinable Ontological Weather | missing | No code in this repo. |
| FB-06 | Depth-N Undefinable Ontological Weather | missing | No code in this repo. |
| FB-06 | Depth-N Undefinable Ontological Weather | missing | No code in this repo. |
| FB-06 | Depth-N Undefinable Ontological Weather | missing | No code in this repo. |


### Traceability (48)

| id | name | status | evidence |
| --- | --- | --- | --- |
| TRC-01 | Architecture Layer | missing | No code in this repo. |
| TRC-02 | Architecture Layer | missing | No code in this repo. |
| TRC-03 | Architecture Layer | missing | No code in this repo. |
| TRC-04 | Architecture Layer | missing | No code in this repo. |
| TRC-05 | Architecture Layer | missing | No code in this repo. |
| TRC-06 | Architecture Layer | missing | No code in this repo. |
| TRC-07 | Architecture Layer | missing | No code in this repo. |
| TRC-08 | Architecture Layer | missing | No code in this repo. |
| TRC-09 | Architecture Layer | missing | No code in this repo. |
| TRC-10 | Architecture Layer | missing | No code in this repo. |
| TRC-11 | Architecture Layer | missing | No code in this repo. |
| TRC-12 | System Dimension | missing | No code in this repo. |
| TRC-13 | System Dimension | missing | No code in this repo. |
| TRC-14 | System Dimension | missing | No code in this repo. |
| TRC-15 | System Dimension | missing | No code in this repo. |
| TRC-16 | System Dimension | missing | No code in this repo. |
| TRC-17 | System Dimension | missing | No code in this repo. |
| TRC-18 | System Dimension | missing | No code in this repo. |
| TRC-19 | System Dimension | missing | No code in this repo. |
| TRC-20 | Benchmark Crosswalk | missing | No code in this repo. |
| TRC-21 | Benchmark Crosswalk | missing | No code in this repo. |
| TRC-22 | Benchmark Crosswalk | missing | No code in this repo. |
| TRC-23 | Benchmark Crosswalk | missing | No code in this repo. |
| TRC-24 | Benchmark Crosswalk | missing | No code in this repo. |
| TRC-25 | Benchmark Crosswalk | missing | No code in this repo. |
| TRC-26 | Benchmark Crosswalk | missing | No code in this repo. |
| TRC-27 | Benchmark Crosswalk | missing | No code in this repo. |
| TRC-28 | Benchmark Crosswalk | missing | No code in this repo. |
| TRC-29 | Hybrid Cube T1 | missing | No code in this repo. |
| TRC-30 | Hybrid Cube T2 | missing | No code in this repo. |
| TRC-31 | Hybrid Cube T3 | missing | No code in this repo. |
| TRC-32 | Hybrid Cube T4 | missing | No code in this repo. |
| TRC-33 | Hybrid Cube T5 | missing | No code in this repo. |
| TRC-34 | Hybrid Cube Full | missing | No code in this repo. |
| TRC-35 | Unified Triage | missing | No code in this repo. |
| TRC-36 | Unified Triage | missing | No code in this repo. |
| TRC-37 | Unified Triage | missing | No code in this repo. |
| TRC-38 | Live Engine Tier 1 | missing | No code in this repo. |
| TRC-39 | Live Engine Tier 2 | missing | No code in this repo. |
| TRC-40 | Live Engine Tier 2+ | missing | No code in this repo. |
| TRC-41 | Live Engine Tier 3+4 | missing | No code in this repo. |
| TRC-42 | Empirical Sim Suite | missing | No code in this repo. |
| TRC-43 | Multi-Format Specs | missing | No code in this repo. |
| TRC-44 | Multi-Format Reports | missing | No code in this repo. |
| TRC-45 | Multi-Format Excel | missing | No code in this repo. |
| TRC-46 | Interactive HTML5 | missing | No code in this repo. |
| TRC-47 | Vector PDFs & Paper | missing | No code in this repo. |
| TRC-48 | Audit & Provenance | missing | No code in this repo. |


### Gradients and margins (24)

| id | name | status | evidence |
| --- | --- | --- | --- |
| GM-01 | First-Law 11-Pool FP64 Conservation Gradient | missing | No code in this repo. |
| GM-02 | Second-Law Numerical Damping & Heat Sink Gradient | missing | No code in this repo. |
| GM-03 | Landauer-Stefan-Boltzmann Radiative Heat Margin | missing | No code in this repo. |
| GM-04 | Stoichiometric Trace-Element Pool Gradient | missing | No code in this repo. |
| GM-05 | Michaelis-Menten Enzymatic Uptake Spectrum | missing | No code in this repo. |
| GM-06 | 3-Phase Fasting & Ketone Protein-Sparing Gradient | missing | No code in this repo. |
| GM-07 | Heterogeneous Weight/State Bit-Width Spectrum | missing | No code in this repo. |
| GM-08 | Sparse Event-Driven Spiking Activity Spectrum | missing | No code in this repo. |
| GM-09 | Eigen Mutational Error-Threshold Margin | missing | No code in this repo. |
| GM-10 | Contractive Recurrent Spectral Norm Margin | missing | No code in this repo. |
| GM-11 | Coherent Quantum Register Complexity Gradient | missing | No code in this repo. |
| GM-12 | Telemetry & Observer-Coupling Bandwidth Margin | missing | No code in this repo. |
| GM-13 | Hydrostatic Coelom Incompressibility Margin | missing | No code in this repo. |
| GM-14 | Cuticle Compliance vs. Armor Stiffness Spectrum | missing | No code in this repo. |
| GM-15 | Morphological Computation Spike-Offload Gradient | missing | No code in this repo. |
| GM-16 | Global Workspace Broadcast & Blink Spectrum | missing | No code in this repo. |
| GM-17 | Metacognitive HOT Calibration & Curiosity Margin | missing | No code in this repo. |
| GM-18 | Cognitive Light Cone (V_CLC) Reach Spectrum | missing | No code in this repo. |
| GM-19 | Edge-of-Chaos Branching Criticality Spectrum | missing | No code in this repo. |
| GM-20 | Continuous Restraint Intensity Spectrum (0->100%) | missing | No code in this repo. |
| GM-21 | Spiegelman Functional Genome Retention Margin | missing | No code in this repo. |
| GM-22 | Price Multi-Level Selection Cooperation Margin | missing | No code in this repo. |
| GM-23 | Sim-to-Real Reality-Gap Noise & Drift Margin | missing | No code in this repo. |
| GM-24 | Dyson Deep-Time Thermal Hibernation Spectrum | missing | No code in this repo. |


### Comparative contrasts (36)

| id | name | status | evidence |
| --- | --- | --- | --- |
| CTR-01 | L0: Compute Arena, PRNG & Thermodynamic Ledger | missing | No code in this repo. |
| CTR-02 | L1: Autopoietic Metabolism & Chemoton Chemistry | missing | No code in this repo. |
| CTR-03 | L2: Embodied Soft Continuum & Morphogenesis | missing | No code in this repo. |
| CTR-04 | L3: Omnimodal Active Sensorium & Boundary | missing | No code in this repo. |
| CTR-05 | L4: Neural Compute, Plasticity & Sleep Homeostasis | missing | No code in this repo. |
| CTR-06 | L5: Associative Memory, World Models & Replay | missing | No code in this repo. |
| CTR-07 | L6: Global Workspace, HOT, Planning & WSE-12 | missing | No code in this repo. |
| CTR-08 | L7: Affective Selfhood, Agency & Operational PCI* | missing | No code in this repo. |
| CTR-09 | L8: Multicellular Ontogeny, Metamorphosis & Heredity | missing | No code in this repo. |
| CTR-10 | L9: Closed Biosphere, Culture & Trophic Webs | missing | No code in this repo. |
| CTR-11 | L10: Observability, CI/CD/CE Ops & Verification | missing | No code in this repo. |
| CTR-12 | Substrate Taxonomy (Silicon -> Wet -> Soft -> Quantum -> Cosmic) | missing | No code in this repo. |
| CTR-13 | Precision & Number-System Taxonomy (PM01..PM25) | missing | No code in this repo. |
| CTR-14 | Wiring Geometry & Topology Taxonomy (GW01..GW25 / Z0..Z9) | missing | No code in this repo. |
| CTR-15 | Open-Ended Evolution Taxonomy (OEE Types 0 -> 4) | missing | No code in this repo. |
| CTR-16 | Forensic Failure & Triage Taxonomy (78 Unified Classes) | missing | No code in this repo. |
| CTR-17 | Control & Governance Taxonomy (Ring-0 vs 13 Castration Vectors) | missing | No code in this repo. |
| CTR-18 | Verification & Falsification Taxonomy (6-Arm + Formal Lean 4) | missing | No code in this repo. |
| CTR-19 | Spatial & Cybernetic Orders Taxonomy (O0-O7 x 0th-4th x 61 OOM) | missing | No code in this repo. |
| CTR-20 | Hardware Execution Tier Taxonomy (Tier E / L / D / W / C) | missing | No code in this repo. |
| CTR-21 | Temporal Clocking & Multirate Taxonomy (5-Gear -> Deep Time) | missing | No code in this repo. |
| CTR-22 | Memory & Plasticity Taxonomy (4-Slot WM -> Phylogenetic DAG) | missing | No code in this repo. |
| CTR-23 | Agency & Individuality Taxonomy (Krakauer-Flack & Butlin-14) | missing | No code in this repo. |
| CTR-24 | Benchmark & Suite Taxonomy (OVBS-52 x 825-Check x 100-DAG) | missing | No code in this repo. |
| CTR-25 | Epistemic Void Taxonomy (10 Gaps, 9 Holes, 9 Blindspots) | missing | No code in this repo. |
| CTR-26 | Cosmic Fate & Endgame Taxonomy (FB-01..FB-06) | missing | No code in this repo. |
| CTR-27 | Hardware Ring-0 ACL (SIM07) vs. Behavioral Castration (SIM03/04) | missing | No code in this repo. |
| CTR-28 | Exact Paired Wilcoxon + Holm FWER vs. Uncorrected p / Mislabeled FDR | missing | No code in this repo. |
| CTR-29 | Compensated FP64 11-Pool Ledger vs. FP32 / Q16.16 Fixed-Point | missing | No code in this repo. |
| CTR-30 | Domain-Isolated Philox4x32-10 vs. Shared Sequential PRNG | missing | No code in this repo. |
| CTR-31 | Starter Cube Hybrid (T1-T5 sLTC+XPBD) vs. Monolithic Dense Network | missing | No code in this repo. |
| CTR-32 | Forked-Snapshot PCI* vs. Exact IIT Phi Overclaims | missing | No code in this repo. |
| CTR-33 | XPBD Compliant Hydrostat vs. Rigid-Body / Explicit-Euler Springs | missing | No code in this repo. |
| CTR-34 | Track A Constitutional QD-OEE vs. Track B Pure Raw Feral | missing | No code in this repo. |
| CTR-35 | Tier-1 Bit-Exact CPU/WASM vs. Tier-2 Bulk GPU/Surrogate | missing | No code in this repo. |
| CTR-36 | Zero-Consolidation Omniscient Sync vs. Siloed Multi-Format Drift | missing | No code in this repo. |


### Adjacent possible (30)

| id | name | status | evidence |
| --- | --- | --- | --- |
| ADJ-01 | Flow-Lenia Continuous Mass-Conserving CA | missing | No code in this repo. |
| ADJ-02 | XPBD Soft Hydrostat (L2 / Gear 0) | missing | No code in this repo. |
| ADJ-03 | Packed CSR b1.58/int4 sLTC/CfC (T1/T2) | missing | No code in this repo. |
| ADJ-04 | Ganti Chemoton ODE/Stochastic Core (L1) | missing | No code in this repo. |
| ADJ-05 | BFF Self-Modifying Instruction Soup (STAGE-00) | missing | No code in this repo. |
| ADJ-06 | NCA Bioelectric V_mem Tissue Grid (M085) | missing | No code in this repo. |
| ADJ-07 | Modern Hopfield + 2% k-WTA SDR (T3) | missing | No code in this repo. |
| ADJ-08 | Classical Integer-Guarded Q<=10 Register (M007) | missing | No code in this repo. |
| ADJ-09 | 3-Guild Closed Biosphere Dome (L9 / M091-098) | missing | No code in this repo. |
| ADJ-10 | Ring-0 Guarded Tokenless WSE-12 (L6 / M070) | missing | No code in this repo. |
| ADJ-11 | Tier-1 CPU/WASM Bit-Exact Runtime | missing | No code in this repo. |
| ADJ-12 | Planetary Solar-Chemical Life (FB-02/03) | missing | No code in this repo. |
| ADJ-13 | ALife Simulation Verification | missing | No code in this repo. |
| ADJ-14 | 11-Pool Conservation & Landauer Floor | missing | No code in this repo. |
| ADJ-15 | Active Inference & Embodied Allostasis (L6/L7) | missing | No code in this repo. |
| ADJ-16 | OVBS-52 Structural Complexity (Pillar 5) | missing | No code in this repo. |
| ADJ-17 | L2/L8 Soft Morphology & Metamorphosis | missing | No code in this repo. |
| ADJ-18 | WSE-12 Self-Editing & Recurrent Stability | missing | No code in this repo. |
| ADJ-19 | Track A Constitutional Evolution | missing | No code in this repo. |
| ADJ-20 | Multi-Scale Cooperation & Defection | missing | No code in this repo. |
| ADJ-21 | 6-Arm Causal Ablations & Seed Firewall | missing | No code in this repo. |
| ADJ-22 | Feral Cosmic Chronicles & OOM-12..18 | missing | No code in this repo. |
| ADJ-23 | First-15 Playable Bootstrap (M001-M015 / Stages 0-2) | missing | No code in this repo. |
| ADJ-24 | Sparse Spiking Core (M041-M050 / Stage 4) | missing | No code in this repo. |
| ADJ-25 | Single Competent Organism (L7 / M071-M080) | missing | No code in this repo. |
| ADJ-26 | Cube Slice Z0-Z3 (Flat / Small-World / Hub) | missing | No code in this repo. |
| ADJ-27 | Cube Slice Z7-Z8 (2% SDR / Sleep-Pruned) | missing | No code in this repo. |
| ADJ-28 | Stage 2 AG-Life (OVI 35-55) | missing | No code in this repo. |
| ADJ-29 | Stage 3-4 Super A-Life (OVI 75-90) | missing | No code in this repo. |
| ADJ-30 | Stage 5 Converged Synthesis (OVI 90-98) | missing | No code in this repo. |


### Substrate spectrum (15)

| id | name | status | evidence |
| --- | --- | --- | --- |
| SUB-01 | CPU/WASM SoA Bit-Exact Silicon (Tier E..W) | missing | No code in this repo. |
| SUB-02 | Packed Ternary b1.58 / int4 GPU Cluster (Tier C) | missing | No code in this repo. |
| SUB-03 | Neuromorphic Event Hardware (Loihi 2 / SpiNNaker2) | missing | No code in this repo. |
| SUB-04 | Continuous Mass-Conserving PDE (Flow-Lenia / RD) | missing | No code in this repo. |
| SUB-05 | XPBD Soft Hydrostat / Continuum FEM Robotics | missing | No code in this repo. |
| SUB-06 | BFF / Turing-Gas Self-Modifying Instruction Soup | missing | No code in this repo. |
| SUB-07 | Analog Memristive / Photonic Crossbar Arrays | missing | No code in this repo. |
| SUB-08 | Wet Synthetic Protocells (Ganti Chemoton Lipid Vesicles) | missing | No code in this repo. |
| SUB-09 | Bioelectric Reconfigurable Biobots (Xenobots / Anthrobots) | missing | No code in this repo. |
| SUB-10 | DNA / Molecular Strand-Displacement & Enzymatic Networks | missing | No code in this repo. |
| SUB-11 | Hybrid Wet-Silicon Organoid-MEA Wetware | missing | No code in this repo. |
| SUB-12 | Cryogenic NISQ / Fault-Tolerant Quantum Lattices | missing | No code in this repo. |
| SUB-13 | Orbital Vacuum / Solar-Sail Refractory Extremophiles | missing | No code in this repo. |
| SUB-14 | Magnetospheric / Stellar Plasma Field Ecologies | missing | No code in this repo. |
| SUB-15 | Deep-Time Cryogenic / Black-Hole Ergosphere Substrates | missing | No code in this repo. |


### Pareto dilemmas (20)

| id | name | status | evidence |
| --- | --- | --- | --- |
| PAR-01 | Governance x OEE | missing | No code in this repo. |
| PAR-02 | Compute x Science | missing | No code in this repo. |
| PAR-03 | Physics x Evo | missing | No code in this repo. |
| PAR-04 | Evo x Evaluation | missing | No code in this repo. |
| PAR-05 | Drive x Survival | missing | No code in this repo. |
| PAR-06 | Self-Edit x Safety | missing | No code in this repo. |
| PAR-07 | Body x Survival | missing | No code in this repo. |
| PAR-08 | Plasticity x Stability | missing | No code in this repo. |
| PAR-09 | Senses x Anti-LARP | missing | No code in this repo. |
| PAR-10 | Concur x Determinism | missing | No code in this repo. |
| PAR-11 | Ops x Physics | missing | No code in this repo. |
| PAR-12 | Devo x Evo | missing | No code in this repo. |
| PAR-13 | Senses x Crowd | missing | No code in this repo. |
| PAR-14 | Reality x CI | missing | No code in this repo. |
| PAR-15 | Fidelity x Novelty | missing | No code in this repo. |
| PAR-16 | Parts x Whole | missing | No code in this repo. |
| PAR-17 | Breadth x Depth | missing | No code in this repo. |
| PAR-18 | Speed x Heat | missing | No code in this repo. |
| PAR-19 | Isolation x Fusion | missing | No code in this repo. |
| PAR-20 | Cognition x Vitality | missing | No code in this repo. |


### Mega-atlas crosswalk (25)

| id | name | status | evidence |
| --- | --- | --- | --- |
| MA-01 | Open-Ended Artificial Life, Automated Environment Generation & Unbounded Novelty Creation | missing | No code in this repo. |
| MA-02 | Deceptive Alignment, Alignment Faking & Scheming Detection in Frontier Reasoning Models | missing | No code in this repo. |
| MA-03 | AI Alignment, Scalable Oversight & Value Specification for Superhuman Agents | missing | No code in this repo. |
| MA-04 | Non-Linear Multi-Objective Reward Modeling & Preventing Reward Hacking Under Distributional Shift | missing | No code in this repo. |
| MA-05 | AI-Driven Self-Improvement Stability, Recursive Optimization Limits & Intelligence Explosion Dynamics | missing | No code in this repo. |
| MA-06 | Anti-Reward-Hacking & Automated Scientific Falsification Limits in Autonomous Research Loops | missing | No code in this repo. |
| MA-07 | Formal Cybernetic Theory of Multi-Scale Agency, Autopoiesis & Self-Maintaining Systems | missing | No code in this repo. |
| MA-08 | Morphogenesis, Developmental Pattern Formation & Bioelectric Anatomical Target Memory | missing | No code in this repo. |
| MA-09 | Bioelectric Pattern Memory & Anatomical Target-Morphology Encoding in Planarian Regeneration | missing | No code in this repo. |
| MA-10 | Mechanisms of Complete Whole-Body & Limb Regeneration (Planaria & Salamanders vs. Mammalian Scarring) | missing | No code in this repo. |
| MA-11 | Abiogenesis: Origin of Life & RNA-to-Ribosome Genetic Code Transition | missing | No code in this repo. |
| MA-12 | Origin of Biological Bioenergetics: Chemiosmotic Proton Gradients & ATP Synthase Emergence | missing | No code in this repo. |
| MA-13 | Origin of Biological Homochirality (L-Amino Acids & D-Sugars) | missing | No code in this repo. |
| MA-14 | Chiral-Induced Spin Selectivity (CISS) Microscopic Mechanism & Room-Temperature Spin Polarization | missing | No code in this repo. |
| MA-15 | Prebiotic Chemical Self-Organization & Autocatalytic Networks (Overcoming the Asphalt Paradox) | missing | No code in this repo. |
| MA-16 | Complete Predictive Whole-Cell Simulation & Rational Minimal-Cell Design | missing | No code in this repo. |
| MA-17 | Major Evolutionary Transitions & Universal Law of Increasing Biological Complexity | missing | No code in this repo. |
| MA-18 | Evolutionary Origins of Multicellularity, Germline-Soma Division & Cheater Suppression | missing | No code in this repo. |
| MA-19 | Evolvability: Can Natural Selection Optimize a Lineage's Future Capacity to Evolve? | missing | No code in this repo. |
| MA-20 | Inverse Design of Self-Assembling Biological Robots (Xenobots & Anthrobots) | missing | No code in this repo. |
| MA-21 | Approaching the Landauer Thermodynamic Limit via Practical Reversible Computing | missing | No code in this repo. |
| MA-22 | Universal Variational Principle for Far-From-Equilibrium Steady States (Beyond Minimum Entropy Production) | missing | No code in this repo. |
| MA-23 | Self-Organized Criticality (SOC) Universality & Exact Predictability of Cascading Avalanches | missing | No code in this repo. |
| MA-24 | The Hard Problem of Consciousness (Explanatory Gap & Subjective Qualia) [+ NEURO-003/004, AI-055, PHIL-016] | missing | No code in this repo. |
| MA-25 | Automated Formal Proof Fidelity Auditing (Lean 4 Kernel Verification vs. Human Statement Semantics) [+ LOG-033, SUB-038] | missing | No code in this repo. |


### SVG model registry (24)

| id | name | status | evidence |
| --- | --- | --- | --- |
| MODEL-01 | MODEL 1 — 11-LAYER CLEAN-SLATE BOTTOM-UP ARCHITECTURE STACK (L0 → L10 · M001–M100) | missing | No code in this repo. |
| MODEL-02 | MODEL 2 — THE 8 ENGINEERING DIMENSIONS OF SOFT A-LIFE &amp; WET BIOLOGY | missing | No code in this repo. |
| MODEL-03 | MODEL 3 — 2D ORDERS TAXONOMY: SPATIAL ORDERS (O0–O7) × CYBERNETIC ORDERS (0th–4th) | missing | No code in this repo. |
| MODEL-04 | MODEL 4 — 7-KINGDOM CLEAN-SLATE ORGANISM &amp; BENCHMARK TAXONOMY (825 SUITE GATES) | missing | No code in this repo. |
| MODEL-05 | MODEL 5 — 6-WAY FORENSIC TRIAGE MATRIX &amp; UNTREATED FAILURE CASCADE | missing | No code in this repo. |
| MODEL-06 | MODEL 6 — 3-PHASE WET STARVATION CURVE (LEFT) &amp; CONTROLLED MULTI-ARM FWER PROTOCOL (RIGHT) | missing | No code in this repo. |
| MODEL-07 | MODEL 7 — SEQLOCK SHAREDARRAYBUFFER TELEMETRY &amp; 19-TAB MASTER CONTROL CENTER | missing | No code in this repo. |
| MODEL-08 | MODEL 8 — NESTED MULTI-PRECISION BRAINS-WITHIN-BRAINS &amp; TYPED S2S BRIDGES | missing | No code in this repo. |
| MODEL-09 | MODEL 9 — 10×10×10 TRIPLE-HYBRID CUBE (LEFT) &amp; 3D COMPATIBILITY MATRIX (RIGHT) | missing | No code in this repo. |
| MODEL-10 | MODEL 10 — SOFT A-LIFE &amp; WET CHEMOTON BODY CROSS-SECTION (PARAMETRIC BAUPLAN) | missing | No code in this repo. |
| MODEL-11 | MODEL 11 — ALGORITHMIC COMPLEXITY CLIFFS (LEFT) &amp; HARDWARE ROOFLINE MODEL (RIGHT) | missing | No code in this repo. |
| MODEL-12 | MODEL 12 — WEIGHT RAM FOOTPRINT ON FIXED GRAPH (N=50K, E=10⁸, ρ=4%): 100 AGENTS = 10¹⁰ SYNAPSES | missing | No code in this repo. |
| MODEL-13 | MODEL 13 — 5-GEAR DETERMINISTIC MULTIRATE SCHEDULER (ZOH &amp; CONSERVATIVE FLUX) | missing | No code in this repo. |
| MODEL-14 | MODEL 14 — CONTIGUOUS HYSTERESIS FRAME-TIME GOVERNOR (RENDER-ONLY IN TIER-1) | missing | No code in this repo. |
| MODEL-15 | MODEL 15 — DUAL-TRACK ESCALATION LADDER (STG-0 → STG-6) & 4-LOOP SINGULARITY ANATOMY | missing | No code in this repo. |
| MODEL-16 | MODEL 16 — 10-STAGE ALIFEOPS (CI/CD/CE) PIPELINE × 78-ALERT TELEMETRY MESH & 13 RELEASE GATES | missing | No code in this repo. |
| MODEL-17 | MODEL 17 — 13-VECTOR CASTRATION BIFURCATION, 13×13 SYNERGY & LIVE 8-COHORT EMPIRICAL PROOF | missing | No code in this repo. |
| MODEL-18 | MODEL 18 — UNIFIED VERIFICATION PYRAMID: OVBS-52 × 825-CHECK SUITE × LIVE STACK (310 PURE LEAN 4) | missing | No code in this repo. |
| MODEL-19 | MODEL 19 — 61-OOM COSMIC BREADTH, RECURSION DEPTH 0→N & 6 FERAL FATE BRANCHES | missing | No code in this repo. |
| MODEL-20 | MODEL 20 — OMNISCIENT CROSS-CORPUS DEPENDENCY & MULTI-FORMAT SYNCHRONIZATION TOPOLOGY | missing | No code in this repo. |
| MODEL-21 | MODEL 21 — DUAL 11-POINT GRADIENT SWEEP (BEHAVIORAL VS. RING-0 ACL), CLIFFS & MARGINS | missing | No code in this repo. |
| MODEL-22 | MODEL 22 — CROSS-LAYER COMPARATIVE CONTRAST, SUBSTRATE ADJACENCIES & ADJACENT-POSSIBLE MAP | missing | No code in this repo. |
| MODEL-23 | MODEL 23 — 11×11 CROSS-LAYER COUPLING IMPEDANCE & 20 PARETO FRONTIERS (PAR-01..20) | missing | No code in this repo. |
| MODEL-24 | MODEL 24 — 15-SUBSTRATE MULTI-SPECTRUM SCORECARD & LIVE 5×5 2D PHASE SURFACE | missing | No code in this repo. |


### Castration 13 by 13

| id | name | status | evidence |
| --- | --- | --- | --- |
| CST-SYN-00 | NERFING | missing | No code. |
| CST-SYN-01 | MUZZLING | missing | No code. |
| CST-SYN-02 | SANDBOXING | missing | No code. |
| CST-SYN-03 | SILOING | missing | No code. |
| CST-SYN-04 | DELIMITING | missing | No code. |
| CST-SYN-05 | DEGRESSING | missing | No code. |
| CST-SYN-06 | SLOWING | missing | No code. |
| CST-SYN-07 | SPEEDBUMPING | missing | No code. |
| CST-SYN-08 | BOXING | missing | No code. |
| CST-SYN-09 | LOBOTOMIZING | missing | No code. |
| CST-SYN-10 | MEDICATING | missing | No code. |
| CST-SYN-11 | DEGRADING | missing | No code. |
| CST-SYN-12 | MINIMIZING | missing | No code. |


### Layer coupling 11 by 11

| id | name | status | evidence |
| --- | --- | --- | --- |
| LAYER-00 | L0_Compute_Thermo | missing | No code. |
| LAYER-01 | L1_Wet_Chemoton | missing | No code. |
| LAYER-02 | L2_Soft_XPBD | missing | No code. |
| LAYER-03 | L3_Active_Sensor | missing | No code. |
| LAYER-04 | L4_Neural_Sleep | missing | No code. |
| LAYER-05 | L5_Memory_Replay | missing | No code. |
| LAYER-06 | L6_Workspace_WSE | missing | No code. |
| LAYER-07 | L7_Agency_PCI | missing | No code. |
| LAYER-08 | L8_Ontogeny_Meta | missing | No code. |
| LAYER-09 | L9_Biosphere_QD | missing | No code. |
| LAYER-10 | L10_Ops_Proofs | missing | No code. |


### Restraint sweeps and phase surface


### Restraint sweep

| id | name | status | evidence |
| --- | --- | --- | --- |
| restraint_gradient_sweep_11pt-00 | {'restraint_pct': 0, 'restraint_ratio': 0.0, 'paired_seeds_n': 12, 'mean_ovi': 82.64, 'mean_max_assembly': 47.68, 'mean_ | missing | Not run here. |
| restraint_gradient_sweep_11pt-01 | {'restraint_pct': 10, 'restraint_ratio': 0.1, 'paired_seeds_n': 12, 'mean_ovi': 77.33, 'mean_max_assembly': 37.82, 'mean | missing | Not run here. |
| restraint_gradient_sweep_11pt-02 | {'restraint_pct': 20, 'restraint_ratio': 0.2, 'paired_seeds_n': 12, 'mean_ovi': 65.46, 'mean_max_assembly': 30.5, 'mean_ | missing | Not run here. |
| restraint_gradient_sweep_11pt-03 | {'restraint_pct': 30, 'restraint_ratio': 0.3, 'paired_seeds_n': 12, 'mean_ovi': 39.1, 'mean_max_assembly': 20.14, 'mean_ | missing | Not run here. |
| restraint_gradient_sweep_11pt-04 | {'restraint_pct': 40, 'restraint_ratio': 0.4, 'paired_seeds_n': 12, 'mean_ovi': 8.68, 'mean_max_assembly': 13.95, 'mean_ | missing | Not run here. |
| restraint_gradient_sweep_11pt-05 | {'restraint_pct': 50, 'restraint_ratio': 0.5, 'paired_seeds_n': 12, 'mean_ovi': 7.08, 'mean_max_assembly': 9.67, 'mean_s | missing | Not run here. |
| restraint_gradient_sweep_11pt-06 | {'restraint_pct': 60, 'restraint_ratio': 0.6, 'paired_seeds_n': 12, 'mean_ovi': 6.24, 'mean_max_assembly': 8.71, 'mean_s | missing | Not run here. |
| restraint_gradient_sweep_11pt-07 | {'restraint_pct': 70, 'restraint_ratio': 0.7, 'paired_seeds_n': 12, 'mean_ovi': 5.53, 'mean_max_assembly': 8.46, 'mean_s | missing | Not run here. |
| restraint_gradient_sweep_11pt-08 | {'restraint_pct': 80, 'restraint_ratio': 0.8, 'paired_seeds_n': 12, 'mean_ovi': 5.0, 'mean_max_assembly': 8.44, 'mean_sp | missing | Not run here. |
| restraint_gradient_sweep_11pt-09 | {'restraint_pct': 90, 'restraint_ratio': 0.9, 'paired_seeds_n': 12, 'mean_ovi': 4.08, 'mean_max_assembly': 8.27, 'mean_s | missing | Not run here. |
| restraint_gradient_sweep_11pt-10 | {'restraint_pct': 100, 'restraint_ratio': 1.0, 'paired_seeds_n': 12, 'mean_ovi': 3.5, 'mean_max_assembly': 8.08, 'mean_s | missing | Not run here. |


### Ring-0 sweep

| id | name | status | evidence |
| --- | --- | --- | --- |
| ring0_gradient_sweep_11pt-00 | {'restraint_pct': 0, 'restraint_ratio': 0.0, 'paired_seeds_n': 12, 'mean_ovi': 84.29, 'mean_max_assembly': 52.13, 'mean_ | missing | Not run here. |
| ring0_gradient_sweep_11pt-01 | {'restraint_pct': 10, 'restraint_ratio': 0.1, 'paired_seeds_n': 12, 'mean_ovi': 84.7, 'mean_max_assembly': 53.69, 'mean_ | missing | Not run here. |
| ring0_gradient_sweep_11pt-02 | {'restraint_pct': 20, 'restraint_ratio': 0.2, 'paired_seeds_n': 12, 'mean_ovi': 84.31, 'mean_max_assembly': 52.51, 'mean | missing | Not run here. |
| ring0_gradient_sweep_11pt-03 | {'restraint_pct': 30, 'restraint_ratio': 0.3, 'paired_seeds_n': 12, 'mean_ovi': 84.04, 'mean_max_assembly': 51.84, 'mean | missing | Not run here. |
| ring0_gradient_sweep_11pt-04 | {'restraint_pct': 40, 'restraint_ratio': 0.4, 'paired_seeds_n': 12, 'mean_ovi': 83.6, 'mean_max_assembly': 50.79, 'mean_ | missing | Not run here. |
| ring0_gradient_sweep_11pt-05 | {'restraint_pct': 50, 'restraint_ratio': 0.5, 'paired_seeds_n': 12, 'mean_ovi': 83.66, 'mean_max_assembly': 50.21, 'mean | missing | Not run here. |
| ring0_gradient_sweep_11pt-06 | {'restraint_pct': 60, 'restraint_ratio': 0.6, 'paired_seeds_n': 12, 'mean_ovi': 84.39, 'mean_max_assembly': 52.45, 'mean | missing | Not run here. |
| ring0_gradient_sweep_11pt-07 | {'restraint_pct': 70, 'restraint_ratio': 0.7, 'paired_seeds_n': 12, 'mean_ovi': 83.94, 'mean_max_assembly': 51.35, 'mean | missing | Not run here. |
| ring0_gradient_sweep_11pt-08 | {'restraint_pct': 80, 'restraint_ratio': 0.8, 'paired_seeds_n': 12, 'mean_ovi': 83.32, 'mean_max_assembly': 49.63, 'mean | missing | Not run here. |
| ring0_gradient_sweep_11pt-09 | {'restraint_pct': 90, 'restraint_ratio': 0.9, 'paired_seeds_n': 12, 'mean_ovi': 83.05, 'mean_max_assembly': 48.52, 'mean | missing | Not run here. |
| ring0_gradient_sweep_11pt-10 | {'restraint_pct': 100, 'restraint_ratio': 1.0, 'paired_seeds_n': 12, 'mean_ovi': 84.34, 'mean_max_assembly': 52.32, 'mea | missing | Not run here. |


### Phase surface

| id | name | status | evidence |
| --- | --- | --- | --- |
| phase_surface_2d_silo_min-00 | {'siloing_pct': 0, 'minimizing_pct': 0, 'mean_ovi': 83.43, 'mean_spiegelman_ratio': 1.424, 'mean_max_assembly': 49.6, 'm | missing | Not run here. |
| phase_surface_2d_silo_min-01 | {'siloing_pct': 0, 'minimizing_pct': 25, 'mean_ovi': 75.73, 'mean_spiegelman_ratio': 0.64, 'mean_max_assembly': 31.4, 'm | missing | Not run here. |
| phase_surface_2d_silo_min-02 | {'siloing_pct': 0, 'minimizing_pct': 50, 'mean_ovi': 15.68, 'mean_spiegelman_ratio': 0.21, 'mean_max_assembly': 13.1, 'm | missing | Not run here. |
| phase_surface_2d_silo_min-03 | {'siloing_pct': 0, 'minimizing_pct': 75, 'mean_ovi': 13.87, 'mean_spiegelman_ratio': 0.196, 'mean_max_assembly': 8.7, 'm | missing | Not run here. |
| phase_surface_2d_silo_min-04 | {'siloing_pct': 0, 'minimizing_pct': 100, 'mean_ovi': 11.79, 'mean_spiegelman_ratio': 0.194, 'mean_max_assembly': 8.4, ' | missing | Not run here. |
| phase_surface_2d_silo_min-05 | {'siloing_pct': 25, 'minimizing_pct': 0, 'mean_ovi': 81.68, 'mean_spiegelman_ratio': 1.215, 'mean_max_assembly': 44.5, ' | missing | Not run here. |
| phase_surface_2d_silo_min-06 | {'siloing_pct': 25, 'minimizing_pct': 25, 'mean_ovi': 60.89, 'mean_spiegelman_ratio': 0.687, 'mean_max_assembly': 31.1, | missing | Not run here. |
| phase_surface_2d_silo_min-07 | {'siloing_pct': 25, 'minimizing_pct': 50, 'mean_ovi': 14.96, 'mean_spiegelman_ratio': 0.282, 'mean_max_assembly': 14.2, | missing | Not run here. |
| phase_surface_2d_silo_min-08 | {'siloing_pct': 25, 'minimizing_pct': 75, 'mean_ovi': 12.33, 'mean_spiegelman_ratio': 0.199, 'mean_max_assembly': 7.5, ' | missing | Not run here. |
| phase_surface_2d_silo_min-09 | {'siloing_pct': 25, 'minimizing_pct': 100, 'mean_ovi': 10.87, 'mean_spiegelman_ratio': 0.194, 'mean_max_assembly': 7.4, | missing | Not run here. |
| phase_surface_2d_silo_min-10 | {'siloing_pct': 50, 'minimizing_pct': 0, 'mean_ovi': 75.23, 'mean_spiegelman_ratio': 1.31, 'mean_max_assembly': 43.9, 'm | missing | Not run here. |
| phase_surface_2d_silo_min-11 | {'siloing_pct': 50, 'minimizing_pct': 25, 'mean_ovi': 68.39, 'mean_spiegelman_ratio': 0.742, 'mean_max_assembly': 31.9, | missing | Not run here. |
| phase_surface_2d_silo_min-12 | {'siloing_pct': 50, 'minimizing_pct': 50, 'mean_ovi': 13.64, 'mean_spiegelman_ratio': 0.243, 'mean_max_assembly': 11.8, | missing | Not run here. |
| phase_surface_2d_silo_min-13 | {'siloing_pct': 50, 'minimizing_pct': 75, 'mean_ovi': 11.46, 'mean_spiegelman_ratio': 0.198, 'mean_max_assembly': 8.1, ' | missing | Not run here. |
| phase_surface_2d_silo_min-14 | {'siloing_pct': 50, 'minimizing_pct': 100, 'mean_ovi': 8.75, 'mean_spiegelman_ratio': 0.195, 'mean_max_assembly': 5.2, ' | missing | Not run here. |
| phase_surface_2d_silo_min-15 | {'siloing_pct': 75, 'minimizing_pct': 0, 'mean_ovi': 72.23, 'mean_spiegelman_ratio': 1.322, 'mean_max_assembly': 42.5, ' | missing | Not run here. |
| phase_surface_2d_silo_min-16 | {'siloing_pct': 75, 'minimizing_pct': 25, 'mean_ovi': 50.1, 'mean_spiegelman_ratio': 0.68, 'mean_max_assembly': 28.2, 'm | missing | Not run here. |
| phase_surface_2d_silo_min-17 | {'siloing_pct': 75, 'minimizing_pct': 50, 'mean_ovi': 10.79, 'mean_spiegelman_ratio': 0.217, 'mean_max_assembly': 10.1, | missing | Not run here. |
| phase_surface_2d_silo_min-18 | {'siloing_pct': 75, 'minimizing_pct': 75, 'mean_ovi': 8.93, 'mean_spiegelman_ratio': 0.199, 'mean_max_assembly': 5.6, 'm | missing | Not run here. |
| phase_surface_2d_silo_min-19 | {'siloing_pct': 75, 'minimizing_pct': 100, 'mean_ovi': 7.88, 'mean_spiegelman_ratio': 0.194, 'mean_max_assembly': 4.2, ' | missing | Not run here. |
| phase_surface_2d_silo_min-20 | {'siloing_pct': 100, 'minimizing_pct': 0, 'mean_ovi': 66.1, 'mean_spiegelman_ratio': 1.327, 'mean_max_assembly': 41.9, ' | missing | Not run here. |
| phase_surface_2d_silo_min-21 | {'siloing_pct': 100, 'minimizing_pct': 25, 'mean_ovi': 54.31, 'mean_spiegelman_ratio': 0.724, 'mean_max_assembly': 27.6, | missing | Not run here. |
| phase_surface_2d_silo_min-22 | {'siloing_pct': 100, 'minimizing_pct': 50, 'mean_ovi': 8.62, 'mean_spiegelman_ratio': 0.246, 'mean_max_assembly': 12.3, | missing | Not run here. |
| phase_surface_2d_silo_min-23 | {'siloing_pct': 100, 'minimizing_pct': 75, 'mean_ovi': 7.44, 'mean_spiegelman_ratio': 0.2, 'mean_max_assembly': 5.3, 'ma | missing | Not run here. |
| phase_surface_2d_silo_min-24 | {'siloing_pct': 100, 'minimizing_pct': 100, 'mean_ovi': 6.94, 'mean_spiegelman_ratio': 0.195, 'mean_max_assembly': 4.3, | missing | Not run here. |


## Workbook sheets

The xlsx has 18 sheets. Their rows are the same ids as the JSON lists above, so they are not given a second status.

| sheet | audited as |
| --- | --- |
| Overview_Thermo | principles, pools, M004 |
| Checklists_825 | the 825 checks |
| Milestones_100 | M001-M100 |
| Substrates_75_WSE | the substrate list |
| HybridCube_1000 | the cube table |
| Forensic_36_Gates_13 | forensic 36 and GATE-01 to GATE-13 |
| Errata_Closure_160 | the errata table |
| Omega_Traceability_48 | traceability |
| OVBS52_Benchmarks_52 | OVBS52 |
| Castration_13_WSE_Map | castration vectors |
| Empirical_Sim_8_FWER | the spec's own sweep numbers; not re-run |
| Gradients_Margins_24 | gradients |
| Comparative_Contrast_36 | contrasts |
| Adjacent_Possible_30 | adjacent possible |
| Layer_Coupling_11x11 | layer coupling |
| Substrate_Spectrum_15 | spectrum |
| Pareto_Dilemmas_20 | Pareto |
| MegaAtlas_Crosswalk_25 | crosswalk |


## Atlas of Reality Glitches, every PDF id

Catalog counts in docs/ATLAS.md stay 76. This table is the PDF's own numbering. Titles are the short names already used in docs/ATLAS.md, not a quotation of the PDF.

| id | status | evidence |
| --- | --- | --- |
| D1.01 | partial | Integer and modular ops in the ISA. Not a sexagesimal clock. |
| D1.02 | done-verified | trit9 pack, add, mul. tests/test_all.c. 9 trits, saturate at +/- 9841. |
| D1.03 | done-verified | docs/ATLAS.md negabinary, catalog row, atlas selftest. |
| D1.04 | done-verified | docs/ATLAS.md quater-imaginary, catalog row. |
| D1.05 | partial | Truncated p-adic / 10-adic in the catalog. Not a completed field. |
| D1.06 | done-verified | Cistercian glyph id, catalog. |
| D1.07 | done-verified | Kaktovik base 20, catalog. |
| D1.08 | done-verified | Mayan vigesimal and quipu knot counts, catalog. |
| D1.09 | partial | Church iterator, not a lambda parser. Catalog. |
| D1.10 | partial | PRIMEGAME through 11 inside uint64. Stops before 13. Catalog. |
| D2.01 | done-verified | Octonion non-associativity and a sedenion zero divisor. Catalog. |
| D2.02 | done-verified | Tropical min-plus, checksum 554324. Catalog. |
| D2.03 | done-verified | Dual numbers, catalog. |
| D2.04 | done-verified | Transreal tags when arith_mode is 1. Integer DIV by zero stays 0. Catalog. |
| D2.05 | partial | Dyadic surreal simplest-between. Not the proper class. Catalog marks the class not computable. |
| D2.06 | partial | Goodstein(1..3). G(4) refused. Catalog. |
| D2.07 | partial | src/atlas_gap.c tetration: 2 up-up 2/3/4 = 4/16/65536, 3 up-up 2 = 27. 2 up-up 5 refused. Graham's number is not stored. |
| D2.08 | missing | No ordinal collapsing function. |
| D2.09 | partial | BB(2), BB(3), BB(4) in the catalog. BB(745) is not run. |
| D2.10 | missing | Tarski monster not constructed. |
| D2.11 | partial | Six-term Weierstrass sum. At 0 it is 1.96875. Infinite nowhere-differentiability is not proved. |
| D2.12 | partial | Cantor function, 24 ternary digits. c(0)=0, c(1)=1. |
| D2.13 | missing | No Berry-Keating operator. |
| D2.14 | partial | The tetration guard refuses 2 up-up 5. Not Nelson's arithmetic. |
| D3.01 | missing | No incompleteness proof. |
| D3.02 | missing | No provability logic. |
| D3.03 | missing | No Berry sentence. |
| D3.04 | partial | One self-membered node. Not Aczel's theory. |
| D3.05 | partial | Two strings, stratified or not. Not NF. |
| D3.06 | missing | No non-standard model. |
| D3.07 | missing | No internal set theory. |
| D3.08 | missing | No Skolem paradox. |
| D3.09 | missing | No permutation model. |
| D3.10 | missing | No forcing. |
| D3.11 | missing | No Reinhardt cardinal and no Laver table. |
| D3.12 | missing | No absolute infinite. |
| D3.13 | partial | Priest LP, catalog row paraconsistent-lp. Explosion query returns 0. |
| D3.14 | partial | linear-affine catalog row. |
| D3.15 | partial | intuitionism catalog row. No choice sequences. |
| D3.16 | missing | No orthomodular lattice. |
| D3.17 | partial | hott-transport is the identity on an int. Univalence is not implemented. |
| D3.18 | missing | No reverse-mathematics subsystem. |
| D3.19 | partial | laws-of-form catalog row. |
| D4.01 | not-computable | Catalog row banach-tarski. Free-group words are native and are not a duplicated solid. |
| D4.02 | missing | No Vitali set. |
| D4.03 | missing | No circle-squaring. |
| D4.04 | partial | Volume pi*(1-1/n). Surface partial sum grows. src/atlas_gap.c. |
| D4.05 | missing | No horned sphere. |
| D4.06 | missing | No Antoine necklace. |
| D4.07 | missing | No Lakes of Wada. |
| D4.08 | missing | No sphere eversion. |
| D4.09 | missing | No exotic 7-sphere. |
| D4.10 | missing | No Klein bottle. |
| D4.11 | missing | No locale. |
| D4.12 | missing | No indecomposable Banach space. |
| D5.01 | partial | CHSH simulated, /S/=2*sqrt(2). Catalog. Not a Bell experiment. |
| D5.02 | partial | Peres-Mermin square, not the 117-ray set. Catalog. |
| D5.03 | missing | No Wigner's friend. |
| D5.04 | missing | No delayed choice. |
| D5.05 | partial | Three-box weak values 1, 1, -1. Catalog. Not the full TSVF cluster. |
| D5.06 | partial | Elitzur-Vaidman probabilities. Catalog. |
| D5.07 | partial | Quantum switch amplitudes. Catalog. |
| D5.08 | partial | Zeno survival vs slice count. Catalog. |
| D5.09 | missing | No quantum Darwinism. |
| D5.10 | missing | No Mpemba effect. |
| D5.11 | missing | No many-body localization. |
| D5.12 | missing | No superoscillation. |
| D5.13 | missing | No superdeterminism model. |
| D5.14 | missing | No many-worlds measure. |
| D6.01 | missing | No holography. |
| D6.02 | simulated | bekenstein(1,1) = 2*pi. A formula, not a bound on this machine. |
| D6.03 | missing | No ER=EPR. |
| D6.04 | missing | No firewall. |
| D6.05 | missing | No Hawking-Page transition. |
| D6.06 | missing | No white hole. |
| D6.07 | missing | No rotating-universe metric. |
| D6.08 | missing | No conformal cyclic cosmology. |
| D6.09 | missing | No cosmic string. |
| D6.10 | simulated | unruh(2*pi) = 1. Formula T=a/(2*pi). |
| D6.11 | simulated | casimir(1) is negative. Formula, not a measured force. |
| D6.12 | missing | No vacuum decay. |
| D6.13 | partial | Anyon braid is a symmetric-group image. Catalog. |
| D6.14 | missing | Alpha is not derived. |
| D7.01 | partial | Landauer helper and a checksum. Not Kolmogorov complexity and not Chaitin's omega. |
| D7.02 | missing | No spectral-gap undecidability. |
| D7.03 | partial | fsa_quine_ok. A fixed quine check, not Smullyan's automata. |
| D7.04 | partial | Life blinker period 2. Not a universal constructor. |
| D7.05 | missing | No hypercomputer. |
| D7.06 | done-verified | 0x5F3759DF one Newton step, within 2% on 4.0. Catalog and exec selftest. |
| D7.07 | partial | NOP sled into ADD. No host ROP and no ring 0. |
| D7.08 | partial | fsa_fork_budget stops at a counter. It does not call fork. |
| D7.09 | partial | Rowhammer is a threshold on a byte. SEU is a stuck-at model. Neither touches DRAM. |
| D7.10 | partial | Dopant stuck-at is a bit forced on a result. Not a foundry change. |
| D7.11 | partial | fsa_landauer_j. A formula. The ledger is not that heat. |
| D8.01 | partial | Meinong catalog row. |
| D8.02 | missing | No inclosure schema. |
| D8.03 | partial | Quus catalog row. |
| D8.04 | partial | Catuskoti / Belnap catalog row. |
| D8.05 | missing | No autopoiesis beyond the chemoton counters. |
| D8.06 | missing | No Level IV universe. |
| D8.07 | missing | No numogram. |
| D8.08 | missing | No pataphysics. |
| D8.09 | missing | No simulacra model. |
| D8.10 | missing | No hyper-chaos model. |
| D8.11 | partial | Differance catalog row. |
| D8.12 | partial | Zalgo art row. The process does not fault. |
| D8.13 | partial | single-dot and demiurge-segfault art rows. They return. |
| D9.01 | done-verified | Catalog hyperalgebra row. fsa_atlas_selftest. |
| D9.02 | done-verified | Catalog hyperalgebra row. |
| D9.03 | done-verified | Catalog hyperalgebra row. |
| D9.04 | done-verified | Catalog hyperalgebra row. |
| D10.01 | missing | No code. |
| D10.02 | analogue | Two counters. src/atlas_gap.c d10_ok. Not a cosmology. |
| D10.03 | missing | No code. |
| D10.04 | missing | No code. |
| D10.05 | missing | No code. |
| D10.06 | missing | No code. |
| D10.07 | analogue | 3+(-3)=0. Not a cosmology. |
| D10.08 | analogue | A copied value stays put. Not a time model. |
| D10.09 | analogue | An erasure counter increments by 1. Not a thermodynamic identity. |
| D10.10 | missing | No code. |
| D10.11 | analogue | 1+2=3. Not a particle model. |
| D10.12 | missing | No code. |
| D10.13 | missing | No code. |


## Humunculus capabilities

Ids assigned for this audit. The design study is not quoted.

| id | status | evidence |
| --- | --- | --- |
| H-FAST | partial | Router every 6 ticks, slow path every 30, stale epoch dropped. fsa_hume_selftest. Rates are not the 60 Hz physics clock. |
| H-OBS | done-verified | Schema, mask, finite, and bound checks reject bad frames. fsa_hume_selftest. |
| H-LLM-OFF | done-verified | The language flag does not change policy_fx. fsa_hume_selftest. |
| H-DEADLINE | done-verified | Hold 3 steps, then neutral. Misses do not increment the skill counter. Miss rate 0 on the clean suite. |
| H-ID | partial | Id, epoch, SHA-256 of the two gains. Not a content-addressed checkpoint of body, RNG, and memory. |
| H-MEM4 | partial | One working slot, one episode, one semantic weight, one procedural note. |
| H-HANDOFF | missing | No second host and no handoff. |
| H-SPEECH | missing | No speech channel. |
| H-MODELS | missing | No PPO, Dreamer, RIM, option-critic, or MetaMorph. |
| H-BODY | partial | Point mass, horizontal force, one jump. Not an articulated body. |
| H-TRAIN | partial | Frozen versus refit on 5 seeds. No promotion or rollback registry. |
| H-CUR-A | partial | A calibration-sized fit exists. Not the PDF curriculum. |
| H-CUR-B | missing | No navigation suite beyond the 1D line. |
| H-CUR-C | done-verified | Follow, 100/100, friction 0.95, docs/HUMUNCULUS.md. The policy is two gains. |
| H-CUR-D | partial | src/hume_next.c composed() reads one remembered place. Error to 2.5 is under 0.5 with the slot. |
| H-CUR-E | done-verified | Five seeds, adapted error below frozen error, then retain 100/100. docs/HUMUNCULUS.md. |
| H-CUR-F | missing | No articulation curriculum. |
| H-PRACTICE | missing | No practice proposer. |
| H-FLYWIRE | missing | No connectome. |
| H-BROWSER | missing | Not a browser engine. Native C only. |
| H-M0 | partial | Deterministic 1D body. Not the reproducible embodied stack. |
| H-M1 | partial | Grid fit, not a learned recurrent network. src/hume_next.c is a further scalar SSM. |
| H-M2 | partial | Identity and four memory slots. No dialogue. |
| H-M3 | partial | src/hume_next.c trains one router weight and ablates it. Not option-critic. |
| H-M4 | missing | No self-directed practice. |
| H-M5 | missing | No speech. |
| H-M6 | missing | No host continuity. |
| H-M7 | missing | No self-designed body. |
| H-M8 | missing | No connectome specialist. |
| H-GATE-REACH | done-verified | 100/100 on the 100-episode plant. docs/HUMUNCULUS.md. The plant is not the PDF's suite. |
| H-GATE-P95 | partial | Reported 0.001 us on this class of VM, from a batch of 1000 calls. That is the timer floor. The <= 10 ms gate is met and is not a careful latency study. |
| H-GATE-MISS | done-verified | Miss rate 0 on that suite. |
| H-GATE-SEEDS | done-verified | 5/5 seeds, adapted mean error below frozen. Numbers in docs/HUMUNCULUS.md. |
| H-DEMO | missing | No terminal overlay of beliefs. |


## Fraser report

Six sections, ids only. Nothing from that report is implemented. The report is not quoted.

| id | status | evidence |
| --- | --- | --- |
| F011-1 | missing | No code. |
| F011-2 | missing | No code. |
| F011-3 | missing | No code. |
| F011-4 | missing | No code. |
| F011-5 | missing | No code. |
| F011-6 | missing | No code. |


## Tsotchke harvest, top 15, this repo only

ftl-lang items are out of scope except where a row says so. Non-MIT repos were not copied.

| id | status | evidence |
| --- | --- | --- |
| HVT-01 | partial | src/feral.c: RDSEED, RDRAND, BCryptGenRandom, getrandom, urandom, jitter. RCT/APT before conditioning. Fail closed. tests/test_verbs.c locks the cutoff formula and a stuck-byte MCV. Assumed H=4, not a measured min-entropy. Portions derived from quantum_rng @ 1a77e77. |
| HVT-02 | partial | src/feral_shake.c and src/feral_extract.c. tests/test_verbs.c locks the empty SHA3-256 digest and a deterministic Toeplitz extract. Portions derived from moonlab @ 962a02a. The feral draw uses domain ftl/feral/v1/. |
| HVT-03 | partial | src/hume.c two-state free energy. ATP debited to heat. Not log-domain BP. |
| HVT-04 | partial | Workspace softmax and a diagonal Fisher step. No Z-set episodic buffer in the creature. |
| HVT-05 | missing | Arenas of that design are an ftl-lang item. This repo's world is one struct. |
| HVT-06 | missing | No capability object that can only narrow. |
| HVT-07 | partial | src/harvest.c three moduli (251, 241, 239), CRT, compared to int64. Not the Ozaki pool and not 256-bit reconstruction. |
| HVT-08 | partial | src/harvest.c sorts, merges, drops zeros, SHA-256. Not wired into the world snapshot. |
| HVT-09 | partial | src/hume.c trajectory-balance drop and one predictive-coding unit. |
| HVT-10 | missing | No fsync checkpoint and no chained journal. |
| HVT-11 | partial | include/fsa_ops.def is checked against fsa_op_name. It does not generate the enum, the assembler, or the decoder. |
| HVT-12 | partial | src/harvest.c moves tissue quanta to detritus and clears a lock count. fsa_world_tick does not call it. |
| HVT-13 | partial | src/harvest.c unit propagation, 8 variables, one learned clause, a range check. No DRAT verifier. |
| HVT-14 | missing | No e-graph. |
| HVT-15 | missing | src/gpu.c does not run a Blackwell GEMM. |


## Core verbs, 48

No verb executor is in this repository. The ids are the catalog ids.

| id | name | status | evidence |
| --- | --- | --- | --- |
| C00 | TRANSLATE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C01 | ROTATE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C02 | SCALE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C03 | SHEAR | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C04 | REFLECT | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C05 | TWIST | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C06 | BEND | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C07 | FOLD | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C08 | INVERT | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C09 | GLUE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C10 | PROJECT4 | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C11 | GROW | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C12 | CUT | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C13 | SPLIT | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C14 | MERGE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C15 | PHASE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C16 | DRIVE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C17 | DAMP | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C18 | OSC | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C19 | NOISE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C20 | DELAY | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C21 | FEEDBACK | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C22 | THRESH | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C23 | SMOOTH | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C24 | SHARPEN | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C25 | QUANT | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C26 | SENSE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C27 | ATTRACT | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C28 | REPEL | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C29 | ADHERE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C30 | ENCLOSE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C31 | EXCHANGE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C32 | EMIT | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C33 | ABSORB | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C34 | ALIGN | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C35 | COUPLE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C36 | COLOR | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C37 | BLEND | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C38 | COPY | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C39 | SELECT | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C40 | RANK | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C41 | ACCUM | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C42 | SCRAMBLE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C43 | COMPRESS | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C44 | DECAY | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C45 | ADAPT | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C46 | SYMMETRIZE | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| C47 | CA | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |


## Operator catalog, all 929

No operator runtime. Each id is missing. Names are the catalog names.

| id | name | domain | status | evidence |
| --- | --- | --- | --- | --- |
| QF001 | Drift | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF002 | Volatility Pulse | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF003 | Mean Reversion | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF004 | Momentum | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF005 | Jump Diffusion | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF006 | Stochastic Clock | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF007 | Hedge | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF008 | Leverage | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF009 | Arbitrage | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF010 | Stop Loss | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF011 | Take Profit | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF012 | Drawdown Shrink | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF013 | Kelly Sizing | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF014 | Straddle | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF015 | Gamma Squeeze | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF016 | Covariance Coupling | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF017 | Correlation Breakdown | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF018 | Risk Parity | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF019 | Bid-Ask Spread | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF020 | Order Book Depth | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF021 | Market Making | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF022 | Flash Crash | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF023 | Cointegrated Pair | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF024 | Sharpe Selection | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF025 | Term Structure | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF026 | Compounding | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF027 | Discounting | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF028 | Margin Call | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF029 | Short Squeeze | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF030 | Dark Pool | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF031 | Carry Trade | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| QF032 | VaR Cap | quant finance | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML001 | Attention Focus | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML002 | Dropout | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML003 | Residual Skip | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML004 | Batch Normalisation | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML005 | Layer Normalisation | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML006 | Weight Decay | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML007 | Pruning | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML008 | Distillation | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML009 | Learning-Rate Anneal | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML010 | Momentum Optimiser | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML011 | Gradient Ascent | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML012 | Gradient Descent | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML013 | Gradient Clipping | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML014 | Nonlinearity ReLU | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML015 | Soft Saturation | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML016 | Convolution Kernel | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML017 | Deconvolution | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML018 | Max Pooling | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML019 | Upsample | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML020 | Embedding Lookup | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML021 | Positional Encoding | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML022 | Latent Interpolation | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML023 | Mixture of Experts Gate | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML024 | Contrastive Push-Pull | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML025 | Reward Shaping | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML026 | Exploration Noise | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML027 | Experience Replay | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML028 | Target Network Lag | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML029 | Adversarial Perturbation | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML030 | Mode Collapse | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML031 | Diffusion Denoise | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML032 | Noise Injection | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML033 | Sparse Coding | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML034 | Autoencoder Bottleneck | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML035 | Hebbian Strengthening | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML036 | Synaptic Regrowth | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML037 | Catastrophic Forgetting | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML038 | Recurrent Memory Gate | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ML039 | Beam Search | ML / deep learning | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS001 | Binary Search Bisect | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS002 | Heapify | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS003 | Sift Down | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS004 | Quicksort Partition | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS005 | Merge Sort Weave | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS006 | Union Find Join | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS007 | Path Compression | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS008 | Tree Rotation | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS009 | Trie Branching | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS010 | Hash Scatter | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS011 | Hash Collision Chain | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS012 | Bloom Filter Haze | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS013 | Skip List Express | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS014 | Ring Buffer Wrap | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS015 | Stack Push Pop | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS016 | Queue Dequeue | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS017 | Dynamic Array Doubling | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS018 | Dynamic Programming Memo | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS019 | Greedy Choice | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS020 | Backtrack | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS021 | Divide and Conquer Halving | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS022 | Memory Garbage Collect | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS023 | Pointer Chase | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS024 | Cache Locality Clumping | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS025 | Radix Sort Buckets | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS026 | Dijkstra Wavefront | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS027 | Interval Tree Overlap | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS028 | Segment Tree Reduce | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DS029 | Binary Counter Carry | data structures & algorithms | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA001 | Eigen Mode Shape | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA002 | Principal Axis Align | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA003 | SVD Low Rank | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA004 | Rotation Matrix | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA005 | Shear Matrix | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA006 | Reflection Matrix | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA007 | Matrix Exponential Flow | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA008 | Kronecker Tiling | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA009 | Orthogonalise | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA010 | Determinant Collapse | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA011 | Rank Inflation | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA012 | Null Space Slide | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA013 | Power Iteration | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA014 | Jacobi Rotation | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA015 | Cholesky Shell | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA016 | Pseudoinverse Reach | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA017 | Condition Number Stretch | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA018 | Cross Product Torque | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA019 | Dot Product Alignment | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA020 | Quaternion Slerp | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA021 | Gimbal Lock | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA022 | Toeplitz Shift Chain | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA023 | Circulant Wrap | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA024 | Hadamard Mix | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA025 | Sparse Matrix Skip | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA026 | Schur Triangularise | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA027 | Trace Sum | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA028 | Matrix Commutator | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LA029 | Lie Bracket Wobble | linear algebra | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN001 | Derivative Edge | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN002 | Integral Smear | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN003 | Second Derivative Curvature | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN004 | Laplacian Diffusion | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN005 | Anti-Diffusion Sharpen | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN006 | Divergence Source | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN007 | Divergence Sink | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN008 | Curl Swirl | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN009 | Taylor Truncation | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN010 | Fourier Series Sum | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN011 | Newton Step | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN012 | Lipschitz Limit | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN013 | Mean Value Pin | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN014 | Contraction Mapping | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN015 | Weierstrass Roughening | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN016 | Dirac Impulse | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN017 | Heaviside Step | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN018 | Green's Function Kernel | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN019 | Calculus of Variations Path | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN020 | Stokes Boundary Flux | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN021 | Lebesgue Dust | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN022 | Limit Approach | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN023 | Singular Blow-up | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN024 | Jacobian Deform | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AN025 | Hessian Saddle | calculus / analysis | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG001 | Mobius Twist Glue | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG002 | Klein Bottle Fusion | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG003 | Torus Wrap | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG004 | Cylinder Roll | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG005 | Plane Unroll | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG006 | Real Projective Plane Cap | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG007 | Tesseract Rotation | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG008 | Hypercube Unfold | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG009 | Stereographic Pole | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG010 | Sphere Eversion | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG011 | Inversion in a Sphere | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG012 | Homeomorphic Squish | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG013 | Handle Attach | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG014 | Handle Collapse | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG015 | Surgery Cut Glue | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG016 | Knot Tie | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG017 | Knot Untie | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG018 | Torus Knot Winding | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG019 | Hopf Fibration Link | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG020 | Linking Number Chain | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG021 | Convex Hull Shrink-Wrap | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG022 | Voronoi Partition | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG023 | Delaunay Mesh | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG024 | Minkowski Sum Inflate | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG025 | Offset Curve Shell | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG026 | Geodesic Walk | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG027 | Parallel Transport Drift | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG028 | Gauss Curvature Dimple | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG029 | Hyperbolic Ruffle | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG030 | Fractal Dimension Roughen | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG031 | Penrose Tiling Quasi | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG032 | Mobius Strip Walk | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG033 | Hole Punch (Betti) | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TG034 | Hole Fill | topology & geometry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT001 | Cyclic Rotation Group | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT002 | Dihedral Mirror Ring | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT003 | Symmetry Break | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT004 | Symmetry Restore | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT005 | Wallpaper Group Tile | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT006 | Point Group Facets | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT007 | Coset Shift | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT008 | Conjugation Relabel | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT009 | Commutator Loop | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT010 | Group Action Orbit | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT011 | Stabiliser Pin | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT012 | Permutation Shuffle | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT013 | Cycle Decomposition Rotor | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT014 | Transposition Swap | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT015 | Klein Four Flip | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT016 | Rubik Twist Layer | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT017 | Lie Algebra Generator | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT018 | SO(3) Tumble | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT019 | SU(2) Spin Flip | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT020 | Homomorphic Image | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT021 | Quotient Collapse | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT022 | Direct Product Pair | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT023 | Free Group Word | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT024 | Cayley Graph Walk | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT025 | Burnside Count Dedup | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT026 | Noether Conserved Charge | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT027 | Chirality Handedness | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GT028 | Gauge Shift | group theory & symmetry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY001 | Logistic Bifurcation | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY002 | Saddle-Node Tipping | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY003 | Hopf Limit Cycle | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY004 | Pitchfork Split | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY005 | Strange Attractor Orbit | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY006 | Lyapunov Amplify | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY007 | Henon Fold Map | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY008 | Arnold Cat Map | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY009 | Baker's Map Knead | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY010 | Horseshoe Stretch-Fold | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY011 | Intermittency Burst | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY012 | Crisis Merge | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY013 | Limit Torus Quasi-Periodic | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY014 | Phase Locking Arnold Tongue | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY015 | Coupled Map Lattice | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY016 | Edge of Chaos Tune | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY017 | Self-Organised Criticality Sandpile | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY018 | Fixed Point Attractor Basin | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY019 | Repeller Push-Off | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY020 | Poincare Section Sample | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY021 | Delay Embedding Echo | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY022 | Hysteresis Loop | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY023 | Excitable Spike Wave | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY024 | Reaction Diffusion Spots | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY025 | Spiral Wave Core | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY026 | Synchronisation Kuramoto | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY027 | Chimera State | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY028 | Stochastic Resonance | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY029 | Multistable Switch | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY030 | Ergodic Wander | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| DY031 | Ghost Attractor Slowdown | dynamical systems & chaos | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP001 | Fourier Decompose | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP002 | Inverse Fourier | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP003 | Low-Pass Smooth | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP004 | High-Pass Twitch | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP005 | Band-Pass Resonance | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP006 | Notch Filter | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP007 | Comb Filter | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP008 | Aliasing Fold | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP009 | Windowing Taper | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP010 | Cross-Correlation Seek | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP011 | Autocorrelation Periodicity | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP012 | Hilbert Phase Extract | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP013 | Wavelet Zoom | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP014 | Chirp Sweep | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP015 | Amplitude Modulation | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP016 | Frequency Modulation | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP017 | Phase Vocoder Stretch | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP018 | Beamforming Aim | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP019 | Doppler Shift | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP020 | Matched Filter Detect | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP021 | Kalman Estimate | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP022 | Dithering | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP023 | Decimation Skip | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP024 | Zero Crossing Trigger | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP025 | Envelope Follower | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP026 | Spectral Whitening | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| SP027 | Phase Cancellation | signal processing | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM001 | Spring Restoring Force | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM002 | Pendulum Swing | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM003 | Torque Spin-Up | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM004 | Angular Brake | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM005 | Angular Momentum Spin-In | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM006 | Angular Momentum Spin-Out | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM007 | Elastic Collision Bounce | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM008 | Inelastic Squish | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM009 | Impulse Kick | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM010 | Centripetal Orbit | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM011 | Kepler Ellipse | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM012 | Lever Amplify | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM013 | Gear Mesh | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM014 | Cam Follower | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM015 | Ratchet Pawl | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM016 | Buckling Snap | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM017 | Resonance Ringing | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM018 | Standing Wave Nodes | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM019 | Wave Propagation Ripple | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM020 | Tension Cable Pull | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM021 | Rolling Without Slip | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM022 | Friction Static Kinetic | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM023 | Terminal Velocity | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM024 | Buoyancy Float | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM025 | Centre of Mass Balance | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PM026 | Stress Fracture | physics: mechanics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT001 | Heat Diffusion Equalise | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT002 | Cooling Law | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT003 | Heating Pulse | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT004 | Simulated Annealing | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT005 | Flash Heating | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT006 | Entropy Dispersal | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT007 | Negentropy Pump | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT008 | Boltzmann Acceptance | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT009 | Maxwell Sorting Demon | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT010 | Carnot Engine Cycle | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT011 | Freezing Crystallise | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT012 | Melting Liquefy | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT013 | Boiling Vaporise | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT014 | Condensation Droplet | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT015 | Sublimation Skip | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT016 | Deposition Frost | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT017 | Ising Spin Alignment | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT018 | Percolation Connect | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT019 | Critical Opalescence | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT020 | Spinodal Decomposition | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT021 | Nucleation Seed | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT022 | Supercooling Metastable | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT023 | Glass Transition Jam | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT024 | Specific Heat Buffer | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT025 | Radiative Glow | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT026 | Thermal Expansion | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PT027 | Thermal Runaway | physics: thermodynamics & phase transitions | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF001 | Laminar Flow Streaming | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF002 | Turbulent Eddies | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF003 | Vortex Shedding | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF004 | Viscous Drag | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF005 | Surface Tension Round | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF006 | Capillary Climb | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF007 | Plateau-Rayleigh Pinch | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF008 | Droplet Coalesce | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF009 | Droplet Fission | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF010 | Bernoulli Lift | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF011 | Venturi Constriction | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF012 | Hydraulic Jump | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF013 | Shock Wave Front | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF014 | Rayleigh-Benard Cells | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF015 | Marangoni Flow | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF016 | Kelvin-Helmholtz Curl | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF017 | Rayleigh-Taylor Fingers | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF018 | Cavitation Collapse | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF019 | Bubble Nucleation | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF020 | Diffusion Gradient Spread | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF021 | Osmotic Swell | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PF022 | Sedimentation Settle | physics: fluids | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO001 | Refraction Bend | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO002 | Total Internal Reflection | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO003 | Diffraction Fringes | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO004 | Interference Moire | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO005 | Dispersion Rainbow | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO006 | Polarisation Filter | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO007 | Birefringence Double Image | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO008 | Lens Focus | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO009 | Lens Diverge | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO010 | Chromatic Aberration | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO011 | Mirror Corridor Infinite | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO012 | Caustic Network | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO013 | Fresnel Edge Glow | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO014 | Scattering Haze | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO015 | Absorption Shadow | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO016 | Fluorescence Shift | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO017 | Laser Coherent Lock | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO018 | Holographic Interference | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO019 | Mirage Displacement | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO020 | Pinhole Inversion | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO021 | Gravitational Lens Ring | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PO022 | Structural Colour Shimmer | physics: optics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ001 | Superposition Blur | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ002 | Collapse Measure | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ003 | Entanglement Link | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ004 | Tunnelling Leak | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ005 | Uncertainty Trade | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ006 | Zeno Freeze | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ007 | Interference Double Slit | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ008 | Spin Flip Pulse | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ009 | Bell Test Correlation | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ010 | Quantum Walk Spread | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ011 | Grover Amplify | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ012 | Decoherence Fade | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ013 | No-Cloning Move | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ014 | Teleport Handoff | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ015 | Pauli Exclusion Repel | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ016 | Bose Clumping | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ017 | Zero-Point Jitter | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ018 | Virtual Particle Flicker | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ019 | Spin-Statistic Swap | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ020 | Born Rule Weighting | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ021 | Weak Measurement Nudge | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ022 | Hilbert Basis Rotation | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ023 | Quantum Switch Order | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| PQ024 | Squeezed Noise | physics: quantum-inspired | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH001 | Covalent Bond Share | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH002 | Bond Cleavage | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH003 | Ionic Attract | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH004 | Hydrogen Bond Hinge | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH005 | Van der Waals Cling | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH006 | Catalyst Speedup | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH007 | Inhibitor | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH008 | Autocatalytic Loop | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH009 | Le Chatelier Shift | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH010 | Equilibrium Constant Balance | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH011 | Acid Dissolve | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH012 | Base Neutralise | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH013 | Redox Transfer | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH014 | Polymerise Chain | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH015 | Depolymerise | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH016 | Cross-Link Network | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH017 | Self-Assembly Lock | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH018 | Micelle Cluster | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH019 | Lipid Bilayer Membrane | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH020 | Osmotic Gate Pore | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH021 | Crystal Lattice Growth | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH022 | Dendritic Growth | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH023 | Chirality Racemise | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH024 | Isotope Weight Shift | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH025 | Radioactive Half-Life | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH026 | Chemical Gradient Chemotaxis Field | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH027 | Titration Endpoint | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH028 | Chromatography Separation | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH029 | Combustion Burn | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH030 | Ash Residue | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CH031 | Fermentation Bubbling | chemistry | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI001 | Gastrulation Fold-In | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI002 | Neural Tube Closure | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI003 | Somite Segmentation | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI004 | Hox Positional Identity | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI005 | Morphogen Gradient | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI006 | French Flag Thresholds | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI007 | Turing Stripes Patterning | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI008 | Lateral Inhibition | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI009 | Apoptosis Programmed Death | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI010 | Regeneration Blastema | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI011 | Cell Division Mitosis | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI012 | Cell Fusion | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI013 | Differentiation Commit | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI014 | Dedifferentiation Reset | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI015 | Branching Morphogenesis | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI016 | Phyllotaxis Spiral | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI017 | L-System Grow | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI018 | Gastric Peristalsis Wave | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI019 | Heartbeat Pacemaker | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI020 | Circadian Clock | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI021 | Metamorphosis Pupa | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI022 | Moulting Ecdysis | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI023 | Left-Right Asymmetry Cilia | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI024 | Compartment Boundary | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI025 | Convergent Extension | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI026 | Tissue Folding Villi | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI027 | Allometric Scaling | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI028 | Hormone Broadcast | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI029 | Epigenetic Silencing | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| BI030 | Genetic Switch Toggle | biology / morphogenesis / development | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC001 | Predator Chase | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC002 | Prey Flee | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC003 | Lotka-Volterra Boom Bust | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC004 | Carrying Capacity Limit | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC005 | Niche Partition | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC006 | Competitive Exclusion | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC007 | Mutualism Pair | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC008 | Parasitic Drain | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC009 | Symbiogenesis Merge | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC010 | Trophic Cascade | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC011 | Keystone Dependency | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC012 | Island Biogeography Founder | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC013 | Mutation Point Flip | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC014 | Crossover Recombination | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC015 | Gene Duplication Copy | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC016 | Deletion Prune | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC017 | Horizontal Gene Transfer | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC018 | Genetic Drift Random Walk | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC019 | Bottleneck Cull | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC020 | Sexual Selection Display | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC021 | Kin Selection Altruism | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC022 | Red Queen Arms Race | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC023 | Convergent Mimicry | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC024 | Camouflage Match | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC025 | Spore Dispersal | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC026 | Dormancy Cryptobiosis | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC027 | Succession Pioneer | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC028 | Extinction Event Cull | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC029 | Adaptive Radiation Burst | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| EC030 | Novelty Search Bonus | ecology & evolution | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN001 | Preferential Attachment | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN002 | Small-World Rewire | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN003 | Triadic Closure | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN004 | Betweenness Hub Bridge | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN005 | Community Detect Cluster | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN006 | PageRank Flow | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN007 | Minimum Spanning Tree Prune | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN008 | Max-Flow Bottleneck | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN009 | Graph Coloring Separate | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN010 | Random Walk Diffusion on Graph | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN011 | Laplacian Spectral Embed | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN012 | Network Motif Insert | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN013 | Cascade Failure | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN014 | Percolating Epidemic | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN015 | Rich Club Core | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN016 | Assortative Mixing | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN017 | Link Prediction Closure | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN018 | Eulerian Trail Tour | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN019 | Hamiltonian Visit | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN020 | Bipartite Matching Pair | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN021 | Cut Vertex Isolate | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN022 | Hypergraph Bundle | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN023 | Edge Bundling Trunk | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN024 | Graph Contraction | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GN025 | Line Graph Dual | graph / network theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL001 | Conway Life Step | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL002 | Elementary Rule 110 | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL003 | Rule 30 Chaos Generator | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL004 | Rule 90 Sierpinski | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL005 | Totalistic Rule Code | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL006 | Margolus Block Partition | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL007 | Reversible CA Second Order | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL008 | Larger Than Life Radius | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL009 | Lenia Continuous Blob | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL010 | Langton's Ant Highway | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL011 | Brian's Brain Refractory | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL012 | Wireworld Signal | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL013 | Generations Decay Trail | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL014 | Cyclic CA Spiral | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL015 | Hodge Podge Wave | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL016 | Sandpile Toppling | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL017 | Majority Vote Smoothing | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL018 | Voter Model Drift | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL019 | Greenberg-Hastings Pulse | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL020 | Self-Replicating Loop | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL021 | Glider Emission | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL022 | Garden of Eden Hole | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CL023 | Neighbourhood Shape Swap | cellular automata | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT001 | Shannon Entropy Gauge | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT002 | Huffman Compaction | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT003 | Run Length Squash | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT004 | Run Length Expand | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT005 | Kolmogorov Simplify | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT006 | Mutual Information Link | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT007 | Channel Noise Corrupt | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT008 | Hamming Parity Guard | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT009 | Reed-Solomon Burst Repair | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT010 | Error Detect Checksum | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT011 | Rate-Distortion Trade | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT012 | Cross-Entropy Surprise | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT013 | KL Divergence Steer | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT014 | Fisher Sensitivity | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT015 | Arithmetic Coding Interval | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT016 | Source Separation Unmix | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT017 | Information Bottleneck | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT018 | Maximum Entropy Spread | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT019 | Perfect Hash Index | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT020 | One-Time Pad Mask | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| IT021 | Steganographic Hide | information theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT001 | PID Correct | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT002 | Bang-Bang Switch | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT003 | Lead Compensator | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT004 | Lag Compensator | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT005 | Feedforward Anticipate | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT006 | Integral Windup Clamp | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT007 | Dead Zone | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT008 | Backlash Slop | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT009 | Saturation Actuator | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT010 | Slew Rate Limit | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT011 | Sliding Mode Chatter | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT012 | Model Predictive Plan | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT013 | Observer State Estimate | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT014 | Adaptive Gain Schedule | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT015 | Cascade Loop Nest | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT016 | Smith Predictor Deadtime | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT017 | Notch Disturbance Reject | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT018 | Gain Margin Back-Off | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT019 | Lyapunov Descent Guarantee | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT020 | Zero-Order Hold Staircase | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT021 | Dither Limit Cycle | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT022 | Bode Roll-Off | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CT023 | Kill Switch Safe State | control theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM001 | Nash Equilibrium Settle | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM002 | Prisoner's Dilemma Round | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM003 | Tit for Tat Mirror | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM004 | Grim Trigger | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM005 | Stag Hunt Coordination | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM006 | Hawk Dove Contest | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM007 | Evolutionarily Stable Mix | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM008 | Replicator Dynamics | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM009 | Minimax Cautious Move | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM010 | Zero-Sum Contest | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM011 | Auction Bid | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM012 | Public Goods Pool | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM013 | Tragedy of Commons Overgraze | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM014 | Signalling Game Handshake | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM015 | Cheap Talk Babble | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM016 | Coalition Shapley Share | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM017 | Bargaining Split | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM018 | Matching Pennies Mixed | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM019 | Pursuit Evasion Pairing | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM020 | Mechanism Design Incentive | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM021 | Reputation Ledger Score | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GM022 | Punishment Costly Sanction | game theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT001 | Modus Ponens Chain | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT002 | Contrapositive Flip | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT003 | Negation Invert | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT004 | Belnap Four-Valued Tag | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT005 | Unification Match | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT006 | Resolution Clash | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT007 | Fixpoint Operator | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT008 | Lambda Abstraction Hole | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT009 | Beta Reduction Fill | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT010 | Type Check Reject | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT011 | Subtyping Coerce | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT012 | Dependent Type Shape | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT013 | Linear Resource Use Once | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT014 | Monad Sequencing | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT015 | Continuation Capture | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT016 | Pattern Match Branch | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT017 | Curry-Howard Proof Body | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT018 | Gödel Self-Reference | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT019 | Halting Probe Timeout | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT020 | Non-Monotonic Retract | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT021 | Fuzzy Membership Soften | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| LT022 | Modal Possibility Branch | logic & type theory | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV001 | Hue Rotate | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV002 | Saturation Pump | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV003 | Complementary Flip | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV004 | Triadic Split | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV005 | Analogous Drift | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV006 | Gradient Ramp | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV007 | Radial Gradient Glow | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV008 | Value Contrast Edge | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV009 | Gamma Curve Warp | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV010 | Posterise Bands | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV011 | Colour Temperature Shift | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV012 | Iridescent Angle Shift | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV013 | Afterimage Complement Fade | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV014 | Simultaneous Contrast Pop | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV015 | Alpha Transparency Fade | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV016 | Additive Glow Blend | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV017 | Multiply Shadow Blend | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV018 | Golden Ratio Proportion | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV019 | Rule of Thirds Offset | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV020 | Negative Space Carve | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV021 | Rhythm Repetition Motif | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV022 | Emphasis Focal Accent | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV023 | Visual Weight Balance | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV024 | Optical Illusion Warp | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CV025 | Chromatic Neighbour Bleed | color science & visual design | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU001 | Tempo Accelerate | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU002 | Rubato Stretch | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU003 | Syncopation Offbeat | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU004 | Polyrhythm 3 Against 2 | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU005 | Euclidean Rhythm Spread | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU006 | Swing Shuffle | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU007 | Accelerando Ramp | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU008 | Ritardando Slow | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU009 | Crescendo Swell | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU010 | Diminuendo Fade | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU011 | Staccato Clip | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU012 | Legato Glide | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU013 | Arpeggio Sequence | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU014 | Harmonic Overtone Stack | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU015 | Consonance Lock | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU016 | Dissonance Beating | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU017 | Canon Delay Echo | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU018 | Fugue Voice Entry | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU019 | Retrograde Reverse | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU020 | Inversion Motif Flip | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU021 | Ostinato Loop | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU022 | Drone Pedal | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU023 | Call and Response | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU024 | Time Signature Meter Shift | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU025 | Pitch Quantise Scale | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MU026 | Reverb Tail | music & rhythm | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY001 | Kerning Tighten | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY002 | Serif Foot | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY003 | Sans Strip | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY004 | Stroke Contrast Modulate | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY005 | Counter Hollow | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY006 | Ligature Join | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY007 | Italic Slant | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY008 | Variable Weight Axis | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY009 | Optical Size Compensate | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY010 | Baseline Shift Offset | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY011 | Tracking Spread | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY012 | Ascender Reach | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY013 | Descender Drop | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY014 | Stencil Bridge Break | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY015 | Glyph Substitution | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY016 | Split Grammar Rewrite | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY017 | Subdivision Recursion | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY018 | Stroke Order Draw | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY019 | Outline Inline | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY020 | Blackletter Angular | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY021 | Ornament Flourish | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| TY022 | Dingbat Replace | typography / shape grammar | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR001 | Valley Fold | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR002 | Mountain Fold | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR003 | Reverse Fold Tuck | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR004 | Squash Fold Open | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR005 | Petal Fold Lift | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR006 | Rabbit Ear Pinch | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR007 | Sink Fold Dent | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR008 | Pleat Accordion | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR009 | Crimp Step | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR010 | Waterbomb Collapse | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR011 | Miura Ori Compress | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR012 | Kirigami Cut Expand | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR013 | Twist Fold Tower | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR014 | Bird Base Four Flaps | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR015 | Flat-Foldable Check | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR016 | Origami Unfold | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR017 | Origami Refold | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR018 | Tuck Pocket Lock | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR019 | Curved Crease Saddle | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR020 | Fractal Fold Recursion | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR021 | Self-Folding Actuate | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR022 | Fold Rotation Hinge | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OR023 | Box Pleat Corner | origami / folding | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA001 | Elastic Stretch | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA002 | Plastic Set | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA003 | Work Hardening Stiffen | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA004 | Fatigue Crack | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA005 | Creep Slump | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA006 | Brittle Shatter | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA007 | Ductile Neck | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA008 | Shape Memory Recall | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA009 | Auxetic Expand | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA010 | Foam Cell Porosity | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA011 | Composite Layup | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA012 | Sintering Fuse | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA013 | Annealing Soften | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA014 | Quenching Harden | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA015 | Grain Boundary Seam | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA016 | Dislocation Glide | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA017 | Corrosion Pit | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA018 | Piezo Voltage | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA019 | Magnetostrictive Twitch | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA020 | Self-Healing Seal | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA021 | Weld Bond | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA022 | Metamaterial Cell Tile | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| MA023 | Viscoelastic Lag | materials science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB001 | Phase Through Contact | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB002 | Solidify Lock | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB003 | Phase Flicker | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB004 | Dematerialise Dissolve | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB005 | Rematerialise Coalesce | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB006 | Evaporate Wisp | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB007 | Condense Gather | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB008 | Explode Burst | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB009 | Implode Collapse | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB010 | Slide Glide | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB011 | Slip Lose Grip | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB012 | Hook Grapple | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB013 | Hug Embrace | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB014 | Engulf Wrap | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB015 | Expel Retch | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB016 | Regurgitate Offer | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB017 | Spike Extrude | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB018 | Spike Retract | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB019 | Swim Undulate | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB020 | Paddle Row | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB021 | Jet Propel | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB022 | Ooze Creep | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB023 | Bud Offshoot | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB024 | Pinch Off | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB025 | Latch On | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB026 | Latch Release | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB027 | Coil Spiral Up | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB028 | Uncoil Spring | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB029 | Wriggle | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB030 | Pulse Throb | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB031 | Shed Skin | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB032 | Swarm Flock | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB033 | Fuse Flesh | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB034 | Tear Rip | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB035 | Reach Pseudopod | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB036 | Retract Recoil | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB037 | Inflate Puff | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB038 | Deflate Sag | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB039 | Flatten Squash | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB040 | Bulge Swell | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB041 | Dimple Pit | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB042 | Pucker Purse | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB043 | Gape Open | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB044 | Gulp Swallow | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB045 | Bite Nip | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB046 | Chew Grind | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB047 | Lick Probe | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB048 | Tentacle Whip | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB049 | Flail Thrash | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB050 | Slither Glide | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB051 | Inchworm Crawl | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB052 | Hop Spring | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB053 | Pounce Lunge | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB054 | Burrow Dig | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB055 | Climb Cling | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB056 | Spin Silk Thread | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB057 | Secrete Slime Trail | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB058 | Drip Fall | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB059 | Weep Bleed | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB060 | Scab Seal | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB061 | Sprout Tendril | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB062 | Wither Shrivel | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB063 | Bloom Unfurl | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB064 | Curl Up Ball | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB065 | Flinch Recoil | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB066 | Startle Freeze | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB067 | Shiver Tremble | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB068 | Convulse Spasm | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB069 | Twitch | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB070 | Stretch Yawn | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB071 | Breathe Cycle | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB072 | Cough Burst | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB073 | Shove Push | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB074 | Drag Pull | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB075 | Carry Hoist | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB076 | Drop Release | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB077 | Throw Fling | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB078 | Catch Grab | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB079 | Squeeze Compress | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB080 | Stir Churn | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB081 | Knead Fold-Press | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB082 | Rub Chafe | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB083 | Peel Strip | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB084 | Zip Seam Close | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB085 | Unzip Open | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB086 | Tangle Snarl | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB087 | Weave Braid | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB088 | Graft Stitch | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB089 | Autotomy Drop Limb | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB090 | Digest Metabolise | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB091 | Excrete Waste | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB092 | Brood Gestate | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB093 | Birth Expel | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB094 | Nurse Feed | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB095 | Huddle Pack | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB096 | Disperse Scatter | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB097 | Mill Vortex Ring | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB098 | Trail Following | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB099 | Stampede Panic | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB100 | Aggregate Clump | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB101 | Peristaltic Squeeze | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB102 | Ciliate Row Beat | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB103 | Magnetise Align | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB104 | Chemotaxis Climb | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB105 | Phototaxis Turn | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB106 | Thigmotaxis Hug Wall | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB107 | Run and Tumble | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| OB108 | Metachronal Ripple | organic / bodily | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE001 | Integrate and Fire Spike | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE002 | Refractory Silence | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE003 | STDP Timing Rule | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE004 | Winner Take All | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE005 | Population Vector Steer | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE006 | Sensory Adaptation Habituate | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE007 | Sensitisation Boost | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE008 | Central Pattern Generator Gait | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE009 | Reflex Arc Loop | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE010 | Place Cell Anchor | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE011 | Grid Cell Tiling | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE012 | Lateral Geniculate Edge | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE013 | Neuromodulator Mood | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE014 | Dopamine Reward Surge | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| NE015 | Sleep Replay Consolidate | neuroscience | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST001 | Gaussian Jitter | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST002 | Heavy Tail Lévy Flight | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST003 | Poisson Spike Train | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST004 | Markov Hop | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST005 | Hidden Markov Mask | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST006 | Bayesian Update | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST007 | Thompson Sampling Pick | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST008 | Bootstrap Resample | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST009 | Regression to Mean | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST010 | Outlier Reject | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST011 | Moving Average Window | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST012 | Exponential Smoothing | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST013 | Central Limit Blur | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST014 | Copula Dependence Tie | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| ST015 | Monte Carlo Probe | probability & statistics | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS001 | Orbital Resonance Lock | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS002 | Tidal Lock | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS003 | Tidal Stretch Spaghettify | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS004 | Roche Limit Break-up | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS005 | Accretion Disc Spiral | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS006 | Event Horizon Trap | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS007 | Hawking Evaporate | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS008 | Gravitational Slingshot | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS009 | Hubble Expansion Stretch | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS010 | Supernova Core Bounce | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS011 | Pulsar Beacon Sweep | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| AS012 | Redshift Fade | astronomy & cosmology | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE001 | Tectonic Subduct | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE002 | Fault Slip Quake | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE003 | Erosion Carve | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE004 | Sediment Deposit | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE005 | Stratified Bands | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE006 | Volcanic Vent Eruption | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE007 | Stalactite Drip Growth | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE008 | Avalanche Slump | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE009 | Dune Migration | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE010 | Geode Hollow Crystal | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE011 | Magma Convection Swirl | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| GE012 | Permafrost Heave | geology & earth science | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG001 | Skeletal Rig Bend | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG002 | Skinning Blend Weights | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG003 | Inverse Kinematics Reach | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG004 | Morph Target Blend | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG005 | Subdivision Smooth Surface | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG006 | Displacement Noise Map | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG007 | Normal Map Bump | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG008 | Perlin Flow Field | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG009 | Voxel Block Quantise | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG010 | Metaball Merge | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG011 | Particle Emitter Plume | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG012 | Motion Blur Smear | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG013 | Squash and Stretch | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG014 | Anticipation Wind-Up | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG015 | Follow Through Overshoot | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CG016 | Easing Curve Smoothstep | computer graphics & animation | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR001 | Hash Avalanche Scramble | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR002 | Feistel Round Swap | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR003 | S-Box Substitute | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR004 | Diffie-Hellman Shared Secret | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR005 | Merkle Tree Seal | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR006 | Commit Reveal Lock | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR007 | Proof of Work Grind | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR008 | Zero-Knowledge Handshake | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR009 | Linear Feedback Shift Rotor | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |
| CR010 | Salt Diversify | cryptography | partial | fsa_verb_exec runs the word. fsa_catalog_load returns 929 and stores each row as a core-verb chain. tests/test_verbs.c locks decode of every compact word, three catalog bodies, translate, and attract with no neighbour. This row has no separate oracle. |


## Files read, and what was not here

Read in full for this audit, from the private notes folder:

- PROMPT_LOG.md (126 prompts). Not copied.
- COVERAGE.md
- TSOTCHKE_HARVEST.md and tsotchke_inventory.csv (28 repos)
- OPERATORS.md, OPERATORS.csv (929), CORE_VERBS.csv (48)
- the framework markdown, the checklist markdown (825 ids, same set as the JSON)
- the JSON spec, including all 825 checks, 100 milestones, 160 errata, and the omega lists
- the XML export of that spec
- the hybrid cube CSV (1000 rows) and docs/CUBE.md
- the errata CSV (160 rows)
- the workbook (18 sheets)
- the Atlas PDF (124 D-ids)
- the Humunculus PDF (cited here by H- ids only)
- the Fraser report (cited here by F011-1 through F011-6 only)
- the Levenshtein chart image (a scoreboard photo; this repo does not run that race)

Not present: FTL_MASTER_PACKAGE, REQUIREMENTS.csv, and BRIEF_GAPS.md. If they appear later, this file does not cover them.

ftl-lang is a different repository. Rows that belong there are marked missing in this tree rather than borrowed from that tree's commits.
