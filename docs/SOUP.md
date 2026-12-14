# Primordial soup

`ftl demo soup` runs a lab world. `ftl demo soup --feral` uses the hardware entropy path. The ring forager in `docs/WORLD.md` is unchanged.

## Rules that are on

- Every 16-bit pattern is a legal verb word, and the prefix forms fail soft when truncated.
- Local verbs read neighbours and nearby field quanta only.
- The 11-pool ledger is the dome's. Verb costs, maintenance, emit, and absorb go through `fsa_ledger_move`. A short run in the tests ends at residual 0.
- There is no fitness function. A creature with `atp >= 28`, tissue at least 2, and age at least 8 divides. A creature starved for more than 12 ticks dies and its wallets move to detritus. That is the whole goal.
- Genomes grow and shrink by insertion and deletion. The population grows until `malloc` fails.
- Creatures are soft chains of parts. They can emit into the field, absorb it, adhere, and copy a macro.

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
