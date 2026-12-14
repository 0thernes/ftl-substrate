# MIXING: how FTL visual and body genes combine, evolve and devolve

Companion to `STYLES.csv` and `STYLES.md`. Built 2026-12-14. Not committed to any repo.

## 1. Principle

No limits, totally open. Any gene from any family can combine with any number of other genes, including genes from other families. A style can mix with a texture, a glyph, a light channel, a body topology and a movement. Mixed results are themselves genes: they can be inherited, named, mixed again, mutated, pruned or lost. Combinations are **generated on the fly** when a creature is born, mutates or reacts. They are never stored as a table, because the number of possible combinations is far larger than any drive could hold (section 6).

A creature's look is an **effect tree**: a tree whose leaves are catalog genes (with their parameter values) and whose internal nodes are mixing operators. Change-process genes (family 11) attach to nodes and say how that node updates over time and reacts to world state.

## 2. Mixing operators

Each operator takes 2, 3 or N inputs. Inputs may be leaves or whole subtrees, so operators nest.

| operator | inputs | what it does | typical parameters |
|---|---|---|---|
| Weighted blend | 2..N | Interpolates parameter values or outputs with weights that sum to 1. For colours, blending happens in a chosen space (OKLCH by default, linear RGB or spectral when pigment-like). | weights w1..wN; blend space; easing |
| Layer stack | 2..N | Stacks genes as layers, each with a blend mode (normal, multiply, screen, overlay, add, difference, colour dodge, hue, luminosity, ...), opacity and optional mask. Order matters. | per-layer mode, opacity, order |
| Mask | 2..3 | One gene decides where another shows: by body part, by texture threshold, by noise, by glyph shape, by depth, by state. | mask source; threshold; softness; invert |
| Splice / crossover | 2..N | Swaps subtrees between parents' effect trees, the visual analogue of genetic crossover. Offspring can carry style branches from one parent and material branches from another. | cut points; donor choice; splice rate |
| Morph | 2..N | Continuously interpolates between genes over a morph parameter t, which can be driven by age, state or time. Works for shapes (morph targets, SDF smooth blend), glyphs (outline interpolation) and styles (cross-fade). | t; easing; driver |
| Per-body-part assignment | N | Assigns different genes or mixes to different parts (head, limbs, tail, shell, glow organs). Parts can inherit from the body default or override it. | part -> gene map; inheritance flag |
| Temporal alternation | 2..N | Cycles through genes over time: periodic, rhythmic, stochastic, or phase-locked to neighbours. | period; duty; phase; order; jitter |
| State-driven switching | 2..N | Picks which gene is active from world or creature state: energy, threat, light, temperature, season, neighbours, signals. Includes threshold, hysteresis and probabilistic switches. | condition; thresholds; hysteresis; driver |
| Recursive nesting | 1..N | Puts a mix inside a mix to any depth. A layer can contain a blend of morphs of splices. Depth is limited only by the creature's memory and energy budget. | depth; budget |
| Macro invention | N | Names a whole subtree and stores it as one new gene in the lineage's own repertoire, so later mutations act on it as a unit. This is how unnamed new styles and hybrids appear. | name; scope (individual, lineage) |
| Duplication | 1 | Copies a gene or subtree. Copies can then diverge, giving repeated motifs, extra layers or redundant parts. | count; divergence rate |
| Deletion | 1 | Removes a gene or subtree. The pruning route; deleted genes can stay dormant and heritable or be lost. | dormant flag |
| Domain warp / modulate | 2 | One gene distorts the coordinates or parameters of another (noise warping a texture, a movement driving a colour cycle). | strength; scale |
| Symmetry / tiling | 1..N | Repeats or mirrors a gene by a symmetry group (radial, dihedral, wallpaper, helical), or maps it onto a topology (Möbius, torus). | group; order; twist |
| Graft | 2 | Attaches a part or subtree from another creature or lineage, including by adoption from neighbours. | attach point; donor |
| Boolean / CSG | 2..N | Union, difference, intersection, smooth union for shapes and glyph outlines. | operation; smooth radius |

### Two, three and N at a time

Alex asked that any 3 can mix, and that colours, glyphs, styles, variants, light, texture, shape and movement can all mix with no limits. Every operator above accepts N inputs, so a mix of three is just N = 3, and there is no fixed maximum. Examples:

- **3 styles:** layer stack of ukiyo-e line, watercolor wash and risograph grain, each with its own opacity.
- **3 colours:** weighted blend in OKLCH of a palette stop from each of three parents.
- **3 glyphs:** stroke splice taking strokes from three scripts, producing a hybrid glyph.
- **N across families:** per-body-part assignment where the head is a voxel render, the body a stained-glass layer stack, the tail a glyph mosaic, all under one iridescent material and one pulsing glow, with a state-driven switch that swaps the head to wireframe when threatened.

## 3. How genes react to the world

Change-process genes (family 11) are update rules. A rule reads the `state_hooks` of the node it is attached to and changes that node's parameters, weights, active choice or structure. The same rule can attach to any family. Examples:

- **React / respond:** glow intensity rises with nearby signals; colour shifts when threatened.
- **Adapt:** roughness or camouflage texture moves toward the local background over time.
- **Interact:** neighbours' styles bleed into each other by adoption or mimicry.
- **Emerge:** local rules between parts produce a pattern no single gene encodes (reaction-diffusion skins, flocking glyphs).
- **Oscillate / pulse:** shimmer and breathing glow cycle with energy or day rhythm.
- Modifier variants (for example `photo-react`, `chrono-pulse`, `xeno-adopt`) specify what drives the rule or how strongly.

## 4. Evolution and devolution per family

Evolution acts on the effect tree and on parameter values. Devolution is the reverse direction: simplification, loss, return toward an ancestral state, or decay. Both are driven by mutation, selection, drift, adoption and pruning, and both can act on any node.

| family | mutation / evolution | devolution / loss | mixing-specific change |
|---|---|---|---|
| Art styles | Swap or perturb style; add a style layer; invent a macro style | Drop layers toward a plainer ancestral style; lose ornament | Style trees splice between parents; hybrids of hybrids |
| Media and techniques | Change medium, grain, stroke scale, opacity | Lose texture detail; revert to flat fill | Media stack as layers over styles |
| Render modes | Switch renderer; change resolution or detail | Fall back to simpler render mode under low energy | Per-part renderer assignment; compositing |
| Genres and visual modes | Shift mood or subject bias | Mood flattens to neutral | Biases weights of other genes |
| Colour | Perturb hue, chroma, lightness; mutate palette stops; change blend space | Desaturate; collapse palette to fewer stops; fade to grey | Palettes splice by stops; gradients morph |
| Light and material | Perturb channel values; add glow, iridescence, translucency | Channels decay to matte, opaque, non-emissive | Channels evolve independently and stack |
| Textures | Change noise scale, octaves, seed; switch texture family | Smooth out; lose pattern | Domain warp and masking between textures |
| Glyphs | Perturb strokes; add or delete strokes; claim new codepoints; invent glyphs | Lose strokes; drop glyphs from repertoire; revert to tofu-like placeholder | Stroke splice and outline blend across scripts |
| Body shape and morphology | Change proportions, add or remove parts, change symmetry order, add handles or twists (topology) | Lose parts, reduce symmetry complexity, return to blob-like ancestor | CSG and morph between body plans; modular grafts |
| Movement | Change gait, speed, amplitude, phase; adopt operator-linked motions | Lose gait complexity; slow or freeze | Gaits blend by weighted sum or sequence |
| Change processes | Mutate rate, threshold, driver; swap rule; attach rule to new node | Rule weakens, detaches or becomes dormant | Rules chain and nest; the way traits change itself evolves |

Other routes Alex named, and how they map:

- **Emergent:** new patterns or macros appear from interactions, then get inherited if they persist.
- **Pruning:** deletion of unused or costly subtrees, saving energy.
- **Dying out:** a gene disappears when no living carrier has it; it can be revived if a dormant copy survives.
- **Adaptive:** parameters move toward values that fit current conditions.
- **Adoption:** a creature copies a gene from a neighbour or another lineage (horizontal transfer), including glyphs and styles.
- **Hybrid:** offspring or grafts combine genes from different parents or lineages.
- **Morph:** gradual interpolation between genes, within a life or across generations.
- **Mutated:** random change to parameters, structure or rule.
- **Reactive, responsive, adaptive, interactive** and their thousands of synonyms and modifier variants are listed in family 11 of `STYLES.csv`.

Costs: every node costs energy and memory in proportion to its complexity and depth. That cost is what makes pruning and devolution possible, and what keeps the open-ended space from exhausting the machine.

## 5. Representation sketch

```
node := Leaf(gene_id, params)
      | Blend(weights, [node...])
      | Stack([(node, blend_mode, opacity, mask?)...])
      | Mask(node, node, params)
      | Morph([node...], t, driver)
      | Parts({part: node})
      | Alternate([node...], period, driver)
      | Switch([(condition, node)...], driver)
      | Macro(name, node)
      | Rule(change_process_id, params, node)
```

Sexual reproduction splices trees; mutation edits nodes; macros let lineages build their own vocabulary.

## 6. Combinatorics (honest version)

Let N be the number of catalog genes (N = 28,981 in this build), and let family sizes be n1..n11.

**Choosing genes.** The number of unordered sets of k distinct genes is C(N, k) = N! / (k! (N-k)!). Summing over all k, the number of non-empty subsets is 2^N - 1. For N = 28,981 that is about 10^8724, a number with more than 8,700 digits.

**Ordered mixes.** If order matters (layer stacks), k distinct genes can be arranged in P(N, k) = N! / (N-k)! ways. If repeats are allowed, N^k.

**Weights and parameters.** Each gene carries continuous parameters. If each parameter is stored with b bits, a gene with p parameters has about 2^(b p) settings, and a mix of k genes has about 2^(b p k) before counting structure. With floating-point parameters the count is effectively unbounded for practical purposes, which is what "millions to quadrillions of options" points at.

**Tree structures.** The number of ways to arrange k leaves into a tree grows very fast. The number of rooted trees with k leaves and unrestricted internal operators is counted by variants of the Catalan numbers; with m operator types and unrestricted arity the count is larger still. Nesting depth is not capped by the rules, only by budgets, so the space is open-ended: for any mix there is always a larger one.

**Cross-family mixes.** A mix that takes one gene from each of several families has product n_a * n_b * ... possibilities, and allowing any number from any family gives the subset count above over the union.

**What is stored.** Only the catalog (the building blocks, about 29 thousand rows) and each living creature's own effect tree. A creature stores one tree, typically tens to hundreds of nodes. No combination table exists or is needed. The huge counts above describe possibilities, not memory. Cost scales with living creatures, tree sizes and pixels drawn, which the energy and memory budgets cap.

**Worked illustration.** With N = 28,981: pairs C(N,2) is about 4.2 x 10^8; triples C(N,3) is about 4.1 x 10^12; sets of 5 are about 1.7 x 10^20. These count only which genes are chosen, not weights, parameters, operator choice, order, masks or nesting, each of which multiplies the total.

## 7. Limits that are real

- Compute and memory per creature and per frame; deep recursive trees cost more.
- Renderer support: some render modes or materials may be approximated at first.
- Readability: very deep mixes can turn to mud visually; selection and pruning are expected to keep lineages legible, but that is a hypothesis to test, not a guarantee.
