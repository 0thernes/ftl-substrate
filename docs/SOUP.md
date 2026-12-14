# Primordial soup

`ftl demo soup` runs a lab world. `ftl demo soup --feral` uses the hardware entropy path. The ring forager in `docs/WORLD.md` is unchanged.

## Rules that are on

- Every 16-bit pattern is a legal verb word, and the prefix forms fail soft when truncated.
- Local verbs read neighbours and nearby field quanta only.
- The 11-pool ledger is the dome's. Verb costs, maintenance, emit, and absorb go through `fsa_ledger_move`. A short run in the tests ends at residual 0.
- There is no fitness function. A creature with `atp >= 28`, tissue at least 2, and age at least 8 divides. A creature starved for more than 12 ticks dies and its wallets move to detritus. That is the whole goal.
- Genomes grow and shrink by insertion and deletion. The population grows until `malloc` fails.
- Creatures are soft chains of parts. They can emit into the field, absorb it, adhere, and copy a macro.

## Long span

Basal uptake is 2 quanta from the patch each tick. Verb prices cannot spend the last 8 quanta, and `SPLIT` cannot divide a creature under the birth threshold of 28. A long span imports 2 quanta per living creature so the patch does not run out. One genome bit flips every 8192 ticks.

`fsa_soup_span` on 100000 ticks, this VM:

| selection | seed | end diversity | peak diversity | novelty | pop | extinct tick |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 11 | 1.0000 | 1.0000 | 106 | 8 | none |
| 1 | 23 | 1.0000 | 1.0000 | 56 | 4 | none |
| 1 | 41 | 1.0000 | 1.0000 | 80 | 6 | none |
| 0 | 11 | 0.0000 | 1.0000 | 10 | 0 | 25 |
| 0 | 23 | 1.0000 | 1.0000 | 44 | 3 | none |
| 0 | 41 | 0.0000 | 1.0000 | 20 | 1 | none |

Diversity is mean normalized Hamming distance. Founder genomes are random words, so a living pair scores 1.0. The old demo printed 0.0000 because every creature was dead by tick 40, and the mean of an empty set is 0. Drift can still wipe a population: a starved creature opens a death slot, and drift spends that slot on a random living creature.

## Matched-population comparison

Combinations are not stored. A creature holds a genome and a tree. The style table is 28,981 seed rows. Mixing them does not allocate a row per triple, so the quadrillion-sized option space is not a file and does not sit in RAM. Memory grows with living creatures, their genomes, and their nodes.

`ftl soup-scale` keeps a fixed N of verb-genome creatures (default 1024 for 200 ticks) by replacing N/32 occupants each tick. Selection replaces the lowest ATP after the verb step with children of the highest ATP. Drift uses the same count and random indices. A measured run is in `docs/AUDIT_VISUAL_FERAL.md`. That replacement is forced. It is not an ecological death the ledger discovered, and it is not a million ticks. `ftl oevo` is a separate Moran world: 4096 individuals on a 64×64 grid, 1,000,000 birth-death events, 8 paired seeds. Both arms keep N = 4096. They share mutation and the victim rule. Selection picks the parent by a fitness tournament. Drift picks the parent uniformly. A moving target gives selection something to track.

Activity counts only genotypes whose frequency exceeds 0.01. Change is the mean allele shift over the last 2,000 events. Novelty is the fraction of living genotypes absent from that same window. Both can be zero. On this run selection novelty was 0 on seeds 59, 89, and 101.

Wilcoxon signed-rank, Holm across six contrasts, all eight seeds the same sign, adjusted p = 0.0469:

| contrast (pre-registered direction) | result |
| --- | --- |
| fitness, selection minus drift | selection higher on 8/8 (about 2000 vs 1520) |
| activity, selection minus drift | selection higher (about 430 vs 1–13) |
| genotype entropy, drift minus selection | drift higher (about 5.7 vs 1–2) |
| behavior entropy, drift minus selection | drift higher |
| phylogenetic depth, selection minus drift | selection deeper (about 1500–1800 vs 280–300) |
| immediate branching, selection minus drift | selection higher (about 0.27 vs 0.20) |

Selection does not win ecology or allele-complexity. Drift keeps more genotypes above 1% (ecology about 9–19 vs 5–14) and a higher per-locus entropy. That is concentration under selection, not a second copy of the old Hamming-1 result. Change over the last 2,000 events is usually smaller under selection (mean difference −0.210) except seed 127.

## Selection and drift

`selection = 1` kills the creatures that met the death rule and divides the ones that met the birth rule.

`selection = 0` uses the same counts and then picks who dies and who divides with the world's random stream, not by walking the poor creatures first. The test builds four creatures, one of them starved, and checks that selection kills that one and does not kill a rich one in the same tick. Drift is required to kill exactly one. Which one depends on the seed. The code does not look at a test flag.

## Lab and feral

Lab draws are Philox, domain `FSA_DOM_WORLD`, purpose in the soup's own range. Two inits with the same seed match.

Feral draws do not call Philox. The chain, in order, is RDSEED, RDRAND, `BCryptGenRandom` on Windows, `getrandom`, `/dev/random`, `/dev/urandom`, then a timing-jitter mixer with no hash-then-debias step. A source that is not on the CPU is absent, not a failure. A source that is present and fails, or that fails the repetition-count or adaptive-proportion test, is written into the journal and the next source is tried. If none remain, the context sets `halted` and later draws return an error. They are not replaced with Philox.

Startup on a source reads 512 bytes, runs the health tests at H = 4 bits/byte (`ceil(1 + 30/H)` for the repetition cutoff, the same formula as `quantum_rng`), and a most-common-value estimate. Below 1 bit/byte the source is rejected. Between 1 and 7.5 the bytes go through the Toeplitz extractor. Otherwise they are conditioned with SHAKE256 under the domain string `ftl/feral/v1/`.

Each journal record is source id, status, payload, and a SHAKE256 chain over the previous digest. `fsa_feral_check` rejects a flipped byte. Replay reads the OK records in order and does not touch the OS. The state-vector simulator in `quantum_rng` and Moonlab is not compiled. It adds no entropy. `qrng_di_min_entropy_from_chsh` is the Pironio formula kept as a cited function, and the feral draw does not call it.

Windows uses `BCryptGenRandom` with `BCRYPT_USE_SYSTEM_PREFERRED_RNG`, not `rand_s`. This host is Linux, so that path was not executed here.

## What a demo print is

`ftl demo soup` prints one run: populations, births, deaths, diversity, verbs fired, a verbs/sec bench, the ledger residual, whether the hash moved when the viewer flag and a JSON dump ran, and a decode score. Those numbers are that run. They are not a claim that engulfing evolved.

Diversity is the mean normalized Hamming distance on a sample of living genomes. It is one statistic, not a proof of open-ended evolution.
