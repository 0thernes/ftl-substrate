# Audit: verbs, soup, feral, viewer

Date: 2026-12-14. This file scores the code on `main` in this repository against the owner's notes. It does not copy private source documents. Prompt numbers are identifiers only. `FTL_MASTER_PACKAGE` (the note that would add `REQUIREMENTS.csv`, `BRIEF_GAPS.md`, and `STYLES`) was not in the notes folder when this audit was written.

Status words:

| word | meaning |
| --- | --- |
| done-verified | the behavior runs and a test in `tests/test_verbs.c` or `tests/test_all.c` fails if it breaks |
| partial | some of the behavior exists, or it exists without the measurement the requirement asks for |
| missing | not in this tree |

## What was read

| source | size read |
| --- | --- |
| prompt log | 126 prompts, P001–P126 |
| operator catalog | 929 data rows plus the companion write-up and `CORE_VERBS.csv` (48 rows) |
| harvest note and the 28-repo inventory | full |
| clean-slate framework markdown | headings through §11 |
| creature checklist markdown | headings through Part 6 |
| framework JSON | 25 top-level keys, including 825 checks, 100 milestones, 10 principles |
| hybrid cube CSV | 1000 cells |
| errata CSV | 160 rows |
| workbook | 18 sheet names |
| framework XML | present; same package as the JSON |
| Atlas PDF | present; mapped only by the section list already used in `docs/ATLAS.md` |
| Humunculus PDF | present; not quoted |
| Fraser Price report | present; not quoted |
| Levenshtein chart image | present |

Counts from those files: 126 prompts, 48 core verbs, 929 derived operators, 10 principles, 825 checks (500+100+100+40+25+24+14+12+10), 100 milestones, 1000 cube cells, 160 errata rows, 18 workbook sheets, 13 of 28 harvested repos marked MIT in the inventory.

## One measured run (lab, seed 11, 10 creatures, 40 ticks)

Printed by `ftl demo soup` on this VM. Not a 5070 Ti number.

| measurement | value |
| --- | --- |
| catalog rows loaded | 929 |
| population at tick 10 | 18 |
| population at tick 40, selection and drift | 0 and 0 |
| births / deaths, both arms | 8 / 18 |
| diversity at the end | 0 (nobody left) |
| verbs fired / local no-ops / unpaid | 152 / 200 / 2352 |
| verb bench | 3.67×10^7 verbs/s |
| ledger residual | 0 |
| hash with a JSON dump and `ui_open` set | unchanged |
| decode on the 10 founders before the run | energy 1.000, lineage 1.000, age 1.000, verb bits 1.000 |
| CPU grid, 64 cells, 30 frames | about 9.4×10^4 frames/s |

A separate controlled set of 16 creatures in `tests/test_verbs.c` scored the same 1.000 on those four channels. Feral on this machine used RDSEED, 125 draws, chain check passed, replay hash matched.

Bonds in that demo: 3. That is not engulfing, budding as a stable behavior, or a personality difference. The probe counters were 0 because the population was already dead.

## Prompt requirements that this tree was supposed to carry

| id | requirement, paraphrased | status | evidence |
| --- | --- | --- | --- |
| P001–P008, P050, P053, P071–P079 | a new stack under ordinary languages, with measured speed, not a claim of picoseconds | partial | FSA-1 and the existing bench stay in `docs/ISA.md` and `README.md`. This change does not add a picosecond path. |
| P009–P014, P017, P111, P116 | the user is A-Life, not a chat model | partial | the soup has no fitness function. It is still a small particle loop. |
| P018, P019, P080, P081, P119 | the Atlas math PDF is in the stack | partial | `docs/ATLAS.md` and `src/atlas.c` predate this change. This audit did not re-score every Atlas row. |
| P024–P027 | push to `main`, no pull requests | done-verified | this commit is on `main`. |
| P030–P032, P045, P061, P062, P103, P104 | open-ended, no fixed cap, feral, it keeps going | partial | genomes and the verb table grow until `malloc` fails. Host fuel, call depth, and several lists below still cap behavior. The 40-tick demo died out. |
| P036–P038, P042, P064, P068 | movement and behavior beyond a gradient: phase, melt, engulf, and the rest | partial | the 48 verbs and 929 catalog macros exist. Local verbs no-op with nothing in range (`tests/test_verbs.c`). Engulf as SENSE+ENCLOSE+ABSORB is the catalog row, executed only if a genome calls it. The demo did not show engulfing. |
| P038, P064 | continuous angles, not 8 directions only | partial | compact `b` is still 8 directions. A PARAM word carries Q16.16 or posit16 and 2–4 axis components. Test: a 1.5 Q16.16 translate. |
| P046–P049, P065, P117 | One Lab-scale stacked effects, about 100× a typical A-Life picture | missing | seed effect kinds are 14 integers. The page does not stack a deep effect tree on the GPU. |
| P060 | 48 is not a cap | partial | 48 atoms plus inverses, plus 929 macros, plus creature DEF. Call depth stops at 32. Per-tick fuel is `4 * words + 64`. |
| P063, P067, P090 | millions or billions of colors | partial | OKLCH is three Q16.16 fields, not a palette index, and the state is not clamped to sRGB. The provenance grid then paints one of 12 sRGB colors. |
| P066, P086, P088, P089, P099 | on the order of 10^5 Unicode glyphs, mixable | partial | any `uint32` is stored. Tests use U+1F600, U+10FFFF, and 0x00FFFFFF. Outlines ship for Noto Sans (about 2,840 cmap entries) and Noto Sans Symbols 2. No SDF atlas of the whole set. |
| P091, P092, P101 | shimmer, sparkle, glow, translucency, and the rest of light, unlimited | partial | seed material channels exist and a macro id can name a new one. Evaluation of an unknown channel only nudges hue. Sparkle is one pixel from velocity. |
| P094–P102, P096, P097 | styles, any mix, including any three | partial | 18 seed styles. A style macro can be defined (`tests/test_verbs.c`). The viewer does not blend three styles. |
| P105–P109 | evolution, devolution, emergence, pruning, death, adoption, hybrids, morphs, reactive behavior | partial | bit flip, insert, delete, a material tweak, and macro-izing run at birth. Death moves wallets to detritus. Pruning is the CUT verb, not a measured loss of unused verbs. No adoption protocol beyond EXCHANGE copying one DEF. |
| P118 | visuals must be falsifiable, not cosmetic | partial | `docs/VISUAL_PROVENANCE.md`. Grid decode is 1.000 on the test set. The ecology view's radial gradient is not decoded. |
| P121, P122 | Core Ultra 9 275HX and RTX 5070 Ti 12 GB | missing | this VM has no NVIDIA device. FPS and VRAM on that GPU were not measured. |
| P126 | MIT / Apache / CC, non-commercial | partial | A prior commit on `main` licenses the code as PolyForm Noncommercial 1.0.0 and the docs as CC BY-NC. This change did not pick that. MIT notices for the harvested entropy files are in `docs/THIRD_PARTY.md`. |

## Clean-slate principles

| id | status | evidence |
| --- | --- | --- |
| P1 clean-room | partial | verb and soup code in this change is written here. MIT entropy code is copied with notices. |
| P2 11-pool ledger | done-verified | `fsa_ledger_ok` after soup ticks; demo residual 0. Kinetic and elastic pools are not booked from the springs. |
| P3 no cosmetic parts | partial | the grid channels are functions of state. The ecology glow is a radial gradient. See the cosmetic list. |
| P4 Philox and seed classes | done-verified | lab soup uses Philox. The older seed-class tests still live in `tests/test_all.c`. |
| P5 soft body, chemoton, death | partial | springs and a glue spring. Not XPBD. Death is real. The ring world's chemoton is unchanged and was not re-proved here. |
| P6 multi-arm statistics | missing | one selection arm and one drift arm, one seed. No Holm correction. |
| P7 anti-LARP mutants | partial | older fixtures in `tests/test_all.c`. The soup does not run those five mutants. |
| P8 open-ended ontogeny | partial | variable genomes and births. The measured run died. No metamorphosis sequence. |
| P9 observer does not change the hash | done-verified | `ui_open`, a JSON write, and `fsa_render_grid` leave the hash unchanged. |
| P10 arenas and multirate | partial | the ring world still has the 5-gear clock. The soup reallocates. |

The 825 checks, the 100-milestone DAG past the older M001–M015 claim, the 10 weight-space operators, the 748-run Omega sweep, and the 13 release gates are missing as executed work. `docs/WORLD.md` still describes M001–M015 for the ring forager. `make` built `tests/test_all.c` and it reported 0 failures after this change. That is not a re-count of 825 checks.

Cube: `spec/alife_cube_v3.csv` is the 1000-cell table already in the tree. This change does not move the native/adapter/roadmap counts.

Errata: 160 rows in the register. This change does not close a new errata id.

Workbook sheets present, not executed: Overview_Thermo, Checklists_825, Milestones_100, Substrates_75_WSE, HybridCube_1000, Forensic_36_Gates_13, Errata_Closure_160, Omega_Traceability_48, OVBS52_Benchmarks_52, Castration_13_WSE_Map, Empirical_Sim_8_FWER, Gradients_Margins_24, Comparative_Contrast_36, Adjacent_Possible_30, Layer_Coupling_11x11, Substrate_Spectrum_15, Pareto_Dilemmas_20, MegaAtlas_Crosswalk_25.

## Operators

| item | status | evidence |
| --- | --- | --- |
| 48 core verbs as functions | partial | `fsa_apply_op` has a case for each. Several cases are thin: SELECT only skips, SPLIT calls divide, MERGE zeroes the neighbour, DECAY is only the ATP charge. |
| codes 48–63 negate the body verbs | done-verified | decode test |
| a=0 identity, word 0 is a no-op | done-verified | all 65536 words with a nibble of 0 decode as identity; word 0 does not move or charge |
| 929 catalog macros | done-verified | `fsa_catalog_load` returns 929. Engulf Wrap is SENSE, ENCLOSE, ABSORB. Mean Reversion is FEEDBACK, DAMP. |
| visual-only catalog rows do not move bodies | done-verified | a call of the first visual-only row leaves position and ATP |
| local verbs no-op when isolated | done-verified | ATTRACT with an empty field |
| creature-defined macros, inherited by copy, copied by EXCHANGE | done-verified | DEF then CALL moves; EXCHANGE lengthens the neighbour genome |
| unbounded call index | partial | the old 8-word reject is gone. An index still folds into a `uint64` for the first four words. Longer keys are stored and compared. A call deeper than 32 returns. |

## Feral entropy

| item | status | evidence |
| --- | --- | --- |
| RDSEED, RDRAND, getrandom, `/dev/random`, `/dev/urandom`, jitter | partial | the chain is in `src/feral.c`. This host's demo used RDSEED. The others were not the one that served the draws. |
| Windows `BCryptGenRandom` | partial | compiled only under `_WIN32`. Not run here. |
| fail closed | done-verified | a mask of zero halts. A health feed of identical bytes fails the repetition test. |
| RCT and APT | partial | formulas match the harvested cutoff. APT window is fixed at 512. Not a certified SP 800-90B run. |
| most-common-value estimate | done-verified | constant bytes score under 0.1 bit; 0..255 scores over 4 |
| SHAKE256 | done-verified | empty-message digest matches the known 32 bytes |
| Toeplitz | partial | deterministic on a fixed input. Not compared to a second implementation's published vector. |
| hash-chained journal and replay | done-verified | chain check, flipped byte fails, feral replay hash matched on the demo |
| state-vector RNG not used as entropy | done-verified | that simulator is not in the build |

## Viewer and GPU

| item | status | evidence |
| --- | --- | --- |
| read-only viewer | done-verified | hash test |
| `ftl serve` and replay scrub | partial | HTTP 200 on `/` and `/api/replay` from this VM. A headless Chrome shot was started and not confirmed in this audit. |
| provenance grid | done-verified | `docs/img/provenance.png` and the decode test |
| WebGPU compute (cell step, reaction-diffusion, shade) | partial | `viewer/cell_update.wgsl`, `viewer/rd.wgsl`, `viewer/shade.wgsl`. The page compiles them if an adapter exists. This VM had no Vulkan device, so they were not dispatched here. |
| RTX 5070 Ti FPS and VRAM | missing | no such GPU. The page estimates a buffer budget (4096 cells × 16 bytes, two 512² float textures, four 1080p targets), on the order of 50 MB, which is under 12 GB as arithmetic. That is not a driver report. |
| bit-exact lab parity of the cell step | partial | `fsa_cell_cpu` and `fsa_cell_shader` match for 128 cells × 20 steps. That is two CPU spellings of the integer shader. A GPU did not run it. |

## Humunculus, Atlas, Fraser Price

Humunculus is a separate embodied-agent track. This soup does not implement speech, peers, or a learned policy. Those stay out of this file's quotations on purpose.

Atlas rows already claimed in `docs/ATLAS.md` were not re-litigated. This change does not add the missing topology and exotic-physics rows.

The Fraser Price report sets a bar this soup does not clear: behavior that starts without a script, in a picture that is not a diagram. Three adhesion bonds and a dead population are not that bar. The report itself is not copied here.

## Hard limits that contradict "no cap"

These are in the code. Memory growth is not one of them. A starting vocabulary is listed only where a later path cannot name past it.

| location | limit | why it contradicts |
| --- | --- | --- |
| `src/verbs.c` `guard_ceiling` | default 2^20 steps per creature | logged safety guard. ATP is the stop that fires first when a nested call can pay. A test sets the ceiling to 8 and requires `guard_hits > 0`. The old depth 32 and the `4 * genome_words + 64` fuel are gone |
| `src/verbs_body.c` material fold | stops when depth exceeds `guard_ceiling` or when depth exceeds ATP | the old depth 64 is gone. A tree deeper than the ATP balance is not evaluated |
| `src/verbs_body.c` | unknown material kind only adds into hue | a new channel does not get its own accumulator |
| `src/visual.c` | lineage is 12 colors | the grid cannot show a million hues; OKLCH is elsewhere |
| `src/visual.c` | age bar stops at 28 | older age looks the same |
| `src/visual.c` | verb marks are 8 bits | the other verbs are invisible there |
| `src/feral.c` | APT window 512 | not grown |
| `src/feral.c` | one draw at most 256 bytes | callers must loop |
| `src/soup.c` | death if starved > 80; birth if atp ≥ 12, tissue ≥ 2, age ≥ 40 and age is a multiple of 25; a birth also pays 2 ATP to heat | still fixed life-history constants, retuned so a scarce inflow can persist |
| `src/soup.c` JSON | at most 4096 usage pairs | the wire format drops the rest |
| `src/soup.c` | new creatures start on 18 styles and 14 effect kinds via modulo | the seed set is a menu until a macro replaces it |
| `viewer/viewer.js` | WebGPU cell buffer sized at 4096 | a larger dispatch is not written |
| Noto Sans Regular and Symbols 2 | 2,840 and 1,095 cmap entries | outline fonts, not the SDF set |
| GNU Unifont 18.0.02 hex | 133,890 rasterizable codepoints (60,518 BMP, 73,372 upper) | the SDF is computed per requested codepoint, not precomputed for every one |
| field cells | new emit cells stop at 256; further quanta join field 0 | a spatial hash is not here |
| grow and copy | extra ATP cost equals the current part count | a body does not add a part every tick on the sun's income |

Removed in this pass: a call index longer than 8 words used to be ignored, and a node with more than 64 parameters was ignored. Both now follow the genome until it runs out of words.

## Visuals that are not functions of state

| visual | problem |
| --- | --- |
| ecology radial gradient in `viewer/viewer.js` | mixes a palette with OKLCH and a blur. Nothing reads it back. Not the provenance grid. |
| WebGPU shade shader | same idea, and it was not run here |
| reaction-diffusion shader | feed and kill are literals `0.037` and `0.06`, not creature fields |
| screen-space bloom described in `docs/VISUAL_PROVENANCE.md` | not implemented as a pass that reads `emit` on this VM |
| `cpu_grid_fps` near 10^5 | a 256×256 CPU fill. Not a GPU frame time. |

The provenance grid itself is a function of `atp`, lineage id, `age`, `last_verbs`, `tick`, `osc`, `emit`, glyph bits, style kind, and velocity. The decode test is the check.

## Style catalog (loaded after the first audit)

`docs/STYLES.csv` is the seed list: 28,981 genes, 11 families. It is not a table of mixes. `docs/MIXING.md` names 16 operators. Genes are rows. A creature holds a tree. New ids come from `fsa_node_macro`, which stores a subtree and returns an id at or above 1000000.

`fsa_style_load` reads the CSV. `tests/test_verbs.c` requires 28,981 rows.

The 21,618 figure from commit 44fc593 counted family-shared actions as implemented. That overstated own physics. The rescore below is what `fsa_style_tier_counts` printed in `tests/test_verbs.c` on this tree.

| tier | count | rule |
| --- | --- | --- |
| own distinct physics | 858 | Unicode block to a codepoint, a movement row whose catalog id resolves and can fire those verbs, or a name that selects OKLCH, blackbody, Gray-Scott, a material channel, SDF, supershape, metaball, wireframe, or voxel |
| family-shared action | 20,760 | a change-process row whose subfamily or modifier base maps onto one of 13 rate actions. The rate runs. The verb does not have its own physics |
| parameterized-only | 7,363 | a numeric weight enters the mix. The name does not pick an algorithm |
| name-only | 0 | no row was left without a path, a weight, or a family action |

858 + 20,760 + 7,363 + 0 = 28,981. The previous published split was 866 / 7,363 / 20,752, then 21,618 / 7,363 / 0. The 8-row drop from 866 to 858 is the exact-name change processes (prune, morph, and the rest of that short list) moving from "own" into the family tier.

The 13 actions are prune, morph, adopt, mutate, death, emerge, hybridize, duplicate, decay, grow, adapt, react, and switch. The 147 curated A-Life rows (descriptions that say "curated A-Life/dynamics process") take the action of their subfamily. WordNet rows take the action of their subfamily, including `derived:` rows. Modifier rows (`applied to '…'`) take the base word's action. Default rate is 4096 on a 0..65535 gate. A node parameter overrides it. The test attaches `CP8016` (prune dead branch) at rate 65535 and requires the node count to fall.

Mixing operators with their own arithmetic in `fsa_mix_apply`: weighted blend, morph, state switch, smooth CSG, mask, domain warp, deletion, symmetry, temporal alternation, splice (`fsa_mix_splice` keeps the low bits of one child and the high bits of the other), per-part assignment (`fsa_mix_part`), duplication (`fsa_mix_dup` multiplies), and graft (`fsa_mix_graft` adds the donor shifted down). Layer stack and recursive nesting use the same weighted blend. Macro invention is `fsa_node_macro`. Tests check splice(0x00FF, 0xFF00, 8) = 0xFFFF, part index 1 of {3,9,7} = 9, dup(10, 3) = 30, and graft(100, 40, 2) = 110.

Reaction-diffusion feed and kill in `viewer/rd.wgsl` are uniforms, not the literals 0.037 and 0.06. `fsa_rd_params` is the CPU function of chroma and emission. The ecology canvas paints OKLCH from the part's L, C, and H. The provenance grid still uses twelve hue angles so lineage can be read back; those angles are computed, not a bitmap palette. Decode on 16 creatures stayed at 1.000 for energy, lineage, age, and verb bits.

## Fix batch measured on this VM

`ftl demo soup --long` runs 100,000 ticks, lab mode, 8 creatures, genome length 4, seeds 11, 22, and 33, selection on and off. Inflow is 40 quanta per tick into the patch, shared across the living, and each living creature also takes 2 ATP from the patch when the patch has it. Birth pays 2 ATP and then splits. A birth flips one genome bit. A creature already starved past 80 does not take either inflow.

| seed | selection | pop at 100k | min pop | diversity | novel genomes | births | deaths |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 11 | on | 13 | 8 | 0.9103 | 10 | 5 | 0 |
| 11 | off | 13 | 8 | 0.9199 | 13 | 5 | 0 |
| 22 | on | 10 | 8 | 0.9444 | 9 | 2 | 0 |
| 22 | off | 10 | 8 | 0.9556 | 10 | 2 | 0 |
| 33 | on | 12 | 8 | 0.9235 | 11 | 4 | 0 |
| 33 | off | 12 | 8 | 0.9311 | 11 | 4 | 0 |

Every arm was still alive at 100,000 ticks. Minimum population was 8, the starting count. Deaths were 0 in all six runs. Drift diversity was a little higher than selection on each seed (0.9199 vs 0.9103, 0.9556 vs 0.9444, 0.9311 vs 0.9235). Novel genomes, including the founders, were 13 vs 10, 10 vs 9, and 11 vs 11. Births were 2 to 5. This is persistence with a small diversity gap, not a population crash, and not open-ended invention. An earlier tune without the extra 2 ATP per creature let drift on seed 11 go extinct. That inflow is in the tick now, so the table above is the one this tree produces.

Glyphs: `fsa_glyph_planes` on `third_party/fonts/unifont_all-18.0.02.hex` returned 133,890 codepoints, 60,518 in the BMP and 73,372 above it. That file is Unifont and Unifont Upper together. `fsa_glyph_sdf` built a 16×16 cell for U+0041 and refused U+110000. Noto Sans Regular and Noto Sans Symbols 2 stay as OFL outlines (2,840 and 1,095 cmap entries). They are not added to the 133,890.

`ftl gpu-report` writes CPU cell-step parity at 100, 1,000, 10,000, and 100,000 cells, 20 steps each. Mismatches were 0 at every size (`bit_exact` true). The steps-per-second figures sit on `clock()` over only 20 steps, so the small sizes are coarse. `gpu_fps` and `gpu_vram_bytes` are null in that file. `scripts/gpu-report.ps1` and `viewer/gpu-report.html` are the WebGPU dispatch for the MSI. Headless Chrome on this VM reported `navigator.gpu`, then `requestAdapter` did not return within 20 seconds. No frame rate and no VRAM number were produced. This is not a 5070 Ti measurement.

## Fixed-N verb soup (`ftl soup-scale`)

`ftl oevo` is a separate Moran world. `ftl soup-scale` runs the verb interpreter. N stays fixed because each tick replaces N/32 occupants: selection replaces the lowest ATP after the verb step with children of the highest ATP; drift uses the same count and random indices. A birth copies the verb genome and flips a bit. This is forced turnover, not a death the energy rule discovered. Replacements are counted as one death and one birth.

Measured here, N = 1024, 200 ticks, seeds 11 and 22:

| seed | selection | pop | min pop | diversity | novel genomes | births | deaths |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 11 | on | 1024 | 1024 | 1.0000 | 4547 | 6400 | 6400 |
| 11 | off | 1024 | 1024 | 0.9969 | 5958 | 6400 | 6400 |
| 22 | on | 1024 | 1024 | 1.0000 | 4624 | 6400 | 6400 |
| 22 | off | 1024 | 1024 | 0.9944 | 6003 | 6400 | 6400 |

Diversity is mean normalized Hamming on at most 24 living genomes, so 1.0000 means those 24 differ in the compared words. It is not a property of all 1024. Drift produced more distinct genomes than selection on both seeds (5958 vs 4547, 6003 vs 4624). A unit test at N = 48 requires the population to stay 48, births to equal deaths and be above zero, and novel genomes to exceed 48. That test fails if replacement or mutation stops.

## Second read of the message log

All 147 entries, A0001 through A0147, covering P001 through P142, were read again. The bodies are not copied into this public file. Per-id status is in `docs/AUDIT_REQUIREMENTS.md`. Counts there: verified-pass 7, partial 77, unmet 54, unverified 4. The fixed-N verb soup now moves a replaced creature's ATP into detritus and pays maintenance into heat, and `fsa_ledger_ok` has to hold or `fsa_soup_moran` returns failure.

## Claims from 44fc593

| claim | mark | note |
| --- | --- | --- |
| 21,618 implemented style genes | wrong | own physics is 858. 20,760 share 13 actions. 7,363 are parameterized. 0 are name-only |
| 133,890 Unifont codepoints, 60,518 BMP, 73,372 upper | verified | `tests/test_verbs.c` printed the same counts on this build |
| call depth 32 and the fuel formula removed; guard ceiling logged | verified | `guard_ceiling` test still requires a hit at 8 |
| GPU FPS and VRAM null on this machine | verified | no adapter timing was produced |
| 100,000-tick ecology of 8 to 14 creatures with 2 to 5 births | verified for `ftl demo soup --long` | that run is not the 1024-individual replacement above |

## Still unmet on this machine

- HW02 stays a fail. The native allocation count across 10,000 world ticks is the number in the oracle note. There is no WASM runtime, so the check cannot pass.
- 803 of the 825 checks still have no oracle. Milestones M031 through M100 are not in this tree.
- No frame rate and no VRAM on the RTX 5070 Ti. Alex runs, from the repo root: `powershell -ExecutionPolicy Bypass -File scripts\gpu-report.ps1`. The JSON is `build\gpu-report.json`. `gpu_fps` and `gpu_vram_bytes` stay null when the browser has no adapter. Buffer byte counts are allocations, not a DXGI reading.
- gcc 14.2 was not installed here. The catalog id and name copies, and the macro name write, no longer use `snprintf` into a shorter buffer. That was G001. This box did not re-run gcc 14.2.

## Biggest gaps

1. The picture is not the open-ended visual system the prompts describe. Seed lists, a 12-color grid, and a canvas of circles are what run.
2. All six 100,000-tick arms stayed alive. Drift diversity was only slightly higher than selection. Births were 2 to 5, so novelty is a handful of new genomes.
3. No measurement on the RTX 5070 Ti. The dispatch exists. It was not run on that GPU.
4. The SDF covers 133,890 Unifont codepoints lazily. It is not a precomputed MSDF atlas, and Noto is not the source of those cells.
5. Change-process rows share 13 family actions. They are counted as implemented because the rate runs. They are not 20,752 distinct processes.
6. The 825 checks, weight-space algebra, XPBD, and the rest of the clean-slate ladder are not this change.
7. `FTL_MASTER_PACKAGE` was absent, so `REQUIREMENTS.csv` and `BRIEF_GAPS.md` were not scored. `STYLES.csv` and `MIXING.md` were.
