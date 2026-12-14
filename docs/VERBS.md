# Verb sub-ISA

FSA-1 (`docs/ISA.md`) is the 16-bit machine. Creature bodies do not reuse those opcodes. A genome is a stream of 16-bit verb words executed by `fsa_verb_exec`. The two encodings share a width and nothing else. A bit flipped in a genome is still a verb word. It is not an FSA-1 instruction unless a program loads it into the VM on purpose.

## Compact word

```
15..10 verb     9..6 a (signed)     5..3 b (axis)     2..0 c (rate)
```

`a` is a two's-complement nibble, −8..7. `a = 0` is the identity for every verb, so the all-zero word is a no-op and costs nothing. Codes 48..63 are verbs 0..15 with `a` negated in the nibble. Negating −8 stays −8, because the nibble cannot hold +8.

The compact amount is `(int32_t)a << (12 + c)` in Q16.16. Axis `b` is one of eight directions in the plane. That is the short form.

## Wider words

`0x003F` (TRANSLATE, a=0, b=7, c=7) is a prefix. Alone, or with a truncated payload, it is a no-op. The next word's top nibble selects the form:

| form | use |
| --- | --- |
| 0 CALL | `aux` index words, little-endian, then an argument word. The index is not capped at 16 bits. |
| 1 PARAM | full-precision amount, axis, or rate. Q16.16 is two words. posit16 is one word, converted with the integer posit decode. `ncomp` is 1..4, so an axis can be 2D, 3D, or 4D. |
| 2 DEF | a macro body. The id is two words (a `uint32` stored across them, widened to 64 by the world table). |
| 3 COLOR | absolute OKLCH. Not clamped. |
| 4 GLYPH | any `uint32` codepoint. Unicode scalars are 0..0x10FFFF. Larger values are private indexes. |
| 5 NODE | one effect, material, or style node. |
| 6 SKIP | skip `aux` words. Unknown future forms use this so a new word does not fault. |
| 7 MACRO | define a material, style, or effect macro from the node just added. |

Ids at and above 1000000 are creature macros. Ids 64..692 are the 929 catalog rows in `docs/OPERATORS.csv`. Ids 0..63 are the core verbs and the inverse aliases.

## Core verbs

The 48 names and codes are `docs/CORE_VERBS.csv`. Codes 0–15 are body, 16–25 dynamics, 26–35 local interaction, 36–46 appearance and population, 47 is CA and is also local.

Local verbs are SENSE, ATTRACT, REPEL, ADHERE, ENCLOSE, EXCHANGE, EMIT, ABSORB, ALIGN, COUPLE, and CA. With no neighbour and no field quanta in range they do not move state and do not charge the ledger.

Each non-identity firing that has the ATP pays `1 + min(32, |amount| >> 16)` quanta from ATP to heat through `fsa_ledger_move`. GROW moves 2 ATP to tissue and adds a part. EMIT moves ATP to the patch field. ABSORB moves patch quanta back. EXCHANGE moves ATP between two wallets and, when the low bit of `c` is set, copies one DEF from the neighbour. The dome total does not change on a wallet-to-wallet move.

## Macros

A creature defines a named chain with DEF. The chain is stored on the world vocabulary with a creator, a parent id, a body hash, and a use count. Children inherit the genome, so they inherit the DEF. EXCHANGE can copy the DEF onto another genome. Calling an unknown id is a no-op, not a fault.

The catalog is loaded from `docs/OPERATORS.csv` (929 rows). Each row's `core_decomposition` is the body. `visual-only` rows do not run the physics and do not charge ATP. `simulation state` and `state+appearance` rows do.

Examples, using the catalog's own decompositions:

| name | id | chain |
| --- | --- | --- |
| Mean Reversion | QF003 | FEEDBACK + DAMP |
| Engulf Wrap | OB014 | SENSE + ENCLOSE + ABSORB |
| Dropout | ML002 | NOISE + PHASE |
| Möbius Twist Glue | TG001 | GLUE + TWIST |

A longer engulf, SENSE + ADHERE + ENCLOSE + ABSORB, is a legal creature macro. It is not a separate catalog row. OB014 does not include ADHERE.

## Bodies

Parts are points with Q16.16 positions, velocities, a radius, a solidity, a glyph, and OKLCH. Springs pull neighbours in a chain. GLUE adds a spring from the last part to the first. PHASE lowers solidity; a fully ghosted creature is not a contact. The integrator does not book ½mv². The ledger charges the verb price.

## Open vocabulary

Nothing in the interpreter stops at 48 verbs, a fixed genome length, or a fixed material list. Fuel for one creature on one tick is `4 * genome_words + 64`. That grows with the genome. It is a host limit so a macro that calls itself returns, not a cap on the vocabulary. A call deeper than 32 returns. Both are recorded here so they are not mistaken for language rules.
