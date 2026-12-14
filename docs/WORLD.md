# World system

The world is not an operating system. It does not have files, processes, or users. It is a dome: one ledger, a fixed list of creatures, a food cell on a ring of 8, and a clock. Creatures are the programs. The host only supplies the thread that calls `fsa_world_tick`.

## What is implemented from M001–M015

| id | title | v0 |
| --- | --- | --- |
| M001 | fixed arenas, no alloc in the tick | `FsaWorld` is one struct. `fsa_world_tick` does not call malloc. Tested for 200 ticks |
| M002 | domain-isolated Philox | packing in `docs/ISA.md`; known-answer tests |
| M003 | seed classes, retire a locked seed | practice 100–999, tuning 2000–2999, locked ≥ 5000; `fsa_seed_retire` |
| M004 | 11-pool ledger | yes, including the 2e-11 and 1e-5 leak fixtures |
| M005 | 5-gear clock | dividers 1, 10, 100, 2000, 120000. Fires are counted. A microbench with equal per-gear work and those dividers has ideal work ratio 0.222 and measured about 3.8× against the single-rate loop on the build VM. That is not the creature-level ≥5× gate, which is not claimed |
| M006 | snapshot, hash, replay | little-endian body, SHA-256, fork, restore, then identical hashes |
| M007 | Q ≤ 10 guard | `fsa_q_bytes`; no quantum simulation |
| M008 | typed organ adapter | creatures have a format tag per layer; not the full `parts()/lesion()` interface |
| M009 | no cosmetic parts | `fsa_audit_cosmetic` rejects a disconnected probe |
| M010 | five negative mutants | leak, cosmetic, oracle (`FOOD_X`), frozen, shuffled. `make test` calls the five audits and `fsa_assay_selftest`. That assay is 8 paired seeds and a sign test with Holm, not the spec's N and not a size-matched sham |
| M011 | chemoton triad | counts A, T, pV. Uptake requires A > 0. Membrane T grows from ATP on gear boundaries. Not Gánti's full stoichiometry |
| M012 | Michaelis–Menten | `v = Vmax * S / (Km + S)` in integers, so v ≤ Vmax |
| M013 | three-phase fasting | phase from blood and stores; a separate fixture spares tissue 4.2× when stores can be mobilized (210 vs 50 ticks) |
| M014 | positive-orthant clamp | z1, z2 ≥ 0, steady error under 1% of setpoint on the fixture in `fsa_antithetic_demo`. This is a clamped integrator plus a partner state, not a proof of Briat perfect adaptation |
| M015 | TTC foraging | `fsa_ttc_forage` returns true when a falling glucose hits the time-to-crisis threshold. The ring forager uses a direction input, not this scalar, on each tick |

M016 and later are not this sprint. A 6-particle XPBD loop and a four-channel fuse live in `src/softbody.c` and are partial against M021, M022, and M031. The other milestones, and the 825 checks as a suite, are listed one by one in `docs/AUDIT_SUBSTRATE.md`.

## Tick

Gear 0 is every tick. The other gears record a fire when `tick` is divisible by their divider. On each tick, for each living creature:

1. Michaelis uptake from `E_patch` into `E_gut`, suppressed when A is 0.
2. A second Michaelis step splits the gut across blood, ATP, and heat so the three shares sum to the amount that left the gut.
3. If blood is low and stores remain, move one quantum from stores to blood (phase 2). If stores are empty, move one from tissue to blood (phase 3).
4. Maintenance: one ATP quantum to heat, or a starvation counter.
5. A two-layer net reads a bias, the short-way direction to food, an ATP-low bit, and the phase. Weights are ternary, int4, or int8 according to the layer tag. Moving closer to food scores 1. Landing on food moves two quanta from the patch to ATP, scores 2, and jumps the food by 3 cells.
6. Every 10 ticks, one ATP can become one unit of membrane T.
7. After 80 starved ticks, `fsa_death_cleanup` moves that creature's membrane quanta (`T`) into detritus. It does not empty the shared tissue pool. The creature is then dead.

All of those moves go through `fsa_ledger_move`. After hundreds of ticks the residual is 0 for this integer-quanta schedule, which is a stronger result than the 1e-12 gate and is not evidence that a later XPBD step will close. XPBD dissipation has to be booked to `E_diss_num` when it exists.

The ledger is the dome's, not a private ledger per creature. Division of enthalpy between parent and child is therefore not modeled; a child would be a second index into the same pools. That is a deliberate limit of v0.

## Evolution

`fsa_world_evolve` runs a fixed number of ticks, records the best and mean score, copies the best creature into every slot, and mutates every copy except the first. Mutation, chosen by Philox, is one of: change a layer's format and requantize, nudge a weight, toggle a mask bit, or flip a genome bit. Requantizing clamps into the new format, so the child is always a legal net. The test rejects an illegal weight.

On seed 7, 12 generations of 20 ticks, the best score moves from 30 to 60 and the ledger stays closed. That is one deterministic run, not a statistical claim about evolvability.

## Snapshot

The image is little-endian: magic `FSA1`, version 1, then seeds, tick, gears, the Neumaier pairs as raw IEEE bits, and every creature field including the genome and both weight arrays. A SHA-256 of that body is appended. `ui_open` and `ui_frames` are not in the image. Changing them does not change the hash (P9, for this flag). Restore checks the hash and then replays. Fork is a struct copy; there is no shared pointer.

The byte order is little-endian, which is the owner's laptop and the CI machine. A big-endian host is not a tested Tier-1 target.

## Five mutants

The audits are small and specific:

- leaky: adding `-2e-11` or `-1e-5` to a pool of 1 without a matching credit fails `fsa_ledger_ok`
- cosmetic: a probe that does not change its output when "connected" is false
- oracle: source text containing `FOOD_X` or `ORACLE_POS`
- frozen: a plastic update that should have fired and did not
- shuffled: a permutation that is not the identity

They are the shapes of the five negative controls, not a substitute for the preregistered assays.

## Schedules and speed

The ideal work ratio of a multirate schedule is `R = sum(c_i / d_i) / sum(c_i)`, with `c_i` the cost of a gear and `d_i` its divider (ALF-011). For equal costs and the dividers above, R = 0.222, so the ceiling on speedup is about 4.5× before overhead. A measured run of that microbenchmark on the build VM landed near 3.8×. The number moves a little between runs; it is not 11× and it is not the creature gate.
