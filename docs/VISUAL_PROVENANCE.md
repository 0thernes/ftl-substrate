# Visual provenance

Every channel the viewer paints is a function of named fields on the snapshot. The renderer does not draw a random number. If a mark looks noisy, the noise was already stored on the creature by `NOISE`, which in lab mode is Philox and in feral mode is a journaled hardware draw. Render does not call the entropy source.

The world hash is taken before and after `fsa_render_grid` and after `ui_open`. The hash does not include the pixels. A test checks that.

## Channels

| channel | state | function |
| --- | --- | --- |
| metabolic glow | `atp` | `Y = clamp(atp, 0, 255)`. Painted as the body disk's value. |
| lineage hue | `parent` if set, else `id` | bucket `(id % 12)`, one of twelve fixed sRGB colors, scaled by `Y`. |
| age | `age` | bar of length `min(max(age, 0), 28)` on row 2 of the cell. |
| verb marks | `last_verbs` | pixel `(k, 0)` is bit `k` of the low 8 bits. |
| shimmer | `tick`, `osc` | row 1 is `(tick + osc) & 255`. |
| emission | `parts[0].emit` | one pixel, `emit >> 8`, separate from metabolic glow. `emit` is written by `fsa_eval_look` from `atp` and material nodes. |
| glyph | `parts[0].glyph` | 4×4 stamp of the low 16 bits, off the disk. Any codepoint is stored; the stamp is the low bits, the viewer text uses the codepoint. |
| style | first style node `kind` | one pixel, `kind * 12`. |
| sparkle | `parts[0].vx`, `vy`, `id` | one pixel if velocity is nonzero. Velocity is where `NOISE` writes its draw. |
| material color | `parts[].L`, `C`, `H` | OKLCH. The ecology view mixes this with the lineage palette. `L`, `C`, `H` are not clamped to sRGB in the state. |
| motion | `parts[].x`, `y`, `z` | positions in the ecology view. The provenance grid centers each body so the other channels can be read back. |

Bloom, caustics, and chromatic fringes in the ecology view are screen-space reads of `emit` and the disk edge. They do not add a new random field and they are not written into the soup.

## Decode

`fsa_decode_cell` reads a grid frame and returns energy, lineage bucket, age, and the verb bits. `fsa_decode_score` compares those to the creatures that were painted.

On the build VM, one controlled set of 16 creatures:

| channel | accuracy |
| --- | --- |
| energy | 1.000 |
| lineage (atp ≥ 32) | 1.000 |
| age | 1.000 |
| verb bits | 1.000 |

Chance for those four, on that set, is about 1/220, 1/12, 1/9, and 1/2. The test fails if energy, age, or verb bits drop to 0.95 or if lineage drops to 0.90. A later change that stops painting `atp` into the disk fails the test.

Two creatures with the same `atp`, `age`, `parent`, `last_verbs`, `id`, and zero velocity produce the same decoded tuple. Changing `atp` changes only the energy reading in that check.

## What this does not claim

The grid is a readable encoding of those fields, not a photograph of a finished film look. The ecology view uses the same fields and is harder to invert once bodies overlap. Overlap is why the decode score uses the grid.
