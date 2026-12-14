# Atlas

This is the coverage map for the named topics in the owner's "use it all" brief. The Atlas source document was not in the repository, so D1–D10 are groupings of those topics. They are not quoted section titles from an unpublished PDF.

Every row is one of five statuses:

| status | means |
| --- | --- |
| native | the finite object is computed exactly |
| simulated | a textbook number is reproduced by classical arithmetic, and labeled as such |
| analogue | a finite stand-in. The original claim is not what the code does |
| art | text, produced on purpose, that does not fault the process |
| not computable | no procedure is given, and the row says why |

Nothing here is a 65th opcode. Integer DIV by zero still writes 0. `arith_mode = 1` is the opt-in transreal tag. Quantum rows are state vectors or braid words on this CPU. Speculative rows are optional experiments a host may call. They are not physics, and the world tick does not call them.

Coverage: native 39, simulated 15, analogue 12, art 4, not computable 6. Total 76.

Tiers: T1 23, T2 29, T3 4, T4 17, T5 3.

Domains: D1 16, D2 14, D3 5, D4 8, D5 3, D6 4, D7 4, D8 13, D9 6, D10 3.

The PDF is now the source for domain names. Its D7 is computation, weird machines, and hardware. The numeric domain column in the catalog was assigned before that PDF was in the tree, so those integers are the coverage groups from that pass. The eight `d7-` rows below are the PDF's D7, filed in coverage group 2 with the other machines. Ring 0, a real Rowhammer, and a forkbomb of the host are not in this tree.

## D1 Exotic arithmetic (T1)

| id | status | what the code does |
| --- | --- | --- |
| transreal-wheel | native | `1/0 = +∞`, `−2/0 = −∞`, `0/0 = Φ`, `∞−∞ = Φ`, `0·∞ = Φ`. Posit NaR maps to Φ and nothing else. |
| tropical-min-plus | native | `min` and `+`. Shortest path 2+3 beats the direct edge 9. |
| levenshtein-checksum | native | Wagner–Fischer is min-plus. `kitten`/`sitting` = 3. Pairwise sum on the vendored word list is 554324 (72 words, 2556 pairs). |
| dual-numbers | native | `ε² = 0`. The dual part of `x³−2x` at 3 is 25, next to a central difference. |
| negabinary | native | Base −2, digits forced into {0,1}, round-trip −40..40. |
| quater-imaginary | native | Base 2i. Even digits are base −4 of the real part; odd digits are base −4 of `im/2`; a fractional digit 2 when `im` is odd. Round-trip on a 25×25 grid. |
| padic-truncated | native | All nines plus one is 0 mod `10ⁿ` (n≤18). All ones plus one is 0 mod `2ⁿ` (n≤31). |
| octonion | native | Cayley–Dickson. `e₁² = −1`. `(e₁e₂)e₄ ≠ e₁(e₂e₄)`. |
| sedenion | native | Same doubling to 16 coefficients. `(e₁+e₁₀)(e₅+e₁₄) = 0`, both factors nonzero. |
| surreal-dyadic | native | Simplest dyadic between two integers: `{−1\|1}=0`, `{0\|1}=1/2`, `{0\|2}=1`, `{2\|5}=3`. |
| goodstein | native | G(1), G(2), G(3) reach 0 in 1, 3, and 5 steps. G(4) is refused inside a tiny limit. |
| church-iterator | native | Numerals as iterators. `2+3=5`, `4·3=12`. Not a lambda parser. |
| cistercian | native | Four digits packed in a `uint16`, 0..9999. A glyph id, not a font. |
| kaktovik-base20 | native | Base 20 digits 0..19, round-trip. |
| mayan-vigesimal | native | Base 20, and the calendar place where the second digit is 18 so `1.0.0 = 360` rather than 400. |
| quipu-knots | native | Decimal digits stored as knot counts. |

## D2 Machines (T2)

| id | status | what the code does |
| --- | --- | --- |
| fractran | native | Conway's PRIMEGAME. From 2, the primes `2,3,5,7,11` appear as exponents of powers of two inside 2500 steps. The state is `uint64`. The next prime's intermediates leave 64 bits, so the run stops. |
| fractran-mutation | native | A numerator can be xored and forced odd. The list stays a total function: every step returns a code, and a denominator stays positive. |
| busy-beaver-2-4 | native | BB(2): 4 ones, 6 steps. BB(3) shift champion: 5 ones, 21 steps (`1RB1RZ_1LB0RC_1LC1LA`). BB(3) ones champion: 6 ones, 14 steps. BB(4): 13 ones, 107 steps. |
| step-budget | native | The 21-step machine with budget 10 stops unhalted. A one-state spinner with budget 30 stops unhalted. |
| life-rule | native | The existing Life step. The blinker is period 2. |
| life-constructor | analogue | Life is universal. This tree does not encode a universal constructor. The rule is the stand-in. |

## D3 Logic (T1)

| id | status | what the code does |
| --- | --- | --- |
| linear-affine | native | A binder is linear when each name is used once, affine when each name is used at most once. `x y` against `x x` fails both. |
| paraconsistent-lp | native | Priest LP on {F, T, Both}. Both is designated. `Both` does not entail an unrelated atom: the explosion query returns 0. |
| laws-of-form | native | `()` is a mark. `(())` reduces to void. `()()` condenses to `()`. |
| intuitionism | native | Excluded middle is not registered as a theorem. Existence requires a witness; a missing witness stays −1. |
| hott-transport | analogue | Transport along a supplied equality on an `int` is the identity. Univalence is not implemented. The row says so. |

## D4 Quantum foundations, simulated (T2)

These are exact classical calculations. The host is not a quantum computer. The numbers below are the textbook ones the tests lock.

| id | status | what the code does |
| --- | --- | --- |
| chsh | simulated | Singlet amplitudes. `\|S\| = 2√2` (Tsirelson). The deterministic ±1 bound on the same expression is 2. |
| peres-mermin | simulated | The 3×3 Pauli square, not the 117-ray Kochen–Specker set. Row products `+I,+I,+I`, column products `+I,+I,−I`. Zero ±1 assignments satisfy both. |
| quantum-zeno | simulated | Rotate by `π/2`, project onto the start each slice. One slice survives with probability 0. Thirty-two slices survive above 0.9. |
| elitzur-vaidman | simulated | Live bomb: dark port 1/4, bright port 1/4, explosion 1/2. A dud interferes to bright 1. |
| three-box | simulated | Pre and post selected boxes. Weak values of the projectors are `1, 1, −1`. |
| quantum-switch | simulated | `X` then `Z` on `\|0⟩` is `−\|1⟩`. `Z` then `X` is `+\|1⟩`. The coherent sum of those amplitudes is 0. |
| anyon-braid | simulated | The braid relation `σ₁σ₂σ₁ = σ₂σ₁σ₂` in the symmetric-group image on three strands, plus `φ² = φ+1` for the Fibonacci quantum dimension. |
| time-crystal | simulated | A discrete flip of every spin. State at `t+2` matches `t`, and `t+1` does not. A period-2 gear, not a condensed-matter sample. |

## D5 Limits and faults (T2)

| id | status | what the code does |
| --- | --- | --- |
| landauer | native | `k_B T ln 2`. One bit at 300 K is about `2.87×10⁻²¹` J. Reported beside the ledger. Not added to a pool. |
| secded | native | 32 data bits, extended Hamming, 39 bits in a `uint64`. Clean, every single-bit flip corrected, a double flip detected and not treated as clean. |
| seu | native | Philox picks a bit. SHA-256 of the body changes. The caller's original buffer is not the buffer that was flipped. |

A closed ISA makes return-oriented sequences easier, not harder: every address decodes. There is no host syscall. Ledger motion is `EMOVE` only. Detection is the hash and SECDED, not a hope that illegal bits trap.

## D6 Meaning, finite analogues (T3)

| id | status | what the code does |
| --- | --- | --- |
| belnap-catuskoti | analogue | Belnap's four values. `Neither ∧ Both = False`, `Neither ∨ Both = True`, negation fixes Neither and Both. A finite lattice, not Nāgārjuna's argument. The Catuṣkoṭi is the reason the lattice is here. |
| meinong | analogue | A record with `exists = 0`, `golden = 1`, `mountain = 1`. Properties without existence. Not a theory of objects. |
| quus | analogue | `a ⊕ b = a+b` when both are below `k`, else 5. Every training pair below `k` matches addition. `quus(k,0,k)` is 5. A rule-following test for a creature, not a proof about meaning. |
| differance | analogue | A token stays unresolved until `force`. A second force does not move the value. Deferred binding, not Derrida's essay. |

## D7 Four finite hyperalgebras (T4)

These are the four S8 constructions named in the brief, as operation tables. They are algebras. They are not new physics.

| id | status | what the code does |
| --- | --- | --- |
| surreal-fractran | native | Integer states run FRACTRAN. A non-integer (denominator ≠ 1) is a no-op, so the step is total. `2` under `15/2` goes to 15. |
| linear-wheel | native | Multiplication on `{0,1,−1,+∞,−∞,Φ}`. Associative on all 216 triples. `1` is the identity. `0·∞ = Φ`. `Φ` absorbs. |
| anyonic-kaktovik-z20 | native | `Z20 ≅ Z4×Z5` by `n ↦ (n mod 4, n mod 5)`, inverted as `(5a+16b) mod 20`. A Kaktovik digit is an element of that ring. `20` encodes as digits `0,1`. |
| negabinary-tropical | native | Negabinary round-trip, and tropical distributivity `x+(min(y,z)) = min(x+y, x+z)` on a small grid. |

## D8 Thirteen experiments (T4)

Optional host calls. Deterministic. Not registered as world laws. Each one returns whether its own check held.

| id | status | experiment |
| --- | --- | --- |
| plugin-zeno | simulated | Survival at 16 slices exceeds survival at 1. |
| plugin-switch | simulated | The two orders differ and their amplitudes sum to 0. |
| plugin-weak | simulated | The third box's weak value is −1. |
| plugin-context | simulated | The Peres–Mermin square has no ±1 filling. |
| plugin-quus | analogue | The gate agrees with `+` below `k` and returns 5 at the boundary. |
| plugin-defer | analogue | The first force sticks. |
| plugin-meinong | analogue | The golden mountain does not exist and is still golden. |
| plugin-landauer | native | The joule bound is positive and far below a ledger quantum. |
| plugin-seu | native | A one-bit flip changes the SHA-256. |
| plugin-crystal | simulated | Period 2 on eight spins. |
| plugin-braid | simulated | The three-strand braid relation. |
| plugin-retrocausal | not computable | The call refuses. See D9. The refusal is the experiment. |
| plugin-art | art | Zalgo bytes in a buffer, and the demiurge line, without aborting. |

## D9 Not computable

| id | status | why there is no procedure | closest thing that does run |
| --- | --- | --- | --- |
| banach-tarski-matter | not computable | Duplicating a set of reals uses the axiom of choice and non-measurable pieces. There is no algorithm that copies matter. `banach_matter_copies` returns 0. | free-group-words |
| retrocausal-signaling | not computable | A write into a past snapshot would change a hash that has already been taken. The edit returns −1 and the bytes stay put. | plugin-retrocausal |
| busy-beaver-function | not computable | `BB(n)` is uncomputable as a function. BB(5) and above are not simulated. `bb_ran(5)` is 0. | busy-beaver-2-4 |
| uncountable-choice | not computable | Picking an element from each of uncountably many sets is not a program. | the finite catalogs in this file, which are enumerated |
| surreal-proper-class | not computable | The surreals are a proper class. No machine stores all of them. | surreal-dyadic |
| free-group-words | native | Reduced words in `F₂` on `{a,A,b,B}`, length ≤ 3. Left multiplication by `a` is injective. `a·W(A)` does not meet `W(a)`. Equal cardinality of a subset and its image is not a second copy of a byte. | this row is the demo |

## D10 Art (T5)

| id | status | what the code does |
| --- | --- | --- |
| zalgo | art | ASCII plus UTF-8 combining marks `U+0300` and neighbors. The buffer grows. The process does not. |
| demiurge-segfault | art | Writes `demiurge segfault (art; the process is still running)` and returns 0. |
| single-dot | art | Writes `.` |

## PDF D7, the execution bottom

A host JIT emits machine code. Silicon microcode is a ROM under an opcode. Neither is what runs here. The closed 16-bit word expands to a μop row (`d7-microcode`). A trace of those μops is built ahead of a run (`d7-aot-trace`) or after a PC is hit three times (`d7-jit-trace`). The trace stores the bytes it was built from and refuses to run if they changed, which is the sandbox the v3 spec asks for when a lineage rewrites its own interpreter. The switch loop in `src/vm.c` is still the semantics. `examples/count.fsa` ends at r7 = 10 on the interpreter, the ahead-of-time trace, and the hot trace.

| id | status | what the code does |
| --- | --- | --- |
| d7-microcode | native | Every opcode has a non-empty μop row. ADD is read, add, write. Opcodes past MOD are one reference μop. |
| d7-aot-trace | native | The count program lowered to μops before it runs. Same r7 as the interpreter. |
| d7-jit-trace | native | The loop PC goes hot, the trace finishes the count. A flipped instruction byte misses. |
| d7-quake-invsqrt | native | `0x5F3759DF` and one Newton step. On 4.0 the result is within 2% of 1/2. Negative input returns 0. |
| d7-gadget-sled | analogue | Four NOP words fall into `ADD; HALT`. Entering at the ADD does the same add. No ring 0, no host syscall. The PDF's escalation stage is not this. |
| d7-fork-budget | analogue | A doubling counter that stops at a budget. It does not call `fork`. |
| d7-rowhammer-model | simulated | A caller-supplied byte flips when a hit count reaches a threshold. It does not touch DRAM. |
| d7-dopant-stuck | analogue | A stuck-at bit on a result word. A model of a transistor fault, not a foundry change. |

## What is still the old contract

- 64 opcodes, all assigned.
- DIV/MOD by zero write 0 unless `arith_mode` is 1.
- The eleven-pool ledger is unchanged by Landauer, by art, and by a refused retrocausal edit.
- Windows builds the same C sources. `scripts/setup.ps1` lists `src/atlas.c`. No new toolchain.
