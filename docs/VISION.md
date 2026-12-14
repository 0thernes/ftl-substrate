# Vision

## Rule 1

The primary users of this stack are AIs and artificial life, not humans.

A program is a genome. It has to survive being rewritten by a process that does not understand it. The machine therefore has no illegal instructions, no null, and no undefined behavior: every bit pattern in the instruction stream still runs. Humans get a textual view of that stream. The view is secondary. The thing that is stored, hashed, diffed, mutated, and executed is a fixed-width encoding.

This is an engineering rule, not a claim about minds. Nothing in the stack is omniscient, omnipotent, or conscious. Those words are not technical properties. The owner's P7 says the same thing in different language: operational indicators are not metaphysical claims.

## What this is

FTL Substrate (FSA-1) is the layer under FTL, the language Alex Donahue is building in `github.com/0thernes/ftl-lang`. FTL today lowers through C and gcc, and on the bddicken Levenshtein benchmark it is faster than the C, Rust, and Zig entries he compares it with. This repository does not replace that compiler. It is the first rungs of a different machine the compiler could target: a number system, an instruction set, a world runtime, and a small hardware arithmetic unit, all specified so an agent can generate and check them.

On a 2026 laptop the stack is a hosted runtime. Windows and Linux are a bootloader. They give the process memory, threads, a clock, and (later) a GPU handle. The scheduler, the arenas, the instruction encoding, and the number formats belong to the substrate. A bare-metal UEFI boot with no host OS is sketched in `docs/HAL.md` and is not built.

## What "not binary" means here

The laptop, the FPGA, and the GPU are binary devices. Pretending otherwise would be a costume. The design choice is which algebra the bits stand for:

- Balanced ternary for exact small integers and for weights in {-1, 0, +1}. Addition has a local carry in {-1, 0, +1}, and a zero weight is a real zero, not a code that still costs a multiply.
- Posit16 (es=1) for real values that cluster near 1, which is the useful part of a homeostatic variable. One NaR, no signed zero, no exception flags.
- A four-modulus residue system for carry-free add and multiply inside a known range.
- Q16.16 where an embedded controller wants exact dyadic steps.
- IEEE FP64 with Kahan–Neumaier compensation for the energy ledger only.

The ledger is not a place to be novel. The owner's errata (ALF-007, BUG-03, P2) are right: an 11-pool enthalpy account that is allowed to drift is not a conservation law, and Q16.16 is the wrong tool for it. FP64 is a bad general real format and a good ledger format. Both sentences are kept.

## The owner's invariants, as a workload

P1–P10 from the 2026-11-11 v3 specification are the contract this machine is for. v0 implements the parts that have to exist before a creature can be tested, and names the rest.

| id | contract | v0 |
| --- | --- | --- |
| P1 | original mechanisms, no copied assets | the code here is written for this repo; no meshes or weight dumps |
| P2 | 11-pool FP64 ledger, Kahan–Neumaier, heat is one-way | implemented and tested, including a 2e-11 leak rejection |
| P3 | no cosmetic parts | a small causal check; not the full organ audit |
| P4 | Philox4x32-10, domain-isolated, seed firewall | implemented; matches Random123 known answers |
| P5 | chemoton, soft body, real death | integer chemoton counters and a death that moves tissue to detritus; XPBD is roadmap |
| P6 | multi-arm stats, Holm–Bonferroni | Holm is implemented; Wilcoxon and the full assay are roadmap |
| P7 | no sentience claims | this document |
| P8 | development and an open ecology | a fixed population with mutation; embryogenesis is roadmap |
| P9 | observer does not change the state hash | UI flags are outside the snapshot hash; tested |
| P10 | arenas, packed synapses, multirate clocks | fixed structs, 19-byte ternary and 28-byte int4 blocks, a 5-gear clock |

The 825-check creature and milestones past the first playable slice are roadmap. See `docs/LADDER.md` and `docs/WORLD.md`.

## AI-native design principles

These sit beside P1–P10. The cheap ones are in the runtime. The rest are named so they are not forgotten.

1. **Code is a typed, content-addressed graph.** An instruction block is hashed with SHA-256 over its little-endian words (`fsa_block_hash`). Text assembly is a projection: `OPC rD, rS, rT` or `OPC rD, rS, #imm`, four tokens, fixed arity, so a model can parse it without a grammar. Labels and `IMM 1000` are a human convenience the assembler lowers. Splicing a block changes the hash.
2. **Proof-carrying code.** v0 checks properties with tests and with runtime contracts (ledger closure, legal weight ranges, seed class). Export to Lean is roadmap. The owner has a HumanLean/Lean interest; this repo does not pretend to be a proof assistant.
3. **Branching time.** `fsa_world_snapshot`, `fsa_world_restore`, and `fsa_world_fork` copy a world, check a SHA-256, and replay. Two forks given the same ticks produce the same hash.
4. **Native uncertainty.** Interval add and multiply exist (`FsaIval`). Carrying intervals through every opcode is roadmap.
5. **Energy is currency.** Every opcode has a cost in `fsa_op_cost`. Creature ticks debit ATP and credit heat through the ledger. A creature that cannot pay starves, and tissue moves to detritus.
6. **Self-describing objects.** `ftl schema` prints a JSON description of the ISA, the number formats, and the ledger. It is the machine-readable face of this document.

## How an agent writes, runs, and evolves code

1. Emit canonical text or raw 16-bit words. Either is accepted by `fsa_assemble`. Every 16-bit pattern disassembles and reassembles to itself (tested for all 65536).
2. Load the image into the VM. `fsa_vm_run` executes until `HALT`, `YIELD`, or a step cap. There is no trap for a bad opcode.
3. Read or copy the image with `LD`, `COPY`, `FORK`. Mutate it with `MUT` or by flipping bits from outside. The result still runs.
4. Snapshot the world, fork it, change one seed or one genome, run both, compare hashes and ledger residuals.
5. For a creature, the genome is bytes in the creature record and the controller is a small layered net whose format tag is ternary, int4, or int8. Mutation stays inside the format, so a mutated net is still a legal net. `fsa_world_evolve` is elitist on a foraging score.

The FTL-0 compiler (`ftl compile`, `examples/levenshtein.ftl0`) is a human-facing front end for straight-line and loop code. It is not the primary interface.

## What v0 is not

- It is not faster than native C on the tasks FTL already wins. The Levenshtein distance of kitten/sitting is 3, in 13115 interpreter cycles. That is a correct lowering, and it is slower than the same algorithm compiled by gcc. The interpreter is the semantic reference. The fast path is the AVX2 dot, which is a host kernel checked against that reference, not a ternary CPU.
- It is not a sub-nanosecond machine. On an iCE40 HX1K the registered 9-trit adder closes timing at 27.39 MHz, about 36.5 ns per add. See `docs/LADDER.md`.
- It does not retire FPGA, C, Python, or operating systems. It is a place those stop being the programming model for the creature, while the host underneath is still one of them. Bare metal is a later rung.
- It does not implement the 1000-cell cube. 24 cells are native, 396 go through an adapter, 580 are roadmap. `docs/CUBE.md` is generated from the owner's CSV.
