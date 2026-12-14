# FTL visual and body gene catalog (STYLES)

Built 2026-12-14 for Alex Donahue's open-ended feral A-Life project. Companion files: `STYLES.csv` (the catalog) and `MIXING.md` (how genes combine, evolve and devolve). Nothing here was committed to any repo.

## 1. What this is

A catalog of **building blocks**, not of combinations. Each row is one gene a creature can carry: an art style, a medium, a render mode, a colour operation, a light channel, a texture, a glyph source, a body plan, a movement, or a change process. The principle Alex set is "no limits, totally open": every gene can mix with any number of others, hybridise, morph, mutate, evolve, devolve, be pruned, die out, emerge, be adopted, and react to world state. The catalog therefore lists the parts and `MIXING.md` lists the rules; the combinations are produced on the fly by the simulation and are never stored as a table.

Columns: `id, family, subfamily, name, description, parameters, state_hooks, mix_notes`.

- `parameters`: the evolvable knobs, with rough ranges. They are starting suggestions, not limits.
- `state_hooks`: world and creature state the gene can read (energy, age, light, neighbours, lineage, threat, and so on).
- `mix_notes`: how the gene tends to combine. Movement rows linked to operators name the `OPERATORS.csv` id.

ID prefixes: AS art styles, MD media, RM render modes, GN genres, CL colour, LM light/material, TX textures, GL glyphs, MO morphology, MV movement, CP change processes.

## 2. Counts per family

| # | family | entries |
|---|---|---|
| 1 | art styles and movements | 879 |
| 2 | media and techniques | 359 |
| 3 | render modes | 439 |
| 4 | genres and visual modes | 711 |
| 5 | color models and operations | 925 |
| 6 | light and material channels | 446 |
| 7 | textures and surfaces | 690 |
| 8 | glyphs and typography | 1,208 |
| 9 | body shape and morphology | 827 |
| 10 | movement and locomotion | 1,737 |
| 11 | change processes | 20,760 |

**Total: 28,981 entries.**

Where the entries come from:

| source | entries |
|---|---|
| modifier variants (prefix x base process) | 12,640 |
| hand-curated lists | 7,951 |
| WordNet verbs | 5,664 |
| WordNet derived nouns/adjectives | 2,309 |
| operators linked from OPERATORS.csv | 417 |

Honesty notes on the counts:

- The **change-process** family is the largest on purpose. It holds 5,664 single and short multi-word verbs pulled from WordNet's verb hierarchy under roots for change, reaction, adaptation, interaction, shape change, emergence, death, decay, growth, reproduction, blending, imitation, adoption, mutation, pruning, communication, sensing and learning; 2,309 derived nouns and adjectives (qualities and process names such as "adaptation", "reactive"); 147 hand-picked A-Life and dynamics processes WordNet lacks (coevolve, exapt, quorum sense, stigmergy, Baldwin effect, macro invent, and so on); and 12,640 **modifier variants**. The modifier variants are systematic coined compounds of 79 prefixes (hyper-, hypo-, self-, co-, retro-, photo-, chrono-, xeno-, ...) and about 160 base processes (for example `hyper-morph`, `photo-react`, `xeno-adopt`). They are deliberately generated vocabulary, not dictionary words, and each one is a parameterised flavour of its base process.
- The WordNet verbs are broad. Because they come from whole subtrees of "change", "interact", "move" and "make", some are only loosely about creature traits (for example cooking or legal verbs). They are kept for breadth, as Alex asked for thousands of verbs and synonyms, and each carries its WordNet definition and sense id so they can be filtered later. Agent nouns ("a person who ...") were removed.
- Many entries in families 1 to 10 had no hand-written note. Their descriptions are templated from the name and subfamily (for example "Texture gene 'Cork' (mineral, geological and physical surfaces)"). They are accurate but short.
- Unicode data comes from the Unicode Character Database 18.0 files (`Blocks.txt`, `Scripts.txt`): 347 blocks plus the 3 private-use blocks, and 177 scripts. Blocks for surrogates are skipped because they are not characters.
- 417 movement rows are the body and motion operators from `OPERATORS.csv`, named like `Drift [QF001]`, so locomotion genes link straight to the operator catalog.
- Names can repeat across families (for example "Iridescence" as a mood descriptor and as a material channel). IDs are unique.

## 3. Subfamilies

| family | subfamily | entries |
|---|---|---|
| art styles and movements | digital, generative and internet aesthetics | 309 |
| art styles and movements | folk, craft and decorative | 194 |
| art styles and movements | modernism | 77 |
| art styles and movements | East, South and Southeast Asian | 68 |
| art styles and movements | African, Oceanic and Indigenous | 63 |
| art styles and movements | prehistoric and ancient | 58 |
| art styles and movements | baroque to 19th century | 40 |
| art styles and movements | architecture-derived visual idioms | 39 |
| art styles and movements | medieval and renaissance | 31 |
| media and techniques | sculpture, relief and craft media | 127 |
| media and techniques | painting | 62 |
| media and techniques | printmaking | 62 |
| media and techniques | textile and fibre | 62 |
| media and techniques | drawing | 46 |
| render modes | geometry and primitives | 271 |
| render modes | raster and stylised shading | 168 |
| genres and visual modes | mood, tone and visual mode descriptors | 365 |
| genres and visual modes | genre and subject modes | 346 |
| color models and operations | palettes | 538 |
| color models and operations | colour operations | 198 |
| color models and operations | colour models and spaces | 108 |
| color models and operations | gradients and palette structures | 81 |
| light and material channels | surface response and material | 307 |
| light and material channels | emission and glow | 139 |
| textures and surfaces | mineral, geological and physical surfaces | 319 |
| textures and surfaces | noise and procedural | 224 |
| textures and surfaces | natural surfaces and biological coverings | 147 |
| glyphs and typography | Unicode blocks | 347 |
| glyphs and typography | glyph and stroke operations | 248 |
| glyphs and typography | historical and unencoded scripts | 214 |
| glyphs and typography | typographic classification and font features | 193 |
| glyphs and typography | Unicode scripts | 177 |
| glyphs and typography | procedural glyph invention | 26 |
| glyphs and typography | private-use blocks (invented glyphs) | 3 |
| body shape and morphology | body plans | 561 |
| body shape and morphology | symmetry and topology | 266 |
| movement and locomotion | gaits and locomotion | 1,320 |
| movement and locomotion | operator-linked body motion | 334 |
| movement and locomotion | operator-linked locomotion | 83 |
| change processes | modifier variants (prefix x base process) | 12,640 |
| change processes | change (cause) | 1,770 |
| change processes | interaction | 1,070 |
| change processes | derived: change (cause) | 719 |
| change processes | change (undergo) | 677 |
| change processes | creation and making | 508 |
| change processes | derived: interaction | 444 |
| change processes | transformation | 269 |
| change processes | derived: change (undergo) | 259 |
| change processes | derived: creation and making | 200 |
| change processes | separation and division | 178 |
| change processes | reaction and response | 154 |
| change processes | emergence | 140 |
| change processes | pruning | 135 |
| change processes | morphing and shape change | 132 |
| change processes | growth and development | 127 |
| change processes | hybridisation and mixing | 101 |
| change processes | adaptation | 84 |
| change processes | derived: reaction and response | 78 |
| change processes | derived: separation and division | 78 |
| change processes | derived: emergence | 65 |
| change processes | derived: growth and development | 64 |
| change processes | sensing and perception | 62 |
| change processes | decay and devolution | 61 |
| change processes | regulation and control | 59 |
| change processes | derived: pruning | 56 |
| change processes | derived: hybridisation and mixing | 54 |
| change processes | adoption and imitation | 48 |
| change processes | derived: regulation and control | 41 |
| change processes | destruction | 39 |
| change processes | derived: morphing and shape change | 35 |
| change processes | derived: adaptation | 34 |
| change processes | death and dying out | 33 |
| change processes | derived: sensing and perception | 33 |
| change processes | oscillation and fluctuation | 30 |
| change processes | learning and memory | 30 |
| change processes | reproduction and copying | 27 |
| change processes | evolution | 26 |
| change processes | derived: decay and devolution | 26 |
| change processes | derived: transformation | 26 |
| change processes | derived: destruction | 25 |
| change processes | derived: adoption and imitation | 19 |
| change processes | loss and disappearance | 18 |
| change processes | state transition | 11 |
| change processes | mutation | 10 |
| change processes | derived: loss and disappearance | 10 |
| change processes | variation | 8 |
| change processes | derived: oscillation and fluctuation | 8 |
| change processes | derived: death and dying out | 8 |
| change processes | derived: mutation | 8 |
| change processes | derived: reproduction and copying | 6 |
| change processes | derived: learning and memory | 6 |
| change processes | derived: variation | 5 |
| change processes | signalling and communication | 4 |
| change processes | derived: evolution | 2 |

## 4. Highlights

- **Whole Unicode range, including the uncatalogued parts.** All 353 blocks are indexed, including the Private Use Area (U+E000..U+F8FF) and Supplementary Private Use Areas A and B (U+F0000..U+10FFFD), 137,468 private-use codepoints in total. Those are where lineages put glyphs that exist nowhere else. `Procedural glyph invention` and its 25 sibling procedures (stroke-grammar rewrite, reaction-diffusion glyphs, lineage-hash glyphs, unassigned-codepoint claim, and others) generate new outlines.
- **Light and material are evolvable per part.** Glow, shimmer, sparkle, iridescence, thin-film and structural colour, translucency, subsurface scattering, fluorescence, phosphorescence, dispersion, caustics, metallic, roughness, holographic foil, blackbody glow, bioluminescence, and chromic materials that change colour with temperature, light, water, voltage or pH.
- **Colour is computed in floating point.** Spaces include OKLab/OKLCH, JzAzBz, ICtCp, CAM16, spectral rendering and HDR encodings (PQ, HLG, scRGB). Operations include pigment-style mixing (Kubelka-Munk, Mixbox), palette cycling, gradient maps and state-to-colour mappings. There are 538 named palettes, from mineral pigments to retro console palettes to internet aesthetics.
- **Topology is a body gene.** Möbius strip, Klein bottle, real projective plane, sphere eversion, torus knots, Hopf fibration, gyroids and other minimal surfaces, tesseract and 4D polytope projections, fractal curves and Penrose tilings sit beside ordinary animal body plans.
- **Styles span history and the internet.** Prehistoric and ancient, medieval, Baroque to modernism, East, South and Southeast Asian, African, Oceanic and Indigenous, folk and craft, and digital, generative and internet aesthetics (vaporwave, weirdcore, glitch art, Frutiger Aero, and more).
- **Change processes are genes too.** A creature's update rules for its own traits (react, adapt, prune, devolve, hybridise, coevolve, ...) are inherited, mixed and mutated like any visual gene, so the way a lineage changes can itself evolve.

## 5. Ten standout entries and mixes

1. **Private-use glyph invention** (`Block: Private Use Area` + `Procedural glyph invention`): a lineage grows its own alphabet in codepoints no standard defines, shown as body markings or a glyph-mosaic skin.
2. **Möbius strip body** (`Möbius strip`) with a **reaction-diffusion** skin (`Reaction-diffusion spots`): a one-sided body whose Turing pattern runs around the twist and meets itself inverted.
3. **Tesseract projection** body (`Tesseract projection`) rotating in 4D, so the 3D shadow turns inside out.
4. **Thin-film iridescence** (`Iridescence` + `Thin film interference` + `Oil slick`) driven by view angle and wetness, giving oil-on-water colour shifts.
5. **Blackbody glow** (`Blackbody glow`) tied to energy: a creature shifts from dull red to blue-white as its energy rises.
6. **Gray-Scott mitosis texture** (`Gray-Scott mitosis`): spots that split and multiply across the skin like dividing cells.
7. **Kintsugi** (`Kintsugi`) mixed with **crack** textures: injuries become gold seams, a visible history of damage.
8. **Risograph** (`Risograph`) with fluorescent spot palettes (`Palette: risograph fluorescent pink`): misregistered, grainy spot-colour bodies.
9. **Supershape / superformula** bodies (`Supershape body`): one small set of numbers spans starfish, seeds, shells and shapes with no name.
10. **Comb jelly rainbow** (`Comb jelly rainbow`): diffraction colours from beating cilia, mixing a movement gene (`Metachronal wave`) with a light gene.

Mixes across families are described in `MIXING.md`.

## 6. Files

- `/workspace/ftl-notes/STYLES.csv`, `STYLES.md`, `MIXING.md`
- Copies: `/cursor/stores/store-52d8782f-ce7e-43ae-a6af-030ea4e6b17c/ftl-notes/`
- Build scripts and vocabulary sources: `/workspace/ftl-styles/` (not part of the deliverable)
