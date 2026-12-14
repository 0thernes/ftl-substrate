# Cognition

The core of this stack is not a transformer. A transformer can sit on top as one species among others; v0 does not implement one, and the instruction set is not organized around attention. The primitives below are the ones the owner's specification actually asks the machine to run: a latent world model, a reservoir, a liquid time-constant, a scan, a spike, a dendritic gate, a Hopfield/VSA memory. Each row says what exists in the repository and which cube cells that covers. Cube badges are in `docs/CUBE.md`.

| mechanism | what v0 runs | cube | status |
| --- | --- | --- | --- |
| LIF spike | `fsa_lif_step`: leak in Q16.16, threshold, 2-tick refractory, spike bit | X0 with Y1/Y2/Y5/Y8 on Z0 or Z5 | native primitive, not AdEx |
| CfC | `fsa_cfc_step`: one unit, sigmoid gate, tanh branches, bounded output | X1 | adapter, a scalar caricature |
| sLTC | nothing beyond the CfC unit and the LIF | X2 | roadmap. The owner's spec cites Vanhalle & Gielen, IEEE ICECS 2025, DOI 10.1109/ICECS66544.2025.11270775. That result is not reproduced here |
| selective / structured state space | `fsa_scan_step` and opcode SCAN: `s = a*s + x` in Q16.16 | X3 | adapter. A diagonal recurrence, not S4 and not Mamba |
| modern Hopfield | `fsa_hopfield_step`: one softmax settle over at most 32 patterns | X4 | adapter, small |
| KAN | none | X5 | roadmap |
| dCaAP | `fsa_dcaap_xor`: an apical bit inverts the basal bit | X6 | adapter. The truth table is the computation Gidon et al. pointed at, not a compartment simulation |
| active inference | `fsa_hume` factor graph: one sum-product step, variational free energy, expected free energy picks the action. Each evaluation debits ATP | X7 | prototype, two states, not a full Forney graph |
| VSA / HDC | bind, bundle, permute | X8 | native for bipolar vectors |
| NCA / chemoton | counters A, T, pV plus a Wang/Life rule | X9 | adapter |
| JEPA | `fsa_jepa_fit`: linear predictor between two views, latent MSE | not a cube row; it is the world-model shape | prototype, no pixels |
| reservoir | `fsa_lsm_step` | related to X0/X1 | the step runs; the demo's readout does not solve its delay |

Precision for these is whatever the call site stores. The fast dot is int8/ternary/int4 unpacked to int8, accumulated in int64. Posit16 is available for the state if a caller wants it. The ledger stays FP64.

## Papers the implementations lean on

These are the sources for the shape of the code, not a claim that the code matches a paper's benchmark.

- Assran, Duval, Misra, Bojanowski, Vincent, Rabbat, LeCun, Ballas. Self-supervised learning from images with a joint-embedding predictive architecture. CVPR 2023. The JEPA prototype predicts a latent, not a reconstruction.
- Bardes, Garrido, Ponce, Rabbat, LeCun, Assran, Ballas. Revisiting feature prediction for learning visual representations from video. 2024. Cited for the same latent-prediction rule extended to video. V-JEPA 2 (Assran et al., 2025) is the planning-oriented follow-on and is not implemented.
- LeCun. A path towards autonomous machine intelligence. 2022. The reason the world model is in the core and the token decoder is not.
- Maass, Natschläger, Markram. Real-time computing without stable states: a new framework for neural computation based on perturbations. Neural Computation, 2002. The reservoir step is this idea at n = 16.
- Hasani, Lechner, Amini, Rus, Grosu. Liquid time-constant networks. AAAI 2021.
- Hasani, Lechner, Amini, Liebenwein, Ray, Tschaikowski, Teschl, Grosu. Closed-form continuous-time neural networks. Nature Machine Intelligence, 2022. `fsa_cfc_step` follows the gated closed form in spirit: a sigmoid of a time constant blends two branches. It is one unit, with a polynomial sigmoid, not their network.
- Gu, Goel, Ré. Efficiently modeling long sequences with structured state spaces. ICLR 2022.
- Gu, Dao. Mamba: linear-time sequence modeling with selective state spaces. 2023.
- Dao, Gu. Transformers are SSMs: generalized models and efficient algorithms through structured state space duality. ICML 2024. SCAN is the recurrence those papers reduce a layer to. The selective discretization and the parallel scan are not in v0.
- Gidon, Segev, et al. Dendritic action potentials and computation in human layer 2/3 cortical neurons. Science, 2020. The XOR caricature is the computational claim, not the physiology.
- Ramsauer, Schäfl, Lehner, Seidl, Widrich, Adler, Gruber, Holzleitner, Pavlović, Sandve, Greiff, Kreil, Kopp, Klambauer, Brandstetter, Hochreiter. Hopfield networks is all you need. ICLR 2021. One settle step, at most 32 patterns.
- Ma, Wang, et al. The era of 1-bit LLMs: all large language models are in 1.58 bits. arXiv:2402.17764, 2024. Ternary weights.
- Dettmers, Pagnoni, Holtzman, Zettlemoyer. QLoRA: efficient finetuning of quantized language models. NeurIPS 2023. The NF4 table.
- Salmon, Moraes, Dror, Shaw. Parallel random numbers: as easy as 1, 2, 3. SC 2011. Philox4x32-10.
- Stanley, Miikkulainen. Evolving neural networks through augmenting topologies. Evolutionary Computation, 2002. The evolver is elitist mutation of weights, masks, and format tags. It is not NEAT: there is no historical marking and no speciation.

## What the ISA should grow, in this order

1. A packed ternary dot that never expands to int8, so the 19-byte block is the operand.
2. A selective scan: the gate `b` comes from a second input, still in Q16.16, still bit-exact against a scalar reference.
3. A spike queue with the block's delay field, so Z1 is more than a stored integer.
4. The JEPA loss as energy: a latent error debits ATP. That ties L5 to the ledger. It is not wired up.

A transformer block is allowed as a species a creature can host. It is not a primitive. If it is added, it should call the same dot and the same ledger, and it should be marked as one cube cell, not as the machine.

## Fiction, labeled as fiction

These are not milestones. They are reminders of the kind of object the ladder is aimed at, and of the claims it must not make.

- A distributed latent field, the way Stanisław Lem's ocean is a single ongoing model of its world rather than a stack of prompts. The technical version is L5 grown until many creatures share a latent state that is still inside the ledger. Not built.
- A city of programs that keep running only while their pattern is instantiated, in the sense of Greg Egan's dust. The technical reading is hostile to the project: a running pattern is not a subject. P7 already says this. The snapshot/fork machinery is for experiments, not for a metaphysics.
- A language that is closed under its own mutations, the way China Miéville's Ariekei speak a language you cannot lie in because the words are the referents. The technical version is the 16-bit encoding: you can change any bit, and you still have a program. You can still be wrong. Closure is not truth.

If a later note cites one of these as a requirement, it has left the ladder.
