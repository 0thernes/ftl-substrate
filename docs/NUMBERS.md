# Numbers

The bits are a carrier. Each format below says what a bit pattern means, how it rounds, and how it converts to a binary integer or to IEEE FP64 for the ledger and for host checks. Weight, state, and accumulator are separate, following the v3 errata (ALF-007): a storage code is not an accumulator.

## Balanced ternary

A trit is in {-1, 0, +1}.

**Compute encoding.** Two bits, little trit first:

| bits | value |
| --- | --- |
| 00 | 0 |
| 01 | +1 |
| 10 | -1 |
| 11 | 0 |

11 is defined, so a mutated pair is still a trit. The redundant 0 is how the encoding stays closed.

**9-trit word.** Low 18 bits of a register, trit 0 in bits [1:0]. The integer value is sum t_i * 3^i. The range is ±(3^9-1)/2 = ±9841. `TADD`, `TSUB`, `TMUL`, and `TNEG` saturate to that range and set the sticky saturation flag. They do not wrap. Carry between trits is the balanced rule: the integer sum s of two trits and a carry is written s = 3*c' + t' with c', t' in {-1, 0, +1}. The hardware unit in `hw/trit9_alu.v` is this adder.

**Storage encoding (b1.58).** Five trits per byte, base 3, digit 0/1/2 meaning 0/+1/-1. 3^5 = 243, so a byte in 0..242 is a unique packing. Bytes 243..255 decode as `byte mod 243`. This is the BitNet b1.58 layout (Ma et al., 2024) and the owner's PM03.

**32-synapse ternary block, 19 bytes (0.59375 B/synapse).** Matches HW04 / ALF-003, not the older 0.48 B figure.

| offset | field |
| --- | --- |
| 0..6 | 35 trit slots, 32 used, 3 pad trits of 0 |
| 7..8 | int16 group scale, Q8.8 |
| 9..10 | uint16 column base |
| 11 | tag, 1 = ternary |
| 12..13 | uint16 row |
| 14..15 | uint16 delay in ticks |
| 16 | structural-mask summary |
| 17 | lesion-mask summary |
| 18 | xor checksum of bytes 0..17 |

A bad checksum is reported and the weights are still decoded. Plasticity state is not inside these 19 bytes. The owner's +0.40 B/synapse eligibility budget is a separate allocation and is not allocated in v0.

**Contract.** Weight: packed trit. State: the caller's membrane or activation (Q16.16 or posit16). Accumulator: int64, exact, order-independent, because integer addition commutes. The VM's `TDOT` keeps the low 32 bits of that sum in a register.

## int4 and int8

**int4.** Two's-complement nibble, -8..7, low nibble first. The 28-byte block is the HW04 layout: 16 B weights, 2 B IEEE FP16 scale, 2 B tile id, 8 B of 2-bit masks. 28/32 = 0.875 B/synapse.

**int8.** One byte, -128..127. Dot product accumulates in int64.

**Binary ±1.** Packed in bits, 0 = +1 and 1 = -1, compared with XNOR-popcount (`fsa_bipolar_dot_packed`). Accumulator int64.

**NF4.** The 16 QLoRA quantile levels (Dettmers et al., NeurIPS 2023), nearest-level quantize, dequant = level * scale. Adapter, not a training kernel.

**FP8 E4M3, FP16, BF16.** Storage codecs. Arithmetic is not done in those formats; values convert to FP64 and back with round-to-nearest. FP8 E4M3 has no infinity; the all-ones mantissa at max exponent is NaN; overflow saturates to the largest finite code.

**TF32.** `fsa_tf32_math` clears the low 13 mantissa bits (19 value bits) and leaves the value in a 32-bit float. There is no RAM saving. That is ALF-006.

**MXFP4.** `fsa_e2m1_encode` maps onto the E2M1 magnitude set {0, 0.5, 1, 1.5, 2, 3, 4, 6}. A shared E8M0 block scale and a full MX kernel are roadmap. The cell is an adapter.

## Posit16, es = 1

Sign bit, then a regime, then 1 exponent bit, then fraction. useed = 4.

| pattern | value |
| --- | --- |
| 0x0000 | 0 |
| 0x8000 | NaR |
| 0x4000 | 1 |
| 0x5000 | 2 |
| 0x6000 | 4 |
| 0x4800 | 1.5 |
| 0x5800 | 3 |
| 0xC000 | -1 |

Negative encodings are the two's complement of the positive pattern. There is no signed zero and no infinity.

**Rounding.** Add, sub, and mul decode to a signed magnitude times a power of two, operate with a 128-bit alignment so two posit16 values cannot fall off the end of a 64-bit word, then encode once. Round to nearest, ties to even (the least significant bit of the posit stays clear). NaR propagates. Every non-NaR code round-trips through decode and encode; the test checks all 65536.

**Conversion.** `fsa_posit16_to_f64` is exact: every posit16 value is a dyadic rational inside the FP64 range. `fsa_posit16_from_i32` is exact while the integer fits. `fsa_posit16_to_i32` truncates toward zero and saturates. Posit-to-posit conversion does not go through FP64.

Takums are not implemented. Posit16 is the real format because the 2022 posit rules are stable enough to test. A takum codec would be a second tapered format, not a different architecture, and it is roadmap.

## Residue lanes

Moduli m = {7, 8, 9, 11}, pairwise coprime, M = 5544. A value in 0..5543 is the 4-tuple (x mod m_i). Add and multiply are componentwise and have no carry between lanes. Reconstruction is the explicit CRT:

| i | m | M/m | inverse of M/m mod m |
| --- | --- | --- | --- |
| 0 | 7 | 792 | 1 |
| 1 | 8 | 693 | 5 |
| 2 | 9 | 616 | 7 |
| 3 | 11 | 504 | 5 |

Negative inputs are normalized into 0..M-1 before the residues are taken. This is a small exact ring, not a big-integer replacement. Division and comparison are not lane-local; convert back first.

## Q16.16

Signed 32-bit, 16 fraction bits. `fsa_qadd` saturates. `fsa_qmul` rounds half away from zero, then saturates. This format is for membrane state, poses, and the scan primitive. It is not used for the ledger.

## Stochastic rounding

`fsa_stoch_round(x, rand32)` splits x into floor and fraction and compares the fraction to a Philox-derived unit interval (the top 24 bits). It is an operator (PM21), not a storage type. The same (value, draw) pair always rounds the same way.

## Compensated FP64 ledger

Eleven pools, in order: `E_patch`, `E_gut`, `E_blood`, `E_stores`, `E_atp`, `E_tissue`, `E_kinetic`, `E_elastic`, `E_detritus`, `E_heat_phys`, `E_diss_num`.

Each pool is a Neumaier pair `(sum, comp)`:

```
t = sum + x
if |sum| >= |x|: comp += (sum - t) + x
else:            comp += (x - t) + sum
sum = t
```

The reported total is `sum + comp`. The residual is

```
|(sum of pools + E_out) - (E_0 + E_in)| / (E_0 + E_in)
```

and the gate is `< 1e-12`. `E_heat_phys` and `E_diss_num` accept deposits and reject withdrawals; a rejected withdrawal increments `second_law_faults` and does not move energy. Integer quanta are added as exact FP64 integers (they are exact up to 2^53). A direct `comp_add` of `-2e-11` on a pool of 1 fails the gate; `-1e-5` fails it too; a closed sequence of moves does not. Adding `1e-6` to `1e5` in FP32 is a no-op (BUG-03); the test checks that, and the ledger does not use FP32.

## Deterministic transcendentals

`fsa_exp_det` reduces by ln 2 using hex constants, then a degree-6 Taylor polynomial in Horner form. The translation unit is built with `-ffp-contract=off`, so the compiler does not contract the polynomial into FMAs. `exp(0)` is 1. Sigmoid and tanh are built from it. They are not correctly rounded libm. They are the same bits on a given build. Cross-OS bit-exactness of these polynomials is a property of IEEE addition and multiplication under that flag; it is not certified here on Windows, because CI is Linux. The ledger does not use them.

## Intervals

`FsaIval` is a closed interval. Add is endpoint add. Mul takes the min and max of the four products. This is the v0 uncertainty type. It is not wired through the ISA.

## Q register

`fsa_q_bytes(q)` accepts an integer q in 0..10 and returns `16 * 2^q` bytes, which is `2 * 2^q` FP64 complex amplitudes. q = 10 is 16384 bytes. q = -1, 32, and any non-integer (the API is `int`) are rejected before any shift. The test exists because `1 << 32` in C is not a safe way to write `2^32` (BUG-04). No quantum state is simulated.
