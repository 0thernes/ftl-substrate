# FSA-1 instruction set

FSA-1 is a 16-bit instruction, 8-register, byte-addressed machine. It is the semantic reference. The AVX2 dot is a faster implementation of one opcode's arithmetic, checked against the scalar sum. The Verilog core implements a subset (LI, ADD, TADD, HALT) and is not a full CPU.

## Encoding

```
15 14 13 12 11 10 | 9 8 7 | 6 5 4 | 3 2 1 0
opcode            | rd    | rs    | imm4
```

`imm4` bit 3 is the long-immediate flag L. Bits [2:0] are a register name when L is clear.

There are 64 opcodes. All of them are assigned. `fsa_disassemble` prints one of

```
OPC rD, rS, rT
OPC rD, rS, #N
```

with N in 0..15, and `fsa_assemble` of that line returns the same 16 bits. The test covers every pattern.

## State

Eight 32-bit registers, r0–r7. r0 is a normal register. Nothing is hard-wired to zero. The compiler happens to keep 0 in r6; the machine does not require it.

Also: a byte PC, a 16-bit immediate latch and a valid bit, Z and N flags, a saturation and a divide-by-zero sticky bit, a 16-deep return stack, a per-domain Philox draw index, a step counter, and an energy counter.

Memory length is a power of two, at least 256 bytes. Every address is reduced modulo that length. Address 0 is a real byte. Unaligned loads are defined and little-endian. A load never faults.

## Control

| op | effect |
| --- | --- |
| NOP | energy only |
| HALT | stop the slice |
| IMM | latch = the next 16-bit word; that word is not executed |
| JMP | if the latch is valid, PC = latch; else PC = r[rs] |
| BRA | PC = PC + offset, where offset is the latch if valid, else the sign-extended nibble |
| BZ / BN | same, if Z or N |
| CALL | push the already-advanced PC, then jump like JMP. A full stack drops the oldest return and sets the sticky bit |
| RET | pop. An empty stack jumps to 0 and sets the sticky bit |
| YIELD | return to the host; the world continues |

Branch offsets are in bytes, relative to the instruction after the branch. The assembler pseudo `BRA label` emits IMM, a payload, and the branch, and fills the payload. `JMP label` / `CALL label` store an absolute byte address in the payload.

## Integer and bitwise

ADD, SUB, AND, OR, XOR, MUL wrap modulo 2^32. DIV and MOD by zero write 0 and set the sticky bit. That default does not change. `arith_mode = 1` is a separate transreal mode: DIV by zero writes `0x40000000` (+∞), `0x80000000` (−∞), or `0xC0000000` (nullity). Those three patterns are the tags, so they are not available as quotients while the mode is on. MOD is still the integer rule. SHL and SHR mask the count to 5 bits. CMP writes `rs - rhs` and sets Z and N from the two's-complement result. NEG is two's-complement negate (negating the minimum int32 wraps). MOV copies. LI writes the latch or the sign-extended nibble.

There is no 65th opcode. Transreal division, tropical arithmetic, dual numbers, and the atlas simulators are host functions, not new instructions.

Every address is a legal instruction, so a return-oriented sequence can be built inside the arena. The closed encoding does not prevent that. What it prevents is a host syscall: the program has no instruction that leaves the memory mask, and the ledger moves only through `EMOVE`. A flipped bit is still a program. SECDED and the snapshot hash, in `src/atlas.c`, are how a host notices.

When L is set, the right-hand side is the immediate. When L is clear, it is `r[imm4 & 7]`.

## Ternary, posit, residue

TADD, TSUB, TMUL, TNEG, TCMP operate on the low 18 bits as a 9-trit word. See `docs/NUMBERS.md`. TPACK inserts one trit from the sign of `r[rs]` at a position. TUNP extracts one.

PADD, PMUL, PSUB are posit16 in the low 16 bits. PFROMI / PTOI convert an int32.

RADD, RMUL, RFROMI, RTOI pack four residues in the four bytes of a register.

## Memory and self-modification

LD / ST move one byte. LD32 / ST32 move four, little-endian, wrapping per byte. The address is `r[rs] + offset`, and the offset consumes the latch when one is pending.

COPY copies `n` bytes from `r[rs]` to `r[rd]`, forward, so overlap has a defined direction. FORK is COPY plus a request flag the world can observe. PC reads the next-instruction address, or, with L set, writes PC from `r[rs]`.

A program reads itself by loading the bytes at PC-2. It copies itself with COPY or FORK. It rewrites itself with ST or MUT. MUT flips one bit chosen by Philox at `r[rs]`. XOVER writes a prefix of `r[rs]` and a suffix of `r[rt]` into `r[rd]`, length and cut in the latch (`len` in the low byte, `cut` in the high byte, default 32 and 16, capped at 256).

## Neural, life, scan

TDOT adds an int8 dot of length `n` into `r[rd]`. `n` is the latch if valid, otherwise the nibble. The weight pointer is `r[rs]`, the activation pointer is `r[imm4 & 7]`. The VM loops in scalar code. `fsa_dot_i8` is the same sum in int64, dispatched to AVX2 when the OS has enabled YMM state. Tests require the two sums to match. The register keeps the low 32 bits.

SPIKE writes 1 and clears `r[rs]` if `r[rs] >= r[rt]`, else 0. NEIGH sums the 8 toroidal neighbors of cell `r[rd]` on a square grid of width `r[rt]` based at `r[rs]`. CA applies Conway's rule and returns 0 or 1. It does not write the grid; the host does, so double-buffering stays explicit.

SCAN is one diagonal step `s = qmul(a, s) + x` with `b` fixed at 1 in Q16.16. A selective gate is a QMUL in front of it. This is the recurrence an S4/Mamba-style scan is made of, not a selective SSM.

## World, geometry, VSA, tiles

EMOVE moves integer quanta from pool `r[rs]` to pool `r[rt]`, amount in `r[rd]` (replaced by 0 or 1). With no ledger attached, it rejects. ESINK moves into heat, or into `E_diss_num` if the low bit of imm4 is set. EREAD truncates a pool total into a register.

GP and ROT are the geometric product and the sandwich product of two Cl(2) multivectors of four int16s. PERM multiplies an 8-byte permutation by one of three generators (a 4-cycle on the low half, a 4-cycle on the high half, a swap of positions 0 and 4). BIND and BNDL are bipolar multiply and a tie-to-+1 bundle. TILE writes one Sierpinski cell from the row above.

PHX writes one Philox4x32-10 word. The key and counter are

```
key0 = seed
key1 = 1 xor domain * 0x9E3779B9 xor purpose * 0x85EBCA6B
ctr  = (entity, organ, tick, draw_index)
```

Draw index increments per domain on the VM. The pure function `fsa_philox_draw` takes the index as an argument, so inserting an entity draw cannot change a world draw that uses its own index. That is the WORLD_EXOG / ENTITY_INT split, in the packing version 1.

## Microcode trace

`src/exec.c` is the layer under a host JIT. It is not an x86 code generator and it is not a silicon microcode ROM. Each of the 64 opcodes has a μop row. The integer and branch rows expand to read, operate, write, and branch. Everything past `MOD` is one reference μop, executed by the switch interpreter.

`fsa_exec_aot` lowers a closed control-flow region to that row and runs it. `fsa_exec_jit` does the same after a program counter has been fetched `hot` times. The trace keeps the bytes it decoded. If those bytes change, the trace returns an error instead of running stale μops. `examples/count.fsa` yields r7 = 10 on the interpreter and on both traces.

## Energy

Each opcode adds `fsa_op_cost(op)` to the VM energy counter. TDOT also adds `n`. Costs are small integers (ALU 1, multiply 3, divide 8, posit add 6, Philox 8). They are a metering table, not joules. The world converts activity into ATP quanta on its own clock.

## Verb words are not these opcodes

A creature genome is a second 16-bit language, documented in `docs/VERBS.md`. The field split is verb(6), signed amount(4), axis(3), rate(3). It is executed by the body interpreter, not by `fsa_vm_run`. FSA-1 keeps the 64 opcodes in the table above. A genome word is not an FSA-1 instruction unless something loads those bytes into the VM.

## Calling the machine

```
ftl asm examples/count.fsa
ftl run examples/count.fsa
ftl compile examples/levenshtein.ftl0
ftl dis image.bin
```

`ftl run` prints r7, r0, and the step count. The count program leaves 10 in r7. The Levenshtein program leaves 3.
