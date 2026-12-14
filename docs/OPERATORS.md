# FTL Substrate Operator Catalog

Generated 2026-12-14 for Alex Donahue's FTL A-Life substrate. 929 derived operators across 35 domains, built from a core of 48 primitive verbs.

Companion files: `OPERATORS.csv` (every derived operator, 15 columns), `CORE_VERBS.csv` (the 48 core verbs).

## 1. What this is, honestly

- Every operator is a named, parameterised **macro of 1 to 4 core-verb words**. The substrate runs only core verbs. Names such as "Engulf Wrap" or "Mean Reversion" are labels for useful, recurring chains. A genome does not need to contain the label to produce the behaviour.
- Operators are drawn from real technical vocabulary, but each is a **loose creature-scale analogue**, not a faithful implementation of the source field. For example "Kelly Sizing" sets how much energy a creature commits per move. It does not trade anything.
- "Quantum-inspired" operators are classical simulations of the idea. Nothing in this catalog needs or claims quantum hardware.
- Cost tiers (low/med/high) are rough guesses from the number and kind of core verbs, not measurements. Nothing here has been profiled on the substrate yet.
- The `inverse` column names the **opposing operator**, not an exact mathematical inverse. Only operators marked "self-inverse" or "negate first parameter" undo themselves exactly (within quantisation). Section 8 includes a check that measures the real round-trip error.
- Predicted behaviours (including the "wildest 50") are design predictions. None has been run in the substrate. Section 8 lists what to measure.
- 59 operators are single-verb presets (for example "Rotation Matrix" = ROTATE). They are kept because they give a named, tuned default for a core verb, and are flagged by `core_word_count = 1` in the CSV.

### What "visual-only" and "simulation state" mean

| sim_effect | Meaning |
|---|---|
| simulation state | Changes state that is hashed, replayed, and can alter energy, motion, contact or other creatures. |
| state+appearance | As above, and also writes the appearance channel. Other creatures can sense appearance, so this is real state. |
| visual-only | Runs in the viewer's **shadow pass**: it may read simulation state but writes only pixels. It is not hashed, has no energy cost in the simulation, and cannot change replay results. |

Counts: 873 simulation state, 5 state+appearance, 51 visual-only. Everything else the viewer shows (colour, glow, trails) comes from the creature's bits via those visual-only operators or from the plain appearance channel.

## 2. Core verbs and a candidate encoding

### Word layout (16 bits, every pattern legal)

```
bit  15..10   9..6    5..3    2..0
     verb(6)  a(4)    b(3)    c(3)
```

- **verb (6 bits)**: 0..47 are the core verbs below. **48..63 are inverse aliases**: code 48+k runs verb k (k = 0..15, the body verbs TRANSLATE to PHASE) with `a` negated. So all 64 codes are defined and no word can fault.
- **a (4 bits)**: signed amount, two's complement, -8..7. **a = 0 is the identity for every verb**, so the all-zero word is a no-op and a mutation toward zero is always safe. Ternary build: read a as two balanced trits (value mod 9, minus 4, range -4..4).
- **b (3 bits)**: axis, channel or mode selector, 0..7 (for example 3 spatial axes, 4 sensing channels: energy, signal, colour, density).
- **c (3 bits)**: rate, range or shift. On the int8 path the effective amount is `a << c`, giving 4-bit mantissa and 3-bit exponent without any multiply.
- A macro with more than three parameters spends extra words. Parameter names in the CSV map in order to a, b, c.
- Words in a macro run in listed order in one tick. Per-creature genome length caps how many macro words run per tick (the energy ledger charges each word).
- **Integration caveat**: this is a proposal for a verb-word class. I have not reconciled it with the FSA-1 opcode map in the substrate repo. Mapping options are (a) a coprocessor opcode whose operand word is this layout, or (b) a second word type selected by a mode bit. Either needs a check against docs/ISA.md.

### The 48 core verbs

| code | verb | target | local? | meaning | parameters | used by (ops) |
|---|---|---|---|---|---|---|
| 000000 (0) | TRANSLATE | body | - | Shift body or part along an axis | dist,axis | 57 |
| 000001 (1) | ROTATE | body | - | Rotate about an axis by an angle | angle,axis | 58 |
| 000010 (2) | SCALE | body | - | Uniform or per-axis size change (expand, shrink, contract, lengthen) | factor,axis | 109 |
| 000011 (3) | SHEAR | body | - | Slide layers past each other (skew) | amount,axis | 20 |
| 000100 (4) | REFLECT | body | - | Mirror across a plane or flip orientation | plane | 27 |
| 000101 (5) | TWIST | body | - | Rotation angle that varies along an axis | rate,axis | 13 |
| 000110 (6) | BEND | body | - | Curvature that varies along an axis | curvature,axis | 35 |
| 000111 (7) | FOLD | body | - | Crease and stack part of the body onto itself | crease,angle | 36 |
| 001000 (8) | INVERT | body | - | Inversion through a sphere or turning inside out | centre,radius | 10 |
| 001001 (9) | GLUE | body | - | Identify two boundaries (cylinder, Möbius, torus, Klein) | pair,twist | 21 |
| 001010 (10) | PROJECT4 | body | - | Rotate in a 4D plane then project to 3D (tesseract) | plane,angle | 6 |
| 001011 (11) | GROW | body | - | Add material or a segment along a direction | length,dir | 58 |
| 001100 (12) | CUT | body | - | Remove material, sever or sculpt away | where,size | 61 |
| 001101 (13) | SPLIT | body | - | Divide one part or creature into two | ratio,axis | 34 |
| 001110 (14) | MERGE | body | - | Join two parts or creatures into one | which,mode | 25 |
| 001111 (15) | PHASE | appearance | - | Per-part solidity and opacity: dematerialise and rematerialise, ghosting through contact | level,rate | 21 |
| 010000 (16) | DRIVE | motion | - | Apply force or velocity | force,dir | 73 |
| 010001 (17) | DAMP | motion | - | Friction, viscosity, drag | coef | 35 |
| 010010 (18) | OSC | time | - | Periodic modulation of another parameter | period,phase,depth | 83 |
| 010011 (19) | NOISE | time | - | Seeded stochastic perturbation | amp,colour | 74 |
| 010100 (20) | DELAY | time | - | Time lag, memory of past state, hysteresis | lag | 60 |
| 010101 (21) | FEEDBACK | time | - | Feed an output back into an input | gain,sign | 54 |
| 010110 (22) | THRESH | time | - | Nonlinear gate, switch or bifurcation | level,hyst | 108 |
| 010111 (23) | SMOOTH | time | - | Diffuse, blur, low-pass | radius | 64 |
| 011000 (24) | SHARPEN | time | - | Differentiate, edge-enhance, high-pass | radius | 23 |
| 011001 (25) | QUANT | time | - | Discretise to fewer levels | levels | 16 |
| 011010 (26) | SENSE | connection | **local** | Read the local field, gradient or contact of neighbours | channel,range | 198 |
| 011011 (27) | ATTRACT | connection | **local** | Pull toward neighbours or gradient | strength,range | 32 |
| 011100 (28) | REPEL | connection | **local** | Push away from neighbours or gradient | strength,range | 33 |
| 011101 (29) | ADHERE | connection | **local** | Bind to contact (stick, latch, hook) | strength,release | 50 |
| 011110 (30) | ENCLOSE | connection | **local** | Wrap the body around a contacted object (engulf) | depth | 8 |
| 011111 (31) | EXCHANGE | connection | **local** | Transfer energy, matter or signal with a contact | rate,channel | 34 |
| 100000 (32) | EMIT | population | **local** | Expel matter, signal or spores | amount,speed | 52 |
| 100001 (33) | ABSORB | population | **local** | Take in matter, energy or signal | rate,channel | 25 |
| 100010 (34) | ALIGN | connection | **local** | Match heading or velocity with neighbours | rate,range | 7 |
| 100011 (35) | COUPLE | connection | **local** | Synchronise phase with neighbours | strength,range | 22 |
| 100100 (36) | COLOR | appearance | - | Map state to hue, saturation, brightness, texture | hue,sat,val | 46 |
| 100101 (37) | BLEND | appearance | - | Interpolate between two states | alpha | 27 |
| 100110 (38) | COPY | population | - | Replicate a part or whole into a new instance | n,offset | 54 |
| 100111 (39) | SELECT | time | - | Conditional: pick a branch by state | test,branch | 92 |
| 101000 (40) | RANK | population | - | Order, sort or compare items | key,order | 27 |
| 101001 (41) | ACCUM | time | - | Accumulate, integrate, count | gain,limit | 48 |
| 101010 (42) | SCRAMBLE | population | - | Permute or hash state | key | 30 |
| 101011 (43) | COMPRESS | time | - | Reduce state to a code (summarise, forget detail) | ratio | 19 |
| 101100 (44) | DECAY | time | - | Leak energy, age, entropy | rate | 39 |
| 101101 (45) | ADAPT | time | - | Update a parameter from reward or error | rate,sign | 15 |
| 101110 (46) | SYMMETRIZE | body | - | Impose a symmetry group on the body or field | group,order | 35 |
| 101111 (47) | CA | connection | **local** | Apply a local neighbourhood update rule | rule,radius | 43 |

Groups: 0-15 body geometry and solidity, 16-25 dynamics and time, 26-35 local interaction (contact, field, adhesion, exchange), 36-46 appearance, information and population, and 47 (CA) which is also local. Verb 36 (COLOR) is the only verb that is visual-only by default.

## 3. How behaviour emerges from local rules (not hand-triggered animations)

The aim, like Fraser Price's particle-life style worlds, is that creatures **just start doing things**, and nobody wrote the "engulf animation". How the design supports that, and where it does not guarantee it:

**Local verbs.** These 11 core verbs read or write only what is within a creature's contact or sensing range: SENSE, ATTRACT, REPEL, ADHERE, ENCLOSE, EXCHANGE, EMIT, ABSORB, ALIGN, COUPLE, CA. They are the engine of unscripted behaviour. SENSE reads a small neighbourhood (contact flags, gradients of energy, signal, colour and density channels). ATTRACT and REPEL push along sensed gradients. ADHERE creates a spring-like bond with a contact. ENCLOSE bends the body to wrap around a contact. EXCHANGE and ABSORB/EMIT move energy and matter through the contact patch. ALIGN and COUPLE copy heading and phase from neighbours. CA applies a neighbourhood rule.

**No global triggers.** There is no "play engulf now" call. A verb acts only if its sensed input is present. With nothing in range, every local verb is a neutral no-op, so a lone creature is calm and a crowd is lively.

**Worked examples of how a named behaviour is predicted to arise:**

| Behaviour | Local rules that produce it | Why it appears without a script |
|---|---|---|
| Engulfing | SENSE (smaller contact in range) + ATTRACT + ENCLOSE + ABSORB | A creature that attracts to contacts and wraps its body around them will envelop small neighbours. Size ratio decides who wraps whom. Once enclosed, ABSORB moves energy in. |
| Swarming and flocking | REPEL (short range) + ALIGN (medium) + ATTRACT (long) | The three-range recipe known from boids yields flocks and milling rings. Different range settings give streams, mills or clumps. |
| Hugging | SENSE + BEND + ENCLOSE + ATTRACT with low force | The same ingredients as engulfing but with ADHERE strength high and ABSORB at zero. Evolution can tune one into the other by mutating parameters. |
| Hooking and latching | ADHERE with a release threshold + BEND | A curved tip that sticks on contact acts as a hook. Release threshold decides latching versus brief grab. |
| Fusing | ADHERE + MERGE when contact lasts longer than a limit | Bodies that stay in contact long enough knit together; no fusing event is scheduled. |
| Expelling | SCALE contraction + EMIT with DRIVE | Contraction when full pushes contents out; what is inside decides what comes out. |
| Slipping and sliding | SENSE (contact) + DAMP varying with contact slickness | Surfaces covered by a slick trail (EMIT of low-friction marker) make others slide or slip. |
| Budding and pinching off | GROW local + SCALE neck + THRESH + SPLIT | A local bulge with a narrowing neck separates when the neck crosses a threshold. |
| Oozing | GROW at front + CUT at rear + SMOOTH + DAMP | Net forward flow from a moving front and receding rear. |

**What would make this credible rather than hand-waving (design requirements for the substrate, proposed and not yet implemented):**

1. **Conservation and cost.** Every verb costs energy from the ledger and exchanges conserve it. Behaviours that do not pay for themselves die out, so what survives is behaviour that works in the local interactions.
2. **Mutation is always legal.** Because every word is valid and a = 0 is identity, mutation moves smoothly between nearby behaviours (a hug becomes an engulf by changing one parameter).
3. **Per-tick order is seeded but shuffled**, so creatures do not act in a fixed order that would look choreographed. Replay still reproduces everything exactly.
4. **Contact-driven ties.** Bonds, wraps and exclusion volumes make bodies physically affect each other, which is where cascades such as "one engulfs, another flees" come from.

**Limits, stated plainly.**
- Emergence is not guaranteed. Whether engulfing, mills or budding arise unprompted has to be measured. It depends on parameter ranges, energy budget and world density.
- Operators in this catalog that are decomposed into local verbs are *predicted* to produce the behaviour in groups; operators with no local verbs (for example "Sphere Eversion") are single-creature transformations and will look scripted unless something sensed triggers them.
- Local ops are more expensive to simulate because they need neighbour queries (a spatial grid or hash). Budget the world size accordingly.

## 4. Your words mapped to operators

Direct aliases are in the same catalog, not copies. A word can map to several operators with different mechanisms.

| Your word | Operators |
|---|---|
| phasing, dematerialise, rematerialise | OB001 Phase Through Contact; OB003 Phase Flicker; OB004 Dematerialise Dissolve; OB005 Rematerialise Coalesce |
| melting | PT012 Melting Liquefy; MA023 Viscoelastic Lag |
| evaporate, condense | OB006 Evaporate Wisp; OB007 Condense Gather; PT013 Boiling Vaporise; PT014 Condensation Droplet |
| sliding, slipping | OB010 Slide Glide; OB011 Slip Lose Grip |
| hooking, latching | OB012 Hook Grapple; OB025 Latch On; OB026 Latch Release |
| hugging | OB013 Hug Embrace |
| engulfing | OB014 Engulf Wrap |
| puking, expelling | OB015 Expel Retch; OB016 Regurgitate Offer; OB072 Cough Burst; OB091 Excrete Waste |
| exploding, imploding | OB008 Explode Burst; OB009 Implode Collapse; PF018 Cavitation Collapse |
| spiking | OB017 Spike Extrude; OB018 Spike Retract |
| spinning, rotating | PM003 Torque Spin-Up; PM005 Angular Momentum Spin-In; LA004 Rotation Matrix; GT018 SO(3) Tumble; LA020 Quaternion Slerp |
| swimming | OB019 Swim Undulate; OB020 Paddle Row; OB021 Jet Propel; OB102 Ciliate Row Beat |
| oozing | OB022 Ooze Creep |
| budding, pinching off | OB023 Bud Offshoot; OB024 Pinch Off |
| coiling, uncoiling | OB027 Coil Spiral Up; OB028 Uncoil Spring |
| wriggling | OB029 Wriggle; OB050 Slither Glide |
| pulsing | OB030 Pulse Throb; BI019 Heartbeat Pacemaker |
| shedding | OB031 Shed Skin; BI022 Moulting Ecdysis; OB089 Autotomy Drop Limb |
| swarming | OB032 Swarm Flock; OB097 Mill Vortex Ring; OB095 Huddle Pack |
| fusing | OB033 Fuse Flesh; BI012 Cell Fusion; MA021 Weld Bond; EC009 Symbiogenesis Merge |
| tearing | OB034 Tear Rip; MA004 Fatigue Crack; PM026 Stress Fracture |
| twist, bend | TG001 Mobius Twist Glue; OB027 Coil Spiral Up; CG001 Skeletal Rig Bend |
| contract, shrink, diminish | QF012 Drawdown Shrink; OB042 Pucker Purse; OB062 Wither Shrivel; MU010 Diminuendo Fade |
| expand, extend, lengthen | OB037 Inflate Puff; OB035 Reach Pseudopod; TY012 Ascender Reach; AS009 Hubble Expansion Stretch |
| shorten | OB036 Retract Recoil; ML006 Weight Decay |
| flip, inside out, outside in | TG010 Sphere Eversion; TG011 Inversion in a Sphere; OR003 Reverse Fold Tuck; LA006 Reflection Matrix |
| Möbius loop | TG001 Mobius Twist Glue; TG032 Mobius Strip Walk |
| tesseract | TG007 Tesseract Rotation; TG008 Hypercube Unfold; TG019 Hopf Fibration Link |
| morph | ML022 Latent Interpolation; CG004 Morph Target Blend; BI021 Metamorphosis Pupa |
| react, respond, adapt | NE009 Reflex Arc Loop; OB065 Flinch Recoil; CT014 Adaptive Gain Schedule; NE006 Sensory Adaptation Habituate |
| connect, interact | OB025 Latch On; GN003 Triadic Closure; GN001 Preferential Attachment; PQ003 Entanglement Link |

## 5. Counts

| Domain | Code | Operators |
|---|---|---|
| quant finance | QF | 32 |
| ML / deep learning | ML | 39 |
| data structures & algorithms | DS | 29 |
| linear algebra | LA | 29 |
| calculus / analysis | AN | 25 |
| topology & geometry | TG | 34 |
| group theory & symmetry | GT | 28 |
| dynamical systems & chaos | DY | 31 |
| signal processing | SP | 27 |
| physics: mechanics | PM | 26 |
| physics: thermodynamics & phase transitions | PT | 27 |
| physics: fluids | PF | 22 |
| physics: optics | PO | 22 |
| physics: quantum-inspired | PQ | 24 |
| chemistry | CH | 31 |
| biology / morphogenesis / development | BI | 30 |
| ecology & evolution | EC | 30 |
| graph / network theory | GN | 25 |
| cellular automata | CL | 23 |
| information theory | IT | 21 |
| control theory | CT | 23 |
| game theory | GM | 22 |
| logic & type theory | LT | 22 |
| color science & visual design | CV | 25 |
| music & rhythm | MU | 26 |
| typography / shape grammar | TY | 22 |
| origami / folding | OR | 23 |
| materials science | MA | 23 |
| organic / bodily | OB | 108 |
| neuroscience | NE | 15 |
| probability & statistics | ST | 15 |
| astronomy & cosmology | AS | 12 |
| geology & earth science | GE | 12 |
| computer graphics & animation | CG | 16 |
| cryptography | CR | 10 |
| **Total** | | **929** |

## 6. Wildest 50 combinations

Each is a chain of operators (applied left to right) with a predicted look. The core-word column is the sum of macro lengths, so the chain's instruction-word cost. All are untested predictions.

| # | Chain | Predicted result | Core words |
|---|---|---|---|
| 1 | QF003 Mean Reversion > TG001 Mobius Twist Glue > ML002 Dropout | Body is pulled back to a one-sided ribbon shape while random patches blink out and return; expect a breathing ghost-ribbon. | 6 |
| 2 | TG007 Tesseract Rotation > TG010 Sphere Eversion > OB030 Pulse Throb | A hypercube-like body that turns inside out on each beat. | 6 |
| 3 | OB014 Engulf Wrap > OB090 Digest Metabolise > OB015 Expel Retch | Eats a small neighbour, digests it for energy, then spits the leftovers. | 9 |
| 4 | OB032 Swarm Flock > OB097 Mill Vortex Ring > OB003 Phase Flicker | A flock that closes into a spinning ring whose members blink in and out of solidity. | 11 |
| 5 | OB001 Phase Through Contact > OB014 Engulf Wrap > OB002 Solidify Lock | Ghosts into a neighbour, then solidifies inside it: a parasite-like entry. | 7 |
| 6 | DY024 Reaction Diffusion Spots > OB023 Bud Offshoot > OB024 Pinch Off | Skin spots swell into buds that pinch off as small free creatures. | 8 |
| 7 | DY026 Synchronisation Kuramoto > OB030 Pulse Throb > OB101 Peristaltic Squeeze | Pulsing ring that locks to one beat and squeezes contents around itself. | 7 |
| 8 | OB012 Hook Grapple > OB048 Tentacle Whip > OB077 Throw Fling | Snags something, whips, and flings it away. | 9 |
| 9 | TG002 Klein Bottle Fusion > OB013 Hug Embrace | A body that passes through its own wall and hugs its own inside. | 7 |
| 10 | QF022 Flash Crash > OB005 Rematerialise Coalesce | A sudden collapse into dust followed by a partial slow rebuild. | 6 |
| 11 | QF028 Margin Call > OB089 Autotomy Drop Limb > BI010 Regeneration Blastema | In debt, drops its biggest limb as a decoy, then regrows it. | 9 |
| 12 | BI019 Heartbeat Pacemaker > OB108 Metachronal Ripple > OB019 Swim Undulate | A heartbeat drives a phase-lagged wave that propels the body. | 7 |
| 13 | PT013 Boiling Vaporise > PT014 Condensation Droplet > PF008 Droplet Coalesce | Mini water cycle: body boils off, condenses, and drops merge back. | 8 |
| 14 | DY005 Strange Attractor Orbit > CV001 Hue Rotate > CV013 Afterimage Complement Fade | A chaotic light-painter whose hue follows its orbit and leaves complementary ghosts. | 6 |
| 15 | OR011 Miura Ori Compress > OB008 Explode Burst > OR017 Origami Refold | Folds to a tiny packet, bursts, and refolds itself. | 8 |
| 16 | QF029 Short Squeeze > OB099 Stampede Panic > OB097 Mill Vortex Ring | Repelled crowd is yanked back, panics, then circles. | 11 |
| 17 | GT003 Symmetry Break > GT027 Chirality Handedness > OB027 Coil Spiral Up | A symmetric blob picks a handedness and winds into a spiral. | 7 |
| 18 | CL009 Lenia Continuous Blob > OB003 Phase Flicker > BI012 Cell Fusion | Smooth gliding blobs that flicker and fuse when they overlap. | 7 |
| 19 | QF015 Gamma Squeeze > OB009 Implode Collapse > AS010 Supernova Core Bounce | Runaway attraction collapses and rebounds with a blast. | 9 |
| 20 | TG016 Knot Tie > OB086 Tangle Snarl > OB085 Unzip Open | A knotted body that snags on others, then opens along a seam. | 8 |
| 21 | TG019 Hopf Fibration Link > TG003 Torus Wrap > SP019 Doppler Shift | Linked rings on a wrapped world whose rhythms shift with relative motion. | 5 |
| 22 | DY017 Self-Organised Criticality Sandpile > OB008 Explode Burst > OB095 Huddle Pack | Slow loading, sudden avalanche, survivors huddle. | 9 |
| 23 | ML002 Dropout > BI010 Regeneration Blastema > EC030 Novelty Search Bonus | Random parts die, regrow differently, and difference is rewarded. | 7 |
| 24 | AS006 Event Horizon Trap > AS005 Accretion Disc Spiral > AS007 Hawking Evaporate | A creature that captures neighbours, spirals them in, and slowly leaks away. | 8 |
| 25 | DY027 Chimera State > OB102 Ciliate Row Beat | Half the cilia lock in step and half stay chaotic. | 5 |
| 26 | DY022 Hysteresis Loop > OB064 Curl Up Ball > OB063 Bloom Unfurl | Curls at one threshold and opens at a different, higher one. | 8 |
| 27 | OB029 Wriggle > OB084 Zip Seam Close > OB033 Fuse Flesh | Two writhing strands zip together into one cable. | 9 |
| 28 | DY028 Stochastic Resonance > PQ004 Tunnelling Leak > OB001 Phase Through Contact | With just the right noise, it slips through walls it should stop on. | 7 |
| 29 | PQ003 Entanglement Link > OB013 Hug Embrace > PQ014 Teleport Handoff | Two hugging partners whose state hops between them. | 9 |
| 30 | PF007 Plateau-Rayleigh Pinch > PF009 Droplet Fission > OB025 Latch On | A thread breaks into beads which each cling to the nearest surface. | 7 |
| 31 | DY016 Edge of Chaos Tune > CL021 Glider Emission > OB100 Aggregate Clump | Self-tuned critical regime emits gliders that clump on contact. | 7 |
| 32 | TG010 Sphere Eversion > OB014 Engulf Wrap | Swallows by turning inside out around the prey. | 6 |
| 33 | OB010 Slide Glide > OB011 Slip Lose Grip > OB012 Hook Grapple | Skates, loses grip on slick ground, and catches itself with a hook. | 10 |
| 34 | OB006 Evaporate Wisp > SP018 Beamforming Aim > OB007 Condense Gather | Vapour beam shot at a target where it condenses. | 9 |
| 35 | BI021 Metamorphosis Pupa > BI022 Moulting Ecdysis > OB063 Bloom Unfurl | Dissolves, reorganises, sheds a husk and opens into a new form. | 9 |
| 36 | OR020 Fractal Fold Recursion > OB017 Spike Extrude > OB018 Spike Retract | Fold-in-fold body that bristles and relaxes. | 6 |
| 37 | PT007 Negentropy Pump > PT006 Entropy Dispersal | Costly order that keeps being eaten by diffusion: a living standing pattern. | 5 |
| 38 | EC008 Parasitic Drain > OB025 Latch On > EC009 Symbiogenesis Merge | Starts as a parasite, clings, and ends fused with its host. | 6 |
| 39 | PQ010 Quantum Walk Spread > PQ001 Superposition Blur > PQ002 Collapse Measure | Ambiguous double-image walker that snaps to one when sensed. | 7 |
| 40 | TG029 Hyperbolic Ruffle > OB062 Wither Shrivel > OB061 Sprout Tendril | Frilled edge withers back and sends tendrils out. | 9 |
| 41 | EC022 Red Queen Arms Race > EC001 Predator Chase > EC024 Camouflage Match | Chaser and prey escalate mutation, chase and disguise. | 9 |
| 42 | TG022 Voronoi Partition > BI011 Cell Division Mitosis > BI024 Compartment Boundary | Territories subdivide into walled compartments. | 8 |
| 43 | GT016 Rubik Twist Layer > CR001 Hash Avalanche Scramble > GT012 Permutation Shuffle | A twisting-slice body that scrambles itself into a new arrangement. | 5 |
| 44 | DY007 Henon Fold Map > DY009 Baker's Map Knead > DY008 Arnold Cat Map | Dough-like body that mixes, then reappears after a full cycle. | 8 |
| 45 | PO021 Gravitational Lens Ring > PO011 Mirror Corridor Infinite > PO010 Chromatic Aberration | Warped rings of infinite colour-fringed reflections. | 7 |
| 46 | AS003 Tidal Stretch Spaghettify > AS004 Roche Limit Break-up > OB005 Rematerialise Coalesce | Stretched and torn into a ring, then pulled back into one. | 8 |
| 47 | OB087 Weave Braid > TG016 Knot Tie > TG017 Knot Untie | A loom body that braids, knots and unpicks. | 8 |
| 48 | GM003 Tit for Tat Mirror > OB013 Hug Embrace > OB073 Shove Push | Reciprocal contact: hugs back if hugged, shoves if shoved. | 10 |
| 49 | MU007 Accelerando Ramp > OB030 Pulse Throb > OB068 Convulse Spasm | Rising heartbeat that tips into seizure-like shaking. | 7 |
| 50 | PF018 Cavitation Collapse > OB021 Jet Propel > OB019 Swim Undulate | A collapsing bubble kicks it forward into a swim. | 9 |

## 7. Operators by domain

Columns: id, name, effect on a creature, decomposition into core verbs, cost (L/M/H), int8/ternary fit (Y yes, A approx, N no), effect type (S simulation state, SA state+appearance, V visual-only). Source concept, parameters with ranges, inverse and composability notes are in OPERATORS.csv.

### quant finance (QF, 32)

Drift, volatility and risk-sizing concepts become motion statistics, energy-budget limits and exchange rules between neighbours.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| QF001 | Drift | Centre of mass slides at a steady velocity along its heading | DRIVE | L | Y | S |
| QF002 | Volatility Pulse | Random jitter in motion swells and shrinks on a slow cycle | NOISE + OSC | L | A | S |
| QF003 | Mean Reversion | Each segment is pulled back toward its genome rest shape at rate theta | FEEDBACK + DAMP | L | Y | S |
| QF004 | Momentum | Current velocity is amplified in proportion to its recent sign | FEEDBACK + DRIVE | L | Y | S |
| QF005 | Jump Diffusion | Rare sudden hops added to smooth motion | NOISE + TRANSLATE + THRESH | L | Y | S |
| QF006 | Stochastic Clock | Local time rate fluctuates randomly between fast and slow bouts | NOISE + OSC + FEEDBACK | M | A | S |
| QF007 | Hedge | A limb counter-moves another so net momentum stays zero | REFLECT + DRIVE | M | Y | S |
| QF008 | Leverage | Scales the effect of the next verb by k at the price of an energy debt | SCALE + ACCUM | M | Y | S |
| QF009 | Arbitrage | Moves energy between two neighbours until equal, skimming a fee | EXCHANGE + SENSE | M | Y | S |
| QF010 | Stop Loss | If energy falls under a limit the body retracts and freezes | THRESH + SCALE + DAMP | L | Y | S |
| QF011 | Take Profit | Above a target energy the creature sheds the surplus as spores | THRESH + EMIT | L | Y | S |
| QF012 | Drawdown Shrink | Body scale tracks the fall from its own recent energy peak | ACCUM + SCALE | L | Y | S |
| QF013 | Kelly Sizing | Energy committed per move set by sensed edge over variance | SENSE + SCALE | M | A | S |
| QF014 | Straddle | Grows an opposite pair of limbs so motion in either direction pays | SPLIT + REFLECT | M | Y | S |
| QF015 | Gamma Squeeze | A neighbour's motion toward you accelerates it further | SENSE + FEEDBACK + ATTRACT | M | Y | S |
| QF016 | Covariance Coupling | Two parts share one random-jitter source | COUPLE + NOISE | L | Y | S |
| QF017 | Correlation Breakdown | Under stress every limb locks into one lockstep | THRESH + COUPLE | L | Y | S |
| QF018 | Risk Parity | Each segment is rescaled inversely to its own jitter so all wobble equally | SENSE + SCALE | M | A | S |
| QF019 | Bid-Ask Spread | Body shell splits into inner and outer layers with a gap that widens when crowded | SPLIT + REPEL | M | Y | S |
| QF020 | Order Book Depth | Neighbours sort outward into layers by energy around the creature | RANK + REPEL | M | Y | S |
| QF021 | Market Making | Offers energy to both neighbours and keeps a spread on each exchange | EXCHANGE + ABSORB | M | Y | S |
| QF022 | Flash Crash | Sudden plunge in size and energy, then partial rebound | SCALE + DECAY + DELAY | M | Y | S |
| QF023 | Cointegrated Pair | Two creatures held at a mean separation and snapped back when stretched | ATTRACT + REPEL + FEEDBACK | M | Y | S |
| QF024 | Sharpe Selection | Reproduction odds weighted by energy gain over its variance | RANK + SELECT | M | A | S |
| QF025 | Term Structure | Short-lag parts of the body react fast, long-lag parts slowly, along a slope | DELAY + SCALE | L | Y | S |
| QF026 | Compounding | Growth step proportional to current size | GROW + FEEDBACK | M | A | S |
| QF027 | Discounting | Influence of a gene falls off geometrically with its distance in the genome | DECAY + DELAY | L | Y | S |
| QF028 | Margin Call | When energy debt exceeds limit, the creature is forced to shed its largest part | THRESH + CUT + EMIT | M | Y | S |
| QF029 | Short Squeeze | Repelled creatures are suddenly pulled back in a violent rush | THRESH + REPEL + ATTRACT | M | Y | S |
| QF030 | Dark Pool | Part of the exchange of energy happens invisibly, cloaked from neighbours' sensors | PHASE + EXCHANGE | L | Y | S |
| QF031 | Carry Trade | Draws energy from low-energy neighbours to feed a high-energy region of the body | EXCHANGE + SENSE | M | Y | S |
| QF032 | VaR Cap | Caps the worst-case displacement of any limb to the p-th percentile of recent motion | SENSE + THRESH + SCALE | M | A | S |

### ML / deep learning (ML, 39)

Training-time tricks become creature-internal plasticity: attention as sensing weights, dropout as dormancy, pruning as limb loss.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| ML001 | Attention Focus | Sensing weights sharpen onto the strongest nearby signal | SENSE + SHARPEN + SELECT | M | A | S |
| ML002 | Dropout | Random body parts go dormant each cycle and later return | NOISE + PHASE | L | Y | S |
| ML003 | Residual Skip | A signal bypasses a segment and is added back downstream | BLEND + DELAY | L | Y | S |
| ML004 | Batch Normalisation | All segments rescaled so the mean size is fixed and spread normalised | SENSE + SCALE + TRANSLATE | M | A | S |
| ML005 | Layer Normalisation | Rescales one creature's channels (colour or limbs) to equal norm | SCALE + SMOOTH | M | A | S |
| ML006 | Weight Decay | Every limb length shrinks slowly unless used | DECAY + SCALE | L | Y | S |
| ML007 | Pruning | Weakest connections and limbs are cut away | RANK + CUT | L | Y | S |
| ML008 | Distillation | A weak creature copies the movement signature of a strong one | SENSE + ADAPT + COPY | M | A | S |
| ML009 | Learning-Rate Anneal | Parameter plasticity falls with age on a cosine schedule | DECAY + ADAPT | L | Y | S |
| ML010 | Momentum Optimiser | Adaptation steps carry over some of the previous step | ADAPT + FEEDBACK | L | Y | S |
| ML011 | Gradient Ascent | Creature climbs the local energy gradient | SENSE + DRIVE | L | Y | S |
| ML012 | Gradient Descent | Creature descends the local gradient of a cost field | SENSE + DRIVE | L | Y | S |
| ML013 | Gradient Clipping | Limits the maximum single-step move or growth | THRESH + SCALE | L | Y | S |
| ML014 | Nonlinearity ReLU | Only positive responses pass, negative ones are zeroed | THRESH | L | Y | S |
| ML015 | Soft Saturation | Response compresses smoothly toward a ceiling | QUANT + SMOOTH | L | A | S |
| ML016 | Convolution Kernel | Each cell blends its neighbours with a learnt kernel | SMOOTH + SENSE | M | Y | S |
| ML017 | Deconvolution | Spreads a point signal back out into a patch | SHARPEN + SENSE | M | Y | S |
| ML018 | Max Pooling | Local patch collapses to its strongest cell | COMPRESS + RANK | L | Y | S |
| ML019 | Upsample | A coarse body grid is expanded to finer resolution | SCALE + BLEND | L | Y | S |
| ML020 | Embedding Lookup | A creature's tag selects a stored body-parameter vector | SELECT + COPY | L | Y | S |
| ML021 | Positional Encoding | Each segment receives a phase offset by its index | OSC + ACCUM | L | Y | S |
| ML022 | Latent Interpolation | Body morphs smoothly between two stored genomes | BLEND | L | Y | S |
| ML023 | Mixture of Experts Gate | A gate selects which of several sub-programs runs this tick | SELECT + RANK | L | Y | S |
| ML024 | Contrastive Push-Pull | Similar neighbours attract, dissimilar repel | ATTRACT + REPEL + SENSE | M | Y | S |
| ML025 | Reward Shaping | A bonus term is added to a creature's fitness for intermediate behaviours | ACCUM + ADAPT | L | Y | S |
| ML026 | Exploration Noise | Occasional random move instead of the best-known one | NOISE + SELECT | L | Y | S |
| ML027 | Experience Replay | Past movement sequences are replayed from a buffer into the controller | DELAY + COPY | M | Y | S |
| ML028 | Target Network Lag | A slow-moving copy of the controller's parameters used as a reference | DELAY + SMOOTH | L | Y | S |
| ML029 | Adversarial Perturbation | A small carefully chosen nudge flips a neighbour's decision | SENSE + DRIVE + THRESH | M | Y | S |
| ML030 | Mode Collapse | Population drifts toward a single body form | COMPRESS + SELECT | L | Y | S |
| ML031 | Diffusion Denoise | Noisy body outline is iteratively cleaned toward a learnt shape | SMOOTH + SENSE + ADAPT | H | N | S |
| ML032 | Noise Injection | Body outline is progressively dissolved into noise | NOISE + BLEND | L | Y | S |
| ML033 | Sparse Coding | Only the top-k channels stay active, the rest are silenced | RANK + THRESH | L | Y | S |
| ML034 | Autoencoder Bottleneck | Body is squeezed to a thin code and rebuilt from it | COMPRESS + GROW | M | A | S |
| ML035 | Hebbian Strengthening | A link between two co-active parts gets stronger | SENSE + ADAPT + COUPLE | L | Y | S |
| ML036 | Synaptic Regrowth | Cut links grow back toward active partners | GROW + SENSE | M | Y | S |
| ML037 | Catastrophic Forgetting | Learning a new behaviour erases a fraction of the old gene state | ADAPT + SCRAMBLE | L | Y | S |
| ML038 | Recurrent Memory Gate | A gate decides how much of the previous state to keep | DELAY + SELECT + BLEND | L | Y | S |
| ML039 | Beam Search | Creature explores k parallel plans and keeps the best | COPY + RANK + CUT | M | Y | S |

### data structures & algorithms (DS, 29)

Classic data-structure moves become ways bodies and groups arrange themselves: sorting into piles, linking into chains, rotating like trees.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| DS001 | Binary Search Bisect | Creature homes in on a target by repeatedly halving its step toward it | SENSE + SELECT + TRANSLATE | L | Y | S |
| DS002 | Heapify | Neighbours arrange into a pile with the highest energy at the core | RANK + ATTRACT | M | Y | S |
| DS003 | Sift Down | A weak core member sinks outward past stronger ones | RANK + REPEL | M | Y | S |
| DS004 | Quicksort Partition | Neighbours split into two sides of a pivot by energy | RANK + SPLIT | M | Y | S |
| DS005 | Merge Sort Weave | Two lines of creatures interleave in order | RANK + MERGE | M | Y | S |
| DS006 | Union Find Join | Touching groups are joined under one root and share an identity tag | MERGE + SENSE | L | Y | S |
| DS007 | Path Compression | Chain of links is shortened so everyone connects directly to the hub | CUT + GROW + COMPRESS | M | Y | S |
| DS008 | Tree Rotation | A branching body pivots so the heavier subtree moves up | ROTATE + SELECT | L | Y | S |
| DS009 | Trie Branching | Body grows a branch per input symbol, sharing common stems | GROW + SPLIT + SELECT | M | Y | S |
| DS010 | Hash Scatter | Items or spores land at pseudo-random but repeatable places | SCRAMBLE + TRANSLATE | L | Y | S |
| DS011 | Hash Collision Chain | When two bodies hit the same cell they link into a chain | SENSE + ADHERE | L | Y | S |
| DS012 | Bloom Filter Haze | A cloud marks where something may have been, with false positives | EMIT + SCRAMBLE + SMOOTH | M | A | S |
| DS013 | Skip List Express | Long fast links added on top of short ones for rapid signal travel | GROW + DELAY | M | Y | S |
| DS014 | Ring Buffer Wrap | Memory of the last n states overwrites oldest in a loop | DELAY + GLUE | L | Y | S |
| DS015 | Stack Push Pop | Body stores trailing segments and pops them back in reverse | FOLD + ACCUM | L | Y | S |
| DS016 | Queue Dequeue | Signals leave in the order they arrived | DELAY + RANK | L | Y | S |
| DS017 | Dynamic Array Doubling | Capacity of the body doubles when full, copying contents over | SCALE + COPY | M | Y | S |
| DS018 | Dynamic Programming Memo | Past decisions are cached to avoid repeating costly moves | DELAY + COPY | L | Y | S |
| DS019 | Greedy Choice | Always steps to the neighbouring cell with the best value | SENSE + SELECT + TRANSLATE | L | Y | S |
| DS020 | Backtrack | Creature reverts its last moves when a dead end is sensed | DELAY + SELECT + TRANSLATE | M | Y | S |
| DS021 | Divide and Conquer Halving | Body recursively splits into halves down to a base size | SPLIT + SCALE | M | Y | S |
| DS022 | Memory Garbage Collect | Parts not connected to the core are shed and recycled | SENSE + CUT + ABSORB | M | Y | S |
| DS023 | Pointer Chase | A signal hops along a chain of links in sequence | SENSE + TRANSLATE | L | Y | S |
| DS024 | Cache Locality Clumping | Related parts migrate to sit adjacent | ATTRACT + RANK | L | Y | S |
| DS025 | Radix Sort Buckets | Neighbours drop into bins by one bit at a time | SCRAMBLE + RANK + SPLIT | M | Y | S |
| DS026 | Dijkstra Wavefront | A signal wave spreads and the creature follows its first arrival | SENSE + CA + TRANSLATE | M | Y | S |
| DS027 | Interval Tree Overlap | Parts whose extents overlap trigger interaction | SENSE + SELECT | L | Y | S |
| DS028 | Segment Tree Reduce | Body summarises a stretch of segments into one node | ACCUM + COMPRESS | L | Y | S |
| DS029 | Binary Counter Carry | A rippling carry wave runs through segments like an odometer | ACCUM + CA | L | Y | S |

### linear algebra (LA, 29)

Linear maps give clean geometric moves: rotate, shear, reflect, collapse rank, excite one eigenmode.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| LA001 | Eigen Mode Shape | Body vibrates in a pure standing-wave mode | OSC + SYMMETRIZE | M | A | S |
| LA002 | Principal Axis Align | Body rotates so its long axis follows its direction of greatest spread | ROTATE + SENSE | M | A | S |
| LA003 | SVD Low Rank | Body detail is cut to its k strongest modes | COMPRESS + SMOOTH | M | N | S |
| LA004 | Rotation Matrix | Rigid rotation of the body about an axis | ROTATE | L | Y | S |
| LA005 | Shear Matrix | Layers slide sideways in proportion to height | SHEAR | L | Y | S |
| LA006 | Reflection Matrix | Mirror flip through a plane | REFLECT | L | Y | S |
| LA007 | Matrix Exponential Flow | Body follows a continuous linear flow, spiralling or stretching | ROTATE + SCALE + OSC | M | N | S |
| LA008 | Kronecker Tiling | A small body pattern is tiled with another pattern as the block | COPY + SYMMETRIZE | M | Y | S |
| LA009 | Orthogonalise | Limb directions are forced perpendicular in turn | ROTATE + SENSE | M | A | S |
| LA010 | Determinant Collapse | Body is flattened to a lower dimension and loses volume | SCALE | L | Y | S |
| LA011 | Rank Inflation | A flat body regains thickness along a new axis | GROW | L | Y | S |
| LA012 | Null Space Slide | Motion along an invisible direction that costs no energy | TRANSLATE + PHASE | L | Y | S |
| LA013 | Power Iteration | Repeated application amplifies the strongest mode until it dominates | FEEDBACK + SCALE | L | A | S |
| LA014 | Jacobi Rotation | Successive small rotations align the body to its axes | ROTATE + SENSE | M | A | S |
| LA015 | Cholesky Shell | Body is built layer by layer, each depending on the previous | GROW + SENSE | M | A | S |
| LA016 | Pseudoinverse Reach | A limb moves to the closest reachable point to an unreachable target | SENSE + TRANSLATE | M | A | S |
| LA017 | Condition Number Stretch | Body is stretched anisotropically by a ratio kappa | SCALE | L | Y | S |
| LA018 | Cross Product Torque | Force applied off-axis causes a spin about the perpendicular | DRIVE + ROTATE | L | Y | S |
| LA019 | Dot Product Alignment | Response strength is proportional to how aligned neighbour direction is | SENSE + ALIGN | L | Y | S |
| LA020 | Quaternion Slerp | Smooth rotation between two orientations at constant angular speed | ROTATE + BLEND | M | A | S |
| LA021 | Gimbal Lock | Two rotation axes align and one axis of freedom is lost | ROTATE + THRESH | L | Y | S |
| LA022 | Toeplitz Shift Chain | Each segment copies its neighbour's state with a fixed lag | COPY + DELAY | L | Y | S |
| LA023 | Circulant Wrap | Ring-shaped body where each segment mixes with the same-offset neighbours | SMOOTH + GLUE | L | Y | S |
| LA024 | Hadamard Mix | Channels are butterfly-mixed with sum and difference | SYMMETRIZE + SCRAMBLE | L | Y | S |
| LA025 | Sparse Matrix Skip | Dormant links consume no energy and are skipped | SELECT + PHASE | L | Y | S |
| LA026 | Schur Triangularise | Dependencies are re-ordered so each segment depends only on earlier ones | RANK + SHEAR | M | A | S |
| LA027 | Trace Sum | Collapses the body state into a single scalar for the controller | ACCUM + COMPRESS | L | Y | S |
| LA028 | Matrix Commutator | Applying two body ops in both orders and keeping the difference as a signal | DELAY + REFLECT | M | A | S |
| LA029 | Lie Bracket Wobble | Small alternating moves in two directions cause a net third-direction drift | OSC + TRANSLATE + ROTATE | L | A | S |

### calculus / analysis (AN, 25)

Derivatives, integrals and fixed-point ideas become edge-finding, smearing, diffusion and settling.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| AN001 | Derivative Edge | Body edges glow where the state changes fastest | SHARPEN + COLOR | L | Y | V |
| AN002 | Integral Smear | State is averaged over a trailing window | ACCUM + SMOOTH | L | Y | S |
| AN003 | Second Derivative Curvature | Body bends in proportion to the local second difference of its profile | BEND + SHARPEN | L | Y | S |
| AN004 | Laplacian Diffusion | Surface values relax toward the mean of their neighbours | SMOOTH + CA | L | Y | S |
| AN005 | Anti-Diffusion Sharpen | Contrast is sharpened by running diffusion in reverse, clipped for stability | SHARPEN + THRESH | M | A | S |
| AN006 | Divergence Source | Matter streams out of the creature like a source | EMIT + REPEL | M | Y | S |
| AN007 | Divergence Sink | Draws matter inward like a drain | ABSORB + ATTRACT | M | Y | S |
| AN008 | Curl Swirl | Neighbouring flow is curled into a vortex around the creature | SENSE + ROTATE + DRIVE | M | Y | S |
| AN009 | Taylor Truncation | Response is a fixed low-order polynomial of the stimulus | ACCUM + QUANT | L | Y | S |
| AN010 | Fourier Series Sum | Body outline is the sum of a few harmonic ripples | OSC + ACCUM | M | A | S |
| AN011 | Newton Step | Creature moves by f over f-prime to the nearest zero of a field | SENSE + DRIVE + SCALE | M | A | S |
| AN012 | Lipschitz Limit | Caps how quickly any parameter may change per tick | THRESH + DAMP | L | Y | S |
| AN013 | Mean Value Pin | Samples moment where local slope equals the window mean and uses it as a trigger | SENSE + SELECT | M | A | S |
| AN014 | Contraction Mapping | Repeated application shrinks the body onto a unique stable shape | SCALE + FEEDBACK | L | Y | S |
| AN015 | Weierstrass Roughening | Adds ripples at every scale so the outline is rough at all zoom levels | OSC + ACCUM + NOISE | M | A | S |
| AN016 | Dirac Impulse | A single-tick burst of intensity | EMIT + THRESH | L | Y | S |
| AN017 | Heaviside Step | Parameter switches from 0 to a level at a given time | THRESH | L | Y | S |
| AN018 | Green's Function Kernel | Every point stimulus leaves a characteristic spread-out footprint | SENSE + SMOOTH + DELAY | M | A | S |
| AN019 | Calculus of Variations Path | Creature picks the trajectory of least accumulated cost | SENSE + ACCUM + SELECT | M | A | S |
| AN020 | Stokes Boundary Flux | Total activity at the rim is tied to the total swirl inside | ACCUM + SENSE | L | A | S |
| AN021 | Lebesgue Dust | Body keeps only a Cantor-like dust of its parts, vanishing in measure but not in count | CUT + PHASE + SPLIT | M | Y | S |
| AN022 | Limit Approach | Creature gets arbitrarily close to a target but never reaches it (asymptote) | SENSE + DRIVE + DAMP | L | Y | S |
| AN023 | Singular Blow-up | Growth accelerates and diverges toward a finite time, clamped by saturation | GROW + FEEDBACK + THRESH | M | Y | S |
| AN024 | Jacobian Deform | Each patch is locally stretched according to a field's derivative | SCALE + SHEAR + SENSE | M | A | S |
| AN025 | Hessian Saddle | Creature is attracted along one axis and repelled along another around a saddle | SENSE + ATTRACT + REPEL | L | Y | S |

### topology & geometry (TG, 34)

Gluing, twisting, knots, 4D rotation and surface curvature: the 'inside out, Möbius, tesseract' family.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| TG001 | Mobius Twist Glue | Ends of a strip are joined with a half turn so surface has one side | GLUE + TWIST | M | Y | S |
| TG002 | Klein Bottle Fusion | A tube passes through its own wall (in 4D) and rejoins its inside | GLUE + PROJECT4 + INVERT | H | N | S |
| TG003 | Torus Wrap | Body edges are wrapped so leaving one side re-enters from the opposite | GLUE | L | Y | S |
| TG004 | Cylinder Roll | Flat body rolls up into a tube | BEND + GLUE | L | Y | S |
| TG005 | Plane Unroll | Tube is cut and flattened to a sheet | CUT + BEND | L | Y | S |
| TG006 | Real Projective Plane Cap | Surface points opposite each other are identified so crossing one pole arrives at the other | GLUE + REFLECT | M | A | S |
| TG007 | Tesseract Rotation | Body rotates through the fourth axis, appearing to turn inside out | PROJECT4 | H | A | S |
| TG008 | Hypercube Unfold | Eight cubes unfolded around a core and refolded | FOLD + PROJECT4 | H | A | S |
| TG009 | Stereographic Pole | Body is mapped to a plane with the pole sent to infinity, stretching hugely near it | INVERT + PROJECT4 | M | A | S |
| TG010 | Sphere Eversion | Body turns fully inside out with smooth bends, no sharp creases | INVERT + BEND + TWIST | H | N | S |
| TG011 | Inversion in a Sphere | Everything inside the sphere goes outside and vice versa | INVERT | M | A | S |
| TG012 | Homeomorphic Squish | Body is stretched or squashed without cutting or gluing | SCALE + BEND | L | Y | S |
| TG013 | Handle Attach | A bridge is grown between two points making a hole | GROW + GLUE | M | Y | S |
| TG014 | Handle Collapse | A loop is pinched through and closed up | CUT + MERGE | M | Y | S |
| TG015 | Surgery Cut Glue | Remove a patch and glue the boundary to another | CUT + GLUE | M | Y | S |
| TG016 | Knot Tie | A long body crosses over itself in a tied loop | FOLD + GLUE + TWIST | M | Y | S |
| TG017 | Knot Untie | Crossings are simplified until the loop is open again | TWIST + FOLD | M | Y | S |
| TG018 | Torus Knot Winding | Body winds p times around and q times through a torus | GLUE + TWIST + ROTATE | M | A | S |
| TG019 | Hopf Fibration Link | Body is made of linked rings, each passing through every other | PROJECT4 + GLUE | H | N | S |
| TG020 | Linking Number Chain | Two rings thread through each other and stay interlocked | GLUE + ADHERE | M | Y | S |
| TG021 | Convex Hull Shrink-Wrap | A skin snaps tight around the outermost parts | ENCLOSE + SENSE | M | A | S |
| TG022 | Voronoi Partition | Space is carved into territories nearest each creature | SENSE + SPLIT + REPEL | M | A | S |
| TG023 | Delaunay Mesh | Neighbouring creatures link in a triangle mesh | SENSE + GROW | M | A | S |
| TG024 | Minkowski Sum Inflate | Body is dilated by another shape | SCALE + BLEND | M | A | S |
| TG025 | Offset Curve Shell | Body outline is copied at a fixed offset to form an outer shell | COPY + SCALE | L | Y | S |
| TG026 | Geodesic Walk | Creature moves along great circles of its curved world | TRANSLATE + BEND | M | A | S |
| TG027 | Parallel Transport Drift | Walking a closed loop leaves the body rotated by the enclosed curvature | TRANSLATE + ROTATE + SENSE | M | A | S |
| TG028 | Gauss Curvature Dimple | Creates a bump or saddle where curvature is set | BEND + SHARPEN | L | Y | S |
| TG029 | Hyperbolic Ruffle | Edges grow faster than area, producing frilled ruffles | GROW + BEND + FEEDBACK | M | Y | S |
| TG030 | Fractal Dimension Roughen | Outline roughness is tuned to a target dimension between 1 and 2 | OSC + NOISE | M | A | S |
| TG031 | Penrose Tiling Quasi | Body surface is tiled with a non-repeating tiling | SYMMETRIZE + COPY | M | A | V |
| TG032 | Mobius Strip Walk | A walker returns mirrored after one lap | TRANSLATE + GLUE + REFLECT | L | Y | S |
| TG033 | Hole Punch (Betti) | Punch a hole through a body, raising its first Betti number | CUT + GLUE | L | Y | S |
| TG034 | Hole Fill | Close a hole with material | GROW + MERGE | L | Y | S |

### group theory & symmetry (GT, 28)

Symmetry groups tile, mirror and permute a body, plus the breaking of symmetry.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| GT001 | Cyclic Rotation Group | Body copies placed at n equal angles around an axis | SYMMETRIZE + COPY | L | Y | S |
| GT002 | Dihedral Mirror Ring | n-fold rotation plus mirror lines | SYMMETRIZE + REFLECT | L | Y | S |
| GT003 | Symmetry Break | A symmetric body spontaneously picks a handedness or direction | THRESH + NOISE + SYMMETRIZE | M | Y | S |
| GT004 | Symmetry Restore | An asymmetric body relaxes back into symmetric form | SYMMETRIZE + SMOOTH | L | Y | S |
| GT005 | Wallpaper Group Tile | Body surface pattern repeats by one of 17 wallpaper groups | SYMMETRIZE + COPY | M | Y | V |
| GT006 | Point Group Facets | Facets chosen by point-group symmetry | SYMMETRIZE | L | Y | S |
| GT007 | Coset Shift | Body parts are partitioned into shifted copies of a subpattern | COPY + TRANSLATE | L | Y | S |
| GT008 | Conjugation Relabel | Re-orients a sub-pattern by an outer transformation, same structure | ROTATE + REFLECT | L | Y | S |
| GT009 | Commutator Loop | Four moves in sequence returning not to the start but to a net displacement | TRANSLATE + ROTATE | L | Y | S |
| GT010 | Group Action Orbit | A creature is replicated across the orbit of a seed point | COPY + SYMMETRIZE | M | Y | S |
| GT011 | Stabiliser Pin | Keeps one point fixed while symmetry acts around it | SYMMETRIZE + DAMP | L | Y | S |
| GT012 | Permutation Shuffle | Reorders n parts by a fixed permutation | SCRAMBLE | L | Y | S |
| GT013 | Cycle Decomposition Rotor | Parts rotate in several independent rings | SCRAMBLE + ROTATE | L | Y | S |
| GT014 | Transposition Swap | Two parts exchange places | SCRAMBLE | L | Y | S |
| GT015 | Klein Four Flip | Flip along X, Y or both | REFLECT | L | Y | S |
| GT016 | Rubik Twist Layer | A slice of the body rotates relative to the rest | ROTATE + SHEAR | M | Y | S |
| GT017 | Lie Algebra Generator | Tiny rotation-like step repeated many times to approximate a continuous transform | ROTATE + ACCUM | L | A | S |
| GT018 | SO(3) Tumble | Free three-axis tumbling rotation | ROTATE | M | A | S |
| GT019 | SU(2) Spin Flip | Rotates by 720 degrees to return to identity: double cover | ROTATE + GLUE | M | A | S |
| GT020 | Homomorphic Image | A pattern of one body type is mirrored in a simpler body type | COMPRESS + SYMMETRIZE | L | Y | S |
| GT021 | Quotient Collapse | Identify whole classes of parts as one | MERGE + SYMMETRIZE | L | Y | S |
| GT022 | Direct Product Pair | Independent independent symmetries applied on two axes | SYMMETRIZE + SYMMETRIZE | L | Y | S |
| GT023 | Free Group Word | A genome's moves are reduced by cancelling adjacent inverses | COMPRESS + SELECT | L | Y | S |
| GT024 | Cayley Graph Walk | Creature walks a lattice defined by group generators | TRANSLATE + SYMMETRIZE | M | Y | S |
| GT025 | Burnside Count Dedup | Equivalent forms under symmetry are counted as one in the population | SYMMETRIZE + RANK | L | Y | S |
| GT026 | Noether Conserved Charge | When a body op is symmetric, a conserved quantity is enforced by clamping drift | SYMMETRIZE + ACCUM + DAMP | M | A | S |
| GT027 | Chirality Handedness | Sets a left or right bias in all twists of the body | REFLECT + TWIST | L | Y | S |
| GT028 | Gauge Shift | Re-labels the internal reference by a position-dependent amount without changing the physics | TRANSLATE + SYMMETRIZE | L | Y | S |

### dynamical systems & chaos (DY, 31)

Bifurcations, attractors, chaos maps and oscillator locking supply the unscripted wobble, bursts and tipping points.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| DY001 | Logistic Bifurcation | Behaviour cycle doubles from 1 to 2 to 4 to chaos as growth rate rises | FEEDBACK + THRESH | L | Y | S |
| DY002 | Saddle-Node Tipping | Stable state disappears at a threshold and the creature jumps to another | THRESH + FEEDBACK | L | Y | S |
| DY003 | Hopf Limit Cycle | Steady state starts to oscillate as a parameter passes a threshold | OSC + THRESH | L | Y | S |
| DY004 | Pitchfork Split | Single branch splits into left and right equilibria | SPLIT + THRESH | L | Y | S |
| DY005 | Strange Attractor Orbit | Centre of mass traces a butterfly-shaped never-repeating loop | FEEDBACK + OSC | M | A | S |
| DY006 | Lyapunov Amplify | Tiny differences between two creatures grow each step | FEEDBACK + SCALE | L | Y | S |
| DY007 | Henon Fold Map | Position is stretched and folded each step | FOLD + SHEAR + FEEDBACK | L | Y | S |
| DY008 | Arnold Cat Map | Body is sheared and wrapped, mixing then returning after a cycle | SHEAR + GLUE | L | Y | S |
| DY009 | Baker's Map Knead | Body is stretched in width, halved, and the halves stacked like dough | SCALE + CUT + FOLD | L | Y | S |
| DY010 | Horseshoe Stretch-Fold | A stretch and U-bend repeatedly creates layered strands | SCALE + BEND + FOLD | L | Y | S |
| DY011 | Intermittency Burst | Long calm with sudden chaotic bursts | NOISE + THRESH | L | Y | S |
| DY012 | Crisis Merge | Chaotic range abruptly expands when the parameter crosses a crisis point | THRESH + SCALE | L | Y | S |
| DY013 | Limit Torus Quasi-Periodic | Two oscillators with irrational ratio never repeat | OSC + OSC | L | Y | S |
| DY014 | Phase Locking Arnold Tongue | Own oscillation locks to a rational ratio of an external drive | COUPLE + OSC | L | Y | S |
| DY015 | Coupled Map Lattice | Each cell runs a chaotic map and mixes with its neighbours | CA + FEEDBACK | M | Y | S |
| DY016 | Edge of Chaos Tune | Gain automatically adjusted so activity stays at criticality | SENSE + ADAPT | M | A | S |
| DY017 | Self-Organised Criticality Sandpile | Slow loading triggers power-law cascades of toppling | ACCUM + THRESH + EXCHANGE | M | Y | S |
| DY018 | Fixed Point Attractor Basin | States nearby are pulled to the same stable state | FEEDBACK + DAMP | L | Y | S |
| DY019 | Repeller Push-Off | Creature is pushed away from an unstable point as soon as it gets close | REPEL + FEEDBACK | L | Y | S |
| DY020 | Poincare Section Sample | Only record state when the trajectory crosses a plane | SENSE + THRESH | L | Y | S |
| DY021 | Delay Embedding Echo | Recent states are laid out as a coordinate vector, rebuilding hidden dynamics | DELAY + COPY | M | Y | S |
| DY022 | Hysteresis Loop | Switching on and off happen at different thresholds | THRESH + DELAY | L | Y | S |
| DY023 | Excitable Spike Wave | A stimulus above threshold sends a travelling pulse, then a refractory pause | THRESH + CA + DELAY | M | Y | S |
| DY024 | Reaction Diffusion Spots | Surface self-organises into spots or stripes | CA + SMOOTH + SHARPEN | M | A | S |
| DY025 | Spiral Wave Core | A rotating arm of activity circles a core | CA + ROTATE | M | Y | S |
| DY026 | Synchronisation Kuramoto | Ring of oscillators gradually lock to a common beat | COUPLE + OSC | M | A | S |
| DY027 | Chimera State | Part of the body synchronises while the rest stays incoherent | COUPLE + NOISE | M | A | S |
| DY028 | Stochastic Resonance | Optimum noise lifts a sub-threshold signal over the threshold | NOISE + THRESH | L | Y | S |
| DY029 | Multistable Switch | Creature flips between stable modes under kicks | THRESH + SELECT | L | Y | S |
| DY030 | Ergodic Wander | Random walk eventually visiting all regions evenly | NOISE + TRANSLATE | L | Y | S |
| DY031 | Ghost Attractor Slowdown | Behaviour lingers near a former stable state before moving on | DAMP + THRESH | L | Y | S |

### signal processing (SP, 27)

Filters, transforms and modulation shape rhythm, echo, smoothing and aliasing in motion and signals.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| SP001 | Fourier Decompose | Splits a movement into component frequencies it can edit separately | OSC + SENSE | M | A | S |
| SP002 | Inverse Fourier | Rebuilds a movement from edited harmonics | OSC + ACCUM | M | A | S |
| SP003 | Low-Pass Smooth | Jerky motion is smoothed into slow curves | SMOOTH | L | Y | S |
| SP004 | High-Pass Twitch | Only fast changes survive; slow drift is cancelled | SHARPEN | L | Y | S |
| SP005 | Band-Pass Resonance | Responds only to stimuli within a frequency band | SMOOTH + SHARPEN | L | Y | S |
| SP006 | Notch Filter | Ignores a specific rhythm such as a predator's pulse | SHARPEN + SELECT | L | Y | S |
| SP007 | Comb Filter | Feedback delay yields periodic echo spacing | DELAY + BLEND | L | Y | S |
| SP008 | Aliasing Fold | Fast motion appears as slower wrong motion when sampled too coarsely | QUANT + OSC | L | Y | S |
| SP009 | Windowing Taper | Ends of a segment fade smoothly to avoid abrupt edges | SMOOTH + PHASE | L | Y | S |
| SP010 | Cross-Correlation Seek | Finds the lag that best aligns a neighbour's pulse with its own | SENSE + DELAY + COUPLE | M | A | S |
| SP011 | Autocorrelation Periodicity | Detects its own rhythm period | DELAY + SENSE | M | A | S |
| SP012 | Hilbert Phase Extract | Computes the instantaneous phase of an oscillation | OSC + SENSE | M | N | S |
| SP013 | Wavelet Zoom | Splits response into scales and positions, a small wave moving over the body | OSC + SMOOTH | M | A | S |
| SP014 | Chirp Sweep | Pulse frequency rises or falls over time | OSC + ACCUM | L | Y | S |
| SP015 | Amplitude Modulation | Fast wiggle whose size is controlled by a slow wave | OSC + SCALE | L | Y | S |
| SP016 | Frequency Modulation | Wiggle speed is controlled by another oscillator | OSC + OSC | L | Y | S |
| SP017 | Phase Vocoder Stretch | Motion is slowed without changing its beat frequency | OSC + DELAY + DECAY | M | N | S |
| SP018 | Beamforming Aim | Many small emitters tune phases so output points in one direction | EMIT + COUPLE + OSC | M | A | S |
| SP019 | Doppler Shift | A neighbour's rhythm speeds up as it approaches and slows when leaving | SENSE + OSC | L | A | S |
| SP020 | Matched Filter Detect | Responds strongly when a known pulse pattern arrives | SENSE + SELECT | L | Y | S |
| SP021 | Kalman Estimate | Blends prediction and noisy measurement to track a target smoothly | FEEDBACK + BLEND + SENSE | M | A | S |
| SP022 | Dithering | Small noise breaks banding and reveals sub-level detail | NOISE + QUANT | L | Y | S |
| SP023 | Decimation Skip | Only every nth tick is processed | QUANT + DELAY | L | Y | S |
| SP024 | Zero Crossing Trigger | Fires an event each time a wave crosses zero | THRESH + OSC | L | Y | S |
| SP025 | Envelope Follower | Slowly follows the outer size of a wiggle | SMOOTH + ACCUM | L | Y | S |
| SP026 | Spectral Whitening | Boosts weak frequencies and cuts strong ones | SHARPEN + SCALE | M | A | S |
| SP027 | Phase Cancellation | Two parts move in antiphase so they cancel out | REFLECT + COUPLE | L | Y | S |

### physics: mechanics (PM, 26)

Forces, torque, collisions, springs, gears and buckling give bodies weight and mechanics.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| PM001 | Spring Restoring Force | Parts oscillate about rest length | FEEDBACK + DRIVE | L | Y | S |
| PM002 | Pendulum Swing | A limb swings with a period set by its length | OSC + ROTATE | L | Y | S |
| PM003 | Torque Spin-Up | Body spins up under an off-centre push | DRIVE + ROTATE | L | Y | S |
| PM004 | Angular Brake | Spin decays | DAMP + ROTATE | L | Y | S |
| PM005 | Angular Momentum Spin-In | Retracting limbs speeds up rotation conserving angular momentum | SCALE + ROTATE | L | Y | S |
| PM006 | Angular Momentum Spin-Out | Extending limbs slows rotation | GROW + ROTATE | L | Y | S |
| PM007 | Elastic Collision Bounce | Bounce off contacts with no loss | SENSE + REFLECT + DRIVE | L | Y | S |
| PM008 | Inelastic Squish | Contact squashes the body and kills some velocity | SENSE + SCALE + DAMP | L | Y | S |
| PM009 | Impulse Kick | Instant velocity change | DRIVE | L | Y | S |
| PM010 | Centripetal Orbit | Creature circles a point at fixed radius | ATTRACT + DRIVE + ROTATE | L | Y | S |
| PM011 | Kepler Ellipse | Creature traces an ellipse around a sink and speeds up near it | ATTRACT + FEEDBACK | M | A | S |
| PM012 | Lever Amplify | A long arm turns small movement at its base into big movement at its tip | SCALE + ROTATE | L | Y | S |
| PM013 | Gear Mesh | Two touching parts rotate oppositely at a ratio | ADHERE + ROTATE + REFLECT | M | Y | S |
| PM014 | Cam Follower | A rotating part pushes another through a pre-set pattern of positions | ROTATE + TRANSLATE + SELECT | L | Y | S |
| PM015 | Ratchet Pawl | Part only advances in one direction, locked against backward motion | ADHERE + THRESH + TRANSLATE | L | Y | S |
| PM016 | Buckling Snap | A compressed rod suddenly bows sideways beyond a critical load | THRESH + BEND | M | Y | S |
| PM017 | Resonance Ringing | Body vibrates violently when driven at its own frequency | OSC + FEEDBACK | M | A | S |
| PM018 | Standing Wave Nodes | Fixed nodal points along the body where nothing moves | OSC + SYMMETRIZE | L | Y | S |
| PM019 | Wave Propagation Ripple | A pulse travels along the body | CA + OSC | M | Y | S |
| PM020 | Tension Cable Pull | Linked parts pull each other along the line between them | ATTRACT + ADHERE | L | Y | S |
| PM021 | Rolling Without Slip | Round body translates only as it rotates | ROTATE + TRANSLATE | L | Y | S |
| PM022 | Friction Static Kinetic | Stuck below a threshold force, sliding with less force above it | THRESH + DAMP | L | Y | S |
| PM023 | Terminal Velocity | Fall speed saturates at a fixed value | DRIVE + DAMP | L | Y | S |
| PM024 | Buoyancy Float | Pushed to the depth where its density matches the medium | SENSE + DRIVE | L | Y | S |
| PM025 | Centre of Mass Balance | Limbs shift so the centre of mass stays over its footing | SENSE + TRANSLATE + FEEDBACK | M | A | S |
| PM026 | Stress Fracture | Part snaps off when strain exceeds a limit | THRESH + CUT | M | Y | S |

### physics: thermodynamics & phase transitions (PT, 27)

Heat flow, entropy, annealing and phase changes: melting, freezing, boiling, nucleation, criticality.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| PT001 | Heat Diffusion Equalise | Energy flows between touching parts until their temperatures match | EXCHANGE + SMOOTH | L | Y | S |
| PT002 | Cooling Law | Body energy relaxes exponentially to ambient | DECAY | L | Y | S |
| PT003 | Heating Pulse | Adds a burst of thermal energy that raises jitter | ABSORB + NOISE | L | Y | S |
| PT004 | Simulated Annealing | Jitter is reduced on a slow schedule so the body settles into a good shape | NOISE + DECAY | M | Y | S |
| PT005 | Flash Heating | Sudden jitter raise to escape a local minimum | NOISE + THRESH | L | Y | S |
| PT006 | Entropy Dispersal | Ordered structure drifts toward disorder at a cost-free rate | NOISE + SMOOTH | L | Y | S |
| PT007 | Negentropy Pump | Spends energy to restore order against dispersal | SENSE + SYMMETRIZE + DECAY | M | A | S |
| PT008 | Boltzmann Acceptance | Bad moves are sometimes accepted, more at higher temperature | NOISE + SELECT | L | A | S |
| PT009 | Maxwell Sorting Demon | A gate only passes fast neighbours, creating a gradient | SENSE + SELECT + REPEL | M | Y | S |
| PT010 | Carnot Engine Cycle | Extracts work from a temperature difference via a four-stage cycle | OSC + EXCHANGE | M | A | S |
| PT011 | Freezing Crystallise | Loose parts lock into a lattice below critical temperature | THRESH + SYMMETRIZE + ADHERE | M | Y | S |
| PT012 | Melting Liquefy | Rigid body loses its structure and flows | THRESH + SMOOTH + PHASE | M | Y | S |
| PT013 | Boiling Vaporise | Surface material leaves as free particles when heat is added | THRESH + EMIT | M | Y | S |
| PT014 | Condensation Droplet | Free particles gather into drops | ABSORB + ATTRACT + MERGE | M | Y | S |
| PT015 | Sublimation Skip | Surface goes directly to vapour without a liquid phase | THRESH + EMIT + DECAY | M | Y | S |
| PT016 | Deposition Frost | Nearby particles freeze directly onto the body as frost | ABSORB + ADHERE + GROW | M | Y | S |
| PT017 | Ising Spin Alignment | Local orientations align into domains | ALIGN + NOISE | M | Y | S |
| PT018 | Percolation Connect | Links open at random until a spanning cluster suddenly appears | THRESH + ADHERE | L | Y | S |
| PT019 | Critical Opalescence | Patterns appear at all sizes and cloud over | NOISE + SMOOTH + SHARPEN | M | A | S |
| PT020 | Spinodal Decomposition | Mixed colours unmix into blobs of each | SMOOTH + SHARPEN + SENSE | M | A | S |
| PT021 | Nucleation Seed | A tiny seed of new phase spreads outward once larger than critical size | THRESH + GROW + CA | M | Y | S |
| PT022 | Supercooling Metastable | Holds an unstable state until a disturbance triggers collapse | THRESH + DELAY | L | Y | S |
| PT023 | Glass Transition Jam | Slows to a halt but keeps a disordered pattern | DAMP + NOISE | L | Y | S |
| PT024 | Specific Heat Buffer | Body resists temperature change in proportion to its mass | SCALE + DAMP | L | Y | S |
| PT025 | Radiative Glow | Hotter parts glow with colour shifting from red to white | COLOR + DECAY | L | Y | V |
| PT026 | Thermal Expansion | Body swells slightly with energy | SCALE | L | Y | S |
| PT027 | Thermal Runaway | Heating accelerates itself until the part fails | FEEDBACK + THRESH + CUT | M | Y | S |

### physics: fluids (PF, 22)

Flow, vortices, surface tension, droplets and instabilities for fluid-like bodies.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| PF001 | Laminar Flow Streaming | Creature and trail align with a smooth ambient current | SENSE + ALIGN + DRIVE | L | Y | S |
| PF002 | Turbulent Eddies | Wake behind it breaks into swirling eddies | NOISE + ROTATE + SENSE | M | A | S |
| PF003 | Vortex Shedding | Alternating vortices peel off its trailing edge | OSC + EMIT + ROTATE | M | A | S |
| PF004 | Viscous Drag | Force opposing motion proportional to velocity | DAMP | L | Y | S |
| PF005 | Surface Tension Round | Body contracts toward a sphere | SMOOTH + SCALE + ATTRACT | M | Y | S |
| PF006 | Capillary Climb | Fluid body climbs along narrow gaps | ADHERE + TRANSLATE | L | Y | S |
| PF007 | Plateau-Rayleigh Pinch | A long thread pinches into beads | OSC + CUT + SPLIT | M | Y | S |
| PF008 | Droplet Coalesce | Touching drops fuse into one with a ripple | SENSE + MERGE + SMOOTH | M | Y | S |
| PF009 | Droplet Fission | Over-stretched drop breaks into two | THRESH + SPLIT | M | Y | S |
| PF010 | Bernoulli Lift | Faster flow on one side generates a push toward it | SENSE + DRIVE | L | A | S |
| PF011 | Venturi Constriction | Flow accelerates through a narrow gap in the body | SCALE + DRIVE | L | Y | S |
| PF012 | Hydraulic Jump | Fast thin flow abruptly turns slow and thick | THRESH + SCALE | M | Y | S |
| PF013 | Shock Wave Front | Sharp advancing front of compression | THRESH + SHARPEN + CA | M | A | S |
| PF014 | Rayleigh-Benard Cells | Regular cells of rising and sinking material | CA + SYMMETRIZE + DRIVE | M | A | S |
| PF015 | Marangoni Flow | Surface material flees toward high tension | SENSE + DRIVE | M | A | S |
| PF016 | Kelvin-Helmholtz Curl | Boundary between two flows rolls up into curls | SHEAR + ROTATE + OSC | M | A | S |
| PF017 | Rayleigh-Taylor Fingers | Dense blobs sink in finger shapes through lighter fluid | SENSE + GROW + DRIVE | M | A | S |
| PF018 | Cavitation Collapse | A hollow bubble collapses violently | THRESH + SCALE + EMIT | M | Y | S |
| PF019 | Bubble Nucleation | Hollow pockets appear and rise | GROW + PHASE + DRIVE | M | Y | S |
| PF020 | Diffusion Gradient Spread | Particles spread from dense to sparse regions | SMOOTH + NOISE | L | Y | S |
| PF021 | Osmotic Swell | Body swells or shrinks with local concentration | ABSORB + SCALE | L | Y | S |
| PF022 | Sedimentation Settle | Dense material falls to the bottom | DRIVE + RANK | L | Y | S |

### physics: optics (PO, 22)

Light bending, interference, scattering and glow; most of these are visual-only.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| PO001 | Refraction Bend | Path or outline bends at an interface of different index | BEND + SENSE | L | A | V |
| PO002 | Total Internal Reflection | Signal bounces back inside when hitting a boundary at a shallow angle | THRESH + REFLECT | L | Y | S |
| PO003 | Diffraction Fringes | Edges produce bands of light and dark | OSC + SMOOTH + COLOR | M | A | V |
| PO004 | Interference Moire | Two grids overlay to produce slow moire bands | OSC + BLEND | L | Y | V |
| PO005 | Dispersion Rainbow | White splits into spectral bands as it bends | BEND + COLOR | M | A | V |
| PO006 | Polarisation Filter | Only features aligned with an axis pass | SELECT + ROTATE | L | Y | V |
| PO007 | Birefringence Double Image | Body appears doubled with two offset images | COPY + TRANSLATE + COLOR | L | Y | V |
| PO008 | Lens Focus | Sensing area is concentrated onto a small spot | SCALE + INVERT | M | A | S |
| PO009 | Lens Diverge | Signals are spread over a wide area | SCALE + REPEL | M | A | S |
| PO010 | Chromatic Aberration | Red and blue channels are offset in opposite directions | COLOR + TRANSLATE | L | Y | V |
| PO011 | Mirror Corridor Infinite | Endless nested copies receding between two mirrors | REFLECT + COPY + SCALE | M | Y | V |
| PO012 | Caustic Network | Bright moving filaments appear below a rippled surface | SENSE + SHARPEN + COLOR | M | A | V |
| PO013 | Fresnel Edge Glow | Edges brighten at the silhouette | COLOR + SENSE | L | Y | V |
| PO014 | Scattering Haze | Body is veiled in blue-shifted haze | SMOOTH + COLOR | L | Y | V |
| PO015 | Absorption Shadow | Deeper parts darken exponentially | DECAY + COLOR | L | Y | V |
| PO016 | Fluorescence Shift | Absorbed colour re-emerges as another colour with some delay | ABSORB + COLOR + DELAY | L | Y | V |
| PO017 | Laser Coherent Lock | Aligned emitters amplify a single beam | COUPLE + EMIT + ALIGN | M | A | S |
| PO018 | Holographic Interference | Image appears to float at depth by phase encoding | OSC + BLEND + PROJECT4 | H | N | V |
| PO019 | Mirage Displacement | Body appears displaced and inverted above a hot surface | BEND + REFLECT | L | A | V |
| PO020 | Pinhole Inversion | Image is flipped both ways through an aperture | REFLECT + SCALE | L | Y | V |
| PO021 | Gravitational Lens Ring | Light from behind a heavy object warps into rings and arcs | INVERT + BEND | M | A | V |
| PO022 | Structural Colour Shimmer | Colour changes with viewing angle | OSC + COLOR | L | Y | V |

### physics: quantum-inspired (PQ, 24)

Quantum-inspired rules simulated classically: superposition as overlapped alternatives, collapse as random choice, entanglement as correlated random draws. Nothing here is real quantum computation.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| PQ001 | Superposition Blur | Body is drawn as two overlapping alternative shapes with weights | BLEND + COPY | M | Y | S |
| PQ002 | Collapse Measure | The overlapped shapes snap to one chosen outcome at random with weights | SELECT + NOISE | L | Y | S |
| PQ003 | Entanglement Link | Two distant creatures' random choices are tied together | COUPLE + NOISE | M | Y | S |
| PQ004 | Tunnelling Leak | Creature occasionally passes through a wall that should stop it | NOISE + THRESH + PHASE | L | Y | S |
| PQ005 | Uncertainty Trade | Sharper position forces noisier velocity and vice versa | SENSE + NOISE | M | A | S |
| PQ006 | Zeno Freeze | Frequent observation prevents change | SENSE + DAMP | L | Y | S |
| PQ007 | Interference Double Slit | Without being observed, a creature's paths interfere into bands | OSC + BLEND + SELECT | M | A | S |
| PQ008 | Spin Flip Pulse | A pulse toggles a binary orientation | REFLECT + OSC | L | Y | S |
| PQ009 | Bell Test Correlation | Pair of outcomes whose correlation exceeds classical bound | COUPLE + SELECT | M | A | S |
| PQ010 | Quantum Walk Spread | Walker's spread grows faster than a random walk | OSC + TRANSLATE + BLEND | M | A | S |
| PQ011 | Grover Amplify | A marked option is made likelier over repeated rounds | FEEDBACK + SELECT | M | A | S |
| PQ012 | Decoherence Fade | Overlapped alternatives lose phase and become a classical mixture | DECAY + NOISE | L | Y | S |
| PQ013 | No-Cloning Move | Copying a creature's state destroys the source | COPY + CUT | L | Y | S |
| PQ014 | Teleport Handoff | A creature's state reappears at its partner and is erased at home | EXCHANGE + COUPLE + CUT | M | Y | S |
| PQ015 | Pauli Exclusion Repel | Two identical creatures refuse to overlap | REPEL + SENSE | L | Y | S |
| PQ016 | Bose Clumping | Identical creatures tend to bunch together | ATTRACT + SENSE | L | Y | S |
| PQ017 | Zero-Point Jitter | Minimum irreducible jitter even at zero energy | NOISE | L | Y | S |
| PQ018 | Virtual Particle Flicker | Tiny pairs appear and annihilate within a few ticks | EMIT + ABSORB + DELAY | M | Y | S |
| PQ019 | Spin-Statistic Swap | Swapping two identical creatures flips a sign flag | SCRAMBLE + REFLECT | L | Y | S |
| PQ020 | Born Rule Weighting | Outcome probabilities are the square of weights | SELECT + SCALE | L | Y | S |
| PQ021 | Weak Measurement Nudge | Sensing disturbs the sensed object by a tiny amount | SENSE + DRIVE | L | Y | S |
| PQ022 | Hilbert Basis Rotation | Rotates which properties are read out, hiding the previous ones | ROTATE + SCRAMBLE | L | A | S |
| PQ023 | Quantum Switch Order | Two ops applied in both orders, outcomes weighted | BLEND + SELECT | M | A | S |
| PQ024 | Squeezed Noise | Reduces jitter in one channel at the cost of another | NOISE + SCALE | M | A | S |

### chemistry (CH, 31)

Bonds, catalysis, polymers, self-assembly, crystals and reaction fronts.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| CH001 | Covalent Bond Share | Two parts share a pooled energy store and move together | ADHERE + EXCHANGE | M | Y | S |
| CH002 | Bond Cleavage | A shared link is cut and its energy released | CUT + EMIT | M | Y | S |
| CH003 | Ionic Attract | Parts of opposite sign pull strongly together, same sign repel | ATTRACT + REPEL + SENSE | L | Y | S |
| CH004 | Hydrogen Bond Hinge | Weak links form at specific angles and break easily, giving a floppy structure | ADHERE + THRESH | L | Y | S |
| CH005 | Van der Waals Cling | Faint attraction at very short range | ATTRACT | L | Y | S |
| CH006 | Catalyst Speedup | Another process in the area runs faster without being consumed | SENSE + SCALE | L | Y | S |
| CH007 | Inhibitor | Nearby processes slow down | SENSE + DAMP | L | Y | S |
| CH008 | Autocatalytic Loop | A process accelerates itself in proportion to its own output | FEEDBACK + EMIT | L | Y | S |
| CH009 | Le Chatelier Shift | Pushed state counter-reacts to restore balance | FEEDBACK + DAMP | L | Y | S |
| CH010 | Equilibrium Constant Balance | Two reversible processes settle at a fixed ratio | FEEDBACK + EXCHANGE | L | Y | S |
| CH011 | Acid Dissolve | Contact slowly eats away at a neighbour | CUT + ABSORB | M | Y | S |
| CH012 | Base Neutralise | Cancels an eating effect on contact | SENSE + CUT | L | Y | S |
| CH013 | Redox Transfer | One part loses and another gains energy in an exchange | EXCHANGE + SENSE | L | Y | S |
| CH014 | Polymerise Chain | Small units snap end to end into long strings | ADHERE + GROW | M | Y | S |
| CH015 | Depolymerise | Long strings break into units | CUT + SPLIT | M | Y | S |
| CH016 | Cross-Link Network | Strings are tied together into a mesh that is stiffer | ADHERE + GROW | M | Y | S |
| CH017 | Self-Assembly Lock | Parts with matching surfaces snap together without direction | SENSE + ADHERE + ALIGN | M | Y | S |
| CH018 | Micelle Cluster | Two-faced creatures form a ball with heads outside tails inside | ATTRACT + REPEL + ENCLOSE | M | Y | S |
| CH019 | Lipid Bilayer Membrane | A thin two-layer skin forms around a space | ENCLOSE + COPY | M | Y | S |
| CH020 | Osmotic Gate Pore | Skin lets only some kinds through | SELECT + EXCHANGE | L | Y | S |
| CH021 | Crystal Lattice Growth | New units snap onto a lattice edge | ADHERE + SYMMETRIZE + GROW | M | Y | S |
| CH022 | Dendritic Growth | Branching pattern grows where particles diffuse in | GROW + NOISE + ADHERE | M | Y | S |
| CH023 | Chirality Racemise | Left-handed form is converted to right-handed | REFLECT + TWIST | L | Y | S |
| CH024 | Isotope Weight Shift | Mass changes dynamic response but not appearance | SCALE + DAMP | L | Y | S |
| CH025 | Radioactive Half-Life | Part vanishes at random with a half-life | DECAY + NOISE + CUT | L | Y | S |
| CH026 | Chemical Gradient Chemotaxis Field | Emit a diffusing marker that others can sense | EMIT + SMOOTH | M | Y | S |
| CH027 | Titration Endpoint | Slowly added input causes a sudden change at the endpoint | ACCUM + THRESH | L | Y | S |
| CH028 | Chromatography Separation | A mixed group stretches out into bands sorted by affinity | DRIVE + RANK + ADHERE | M | Y | S |
| CH029 | Combustion Burn | Part burns bright, heats neighbours and leaves ash | DECAY + EMIT + COLOR | M | Y | SA |
| CH030 | Ash Residue | After burning, a grey inert shell remains | ADHERE + COLOR + DAMP | L | Y | SA |
| CH031 | Fermentation Bubbling | Body slowly releases bubbles and swells | EMIT + GROW | L | Y | S |

### biology / morphogenesis / development (BI, 30)

Embryo-style development: gradients, folding, segmentation, branching, division and regeneration.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| BI001 | Gastrulation Fold-In | A hollow ball invaginates making a two-layer cup | FOLD + INVERT | M | Y | S |
| BI002 | Neural Tube Closure | A flat strip curls and its edges fuse | BEND + GLUE | M | Y | S |
| BI003 | Somite Segmentation | Body divides into repeating segments timed by an oscillator and a moving front | OSC + SPLIT + TRANSLATE | M | Y | S |
| BI004 | Hox Positional Identity | Each segment gets a different shape from its position code | SELECT + GROW | L | Y | S |
| BI005 | Morphogen Gradient | A gradient across the body decides fates at thresholds | EMIT + SMOOTH + THRESH | M | Y | S |
| BI006 | French Flag Thresholds | Body is divided into three zones by two thresholds | THRESH + SELECT | L | Y | S |
| BI007 | Turing Stripes Patterning | Spots or stripes form spontaneously on the skin | CA + SMOOTH + SHARPEN | M | A | S |
| BI008 | Lateral Inhibition | A winning cell stops neighbours from adopting the same fate | SENSE + REPEL + THRESH | L | Y | S |
| BI009 | Apoptosis Programmed Death | Part self-destructs on a signal, carving gaps | THRESH + CUT + ABSORB | M | Y | S |
| BI010 | Regeneration Blastema | Cut limb regrows from a stump | GROW + SENSE | M | Y | S |
| BI011 | Cell Division Mitosis | A cell doubles and splits into two | COPY + SPLIT | M | Y | S |
| BI012 | Cell Fusion | Two cells combine into a larger one | MERGE | M | Y | S |
| BI013 | Differentiation Commit | A flexible part chooses one role and loses the others | SELECT + COMPRESS | L | Y | S |
| BI014 | Dedifferentiation Reset | Specialised part returns to a flexible state | SCRAMBLE + SMOOTH | L | Y | S |
| BI015 | Branching Morphogenesis | Tips branch repeatedly where signal is high | GROW + SPLIT + SENSE | M | Y | S |
| BI016 | Phyllotaxis Spiral | New parts placed at 137.5 degrees from the last | ROTATE + COPY + TRANSLATE | L | Y | S |
| BI017 | L-System Grow | String rewriting rules grow branching body | GROW + SPLIT + SELECT | M | Y | S |
| BI018 | Gastric Peristalsis Wave | Contracting ring travels along the body to move contents | OSC + SCALE + TRANSLATE | M | Y | S |
| BI019 | Heartbeat Pacemaker | Body pulses on its own rhythm | OSC + SCALE | L | Y | S |
| BI020 | Circadian Clock | Slow day-night cycle modulates behaviour and entrains to light | OSC + COUPLE | L | Y | S |
| BI021 | Metamorphosis Pupa | Body dissolves and reorganises into a new form | PHASE + SCRAMBLE + GROW | H | Y | S |
| BI022 | Moulting Ecdysis | Outer shell is discarded, leaving a larger body | CUT + EMIT + SCALE | M | Y | S |
| BI023 | Left-Right Asymmetry Cilia | Spinning cilia set a handedness | ROTATE + SYMMETRIZE + DRIVE | L | Y | S |
| BI024 | Compartment Boundary | Sharp boundary where cells don't mix | ADHERE + REPEL + SELECT | L | Y | S |
| BI025 | Convergent Extension | Cells intercalate so body gets longer and thinner | SCALE + SHEAR | L | Y | S |
| BI026 | Tissue Folding Villi | Fast-growing sheet buckles into folds | GROW + FOLD + THRESH | M | Y | S |
| BI027 | Allometric Scaling | Parts grow with a power law relative to body size | SCALE | L | A | S |
| BI028 | Hormone Broadcast | A diffusing signal modulates all distant parts | EMIT + SMOOTH | L | Y | S |
| BI029 | Epigenetic Silencing | A gene part is muted and the mute state is inherited | PHASE + COPY | L | Y | S |
| BI030 | Genetic Switch Toggle | Two mutually repressing genes give a memory bit | THRESH + FEEDBACK | L | Y | S |

### ecology & evolution (EC, 30)

Predation, symbiosis, selection and genetic operators acting between creatures and on populations.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| EC001 | Predator Chase | Creature pursues a smaller neighbour | SENSE + ATTRACT + DRIVE | M | Y | S |
| EC002 | Prey Flee | Creature bolts away from a predator signature | SENSE + REPEL + DRIVE | M | Y | S |
| EC003 | Lotka-Volterra Boom Bust | Population of two species oscillate out of phase | FEEDBACK + OSC | L | Y | S |
| EC004 | Carrying Capacity Limit | Birth rate falls as density approaches a cap | FEEDBACK + THRESH + DECAY | L | Y | S |
| EC005 | Niche Partition | Creatures shift to underused resource types | SENSE + SELECT + REPEL | M | Y | S |
| EC006 | Competitive Exclusion | The weaker species is suppressed by a stronger one | SENSE + REPEL + DECAY | L | Y | S |
| EC007 | Mutualism Pair | Two creatures exchange energy to both's gain | EXCHANGE + ATTRACT | L | Y | S |
| EC008 | Parasitic Drain | One creature silently siphons energy from another | ADHERE + ABSORB | M | Y | S |
| EC009 | Symbiogenesis Merge | Two creatures merge permanently into a single one with both genomes | ENCLOSE + MERGE | H | Y | S |
| EC010 | Trophic Cascade | Removing a top creature changes all levels below it | SENSE + FEEDBACK + CUT | M | Y | S |
| EC011 | Keystone Dependency | Removing a keystone collapses its neighbours | SENSE + CUT | L | Y | S |
| EC012 | Island Biogeography Founder | Few creatures start a new region with sampled genomes | SELECT + COPY + TRANSLATE | L | Y | S |
| EC013 | Mutation Point Flip | Flips one random bit in the genome | NOISE + SCRAMBLE | L | Y | S |
| EC014 | Crossover Recombination | Genome from two parents is spliced at a cut point | SPLIT + MERGE + SELECT | L | Y | S |
| EC015 | Gene Duplication Copy | A genome segment is copied giving a spare | COPY + NOISE | L | Y | S |
| EC016 | Deletion Prune | Removes a genome segment | CUT | L | Y | S |
| EC017 | Horizontal Gene Transfer | A genome fragment is copied into a neighbour | COPY + EXCHANGE | M | Y | S |
| EC018 | Genetic Drift Random Walk | Neutral variants shift by chance in small populations | NOISE + SELECT | L | Y | S |
| EC019 | Bottleneck Cull | Most individuals die, leaving only a few | CUT + SELECT | L | Y | S |
| EC020 | Sexual Selection Display | Body grows an expensive ornament proportional to health | GROW + COLOR + DECAY | M | Y | SA |
| EC021 | Kin Selection Altruism | Shares energy with neighbours of similar genome | SENSE + EXCHANGE | M | Y | S |
| EC022 | Red Queen Arms Race | Mutation rate rises when a rival's rate rises | SENSE + FEEDBACK + NOISE | M | Y | S |
| EC023 | Convergent Mimicry | Creature adopts the colouration of a successful neighbour | SENSE + COLOR + BLEND | L | Y | V |
| EC024 | Camouflage Match | Skin colour matches the colour sensed behind it | SENSE + COLOR + BLEND | L | Y | V |
| EC025 | Spore Dispersal | Creature releases many tiny offspring that drift | EMIT + COPY + NOISE | M | Y | S |
| EC026 | Dormancy Cryptobiosis | Creature stops all activity and uses almost no energy until woken | PHASE + DAMP + THRESH | L | Y | S |
| EC027 | Succession Pioneer | Early creatures leave a trace that helps later ones | EMIT + SENSE | L | Y | S |
| EC028 | Extinction Event Cull | A large random fraction of species is wiped out | CUT + NOISE | L | Y | S |
| EC029 | Adaptive Radiation Burst | One genome founds many differing lineages quickly | COPY + NOISE + SPLIT | M | Y | S |
| EC030 | Novelty Search Bonus | Fitness favours behaviours unlike any seen before | SENSE + RANK + ADAPT | M | A | S |

### graph / network theory (GN, 25)

Rewiring, hubs, communities, flow and cascades in the web of links between creatures.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| GN001 | Preferential Attachment | New links prefer well-connected nodes | SENSE + ADHERE | L | Y | S |
| GN002 | Small-World Rewire | A few random long links are added to a local ring | CUT + GROW + NOISE | L | Y | S |
| GN003 | Triadic Closure | Two creatures with a common neighbour link up | SENSE + ADHERE | L | Y | S |
| GN004 | Betweenness Hub Bridge | Creature in the middle of paths grows extra links and thickness | SENSE + GROW | M | A | S |
| GN005 | Community Detect Cluster | Group splits into communities by link density | SENSE + SPLIT | M | A | S |
| GN006 | PageRank Flow | Importance flows along links and settles | EXCHANGE + FEEDBACK | M | A | S |
| GN007 | Minimum Spanning Tree Prune | Redundant links are cut leaving the cheapest connected skeleton | RANK + CUT | M | Y | S |
| GN008 | Max-Flow Bottleneck | Throughput of a chain is set by its thinnest link | SENSE + EXCHANGE + THRESH | M | Y | S |
| GN009 | Graph Coloring Separate | Neighbours choose different colours | SENSE + COLOR + REPEL | L | Y | V |
| GN010 | Random Walk Diffusion on Graph | Signal diffuses along links | SMOOTH + CA | L | Y | S |
| GN011 | Laplacian Spectral Embed | Layout is placed by low-frequency graph eigenmodes | SMOOTH + TRANSLATE | M | A | S |
| GN012 | Network Motif Insert | Inserts a feed-forward loop or similar small circuit into the link web | GROW + ADHERE | L | Y | S |
| GN013 | Cascade Failure | One node failing overloads neighbours which fail | THRESH + CUT + CA | M | Y | S |
| GN014 | Percolating Epidemic | State spreads link to link and burns out | CA + THRESH + DECAY | M | Y | S |
| GN015 | Rich Club Core | High-degree creatures form a tight core | ATTRACT + SENSE | L | Y | S |
| GN016 | Assortative Mixing | Links prefer same-type nodes | SENSE + ADHERE | L | Y | S |
| GN017 | Link Prediction Closure | Adds a likely missing edge from shared neighbours | SENSE + GROW | M | A | S |
| GN018 | Eulerian Trail Tour | Creature walks a route that uses each link exactly once | TRANSLATE + SELECT | M | Y | S |
| GN019 | Hamiltonian Visit | Creature visits each neighbour once | TRANSLATE + SELECT | M | Y | S |
| GN020 | Bipartite Matching Pair | Creatures from two groups pair off one-to-one | SENSE + ADHERE | M | Y | S |
| GN021 | Cut Vertex Isolate | Sever an articulation point splitting the web | CUT + SPLIT | L | Y | S |
| GN022 | Hypergraph Bundle | One link joins a whole bundle of creatures | ADHERE + MERGE | M | Y | S |
| GN023 | Edge Bundling Trunk | Parallel links are drawn as one thick trunk | SMOOTH + SENSE + COLOR | L | Y | V |
| GN024 | Graph Contraction | Link is collapsed and its two nodes merge | MERGE | L | Y | S |
| GN025 | Line Graph Dual | Links of the web become the creatures and creatures the links | SCRAMBLE + INVERT | M | A | S |

### cellular automata (CL, 23)

Local update rules on grids: Life-like rules, waves, sandpiles, loops and gliders.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| CL001 | Conway Life Step | Cells live, die or are born by neighbour counts | CA | L | Y | S |
| CL002 | Elementary Rule 110 | Line of cells updates by rule 110 | CA | L | Y | S |
| CL003 | Rule 30 Chaos Generator | Cells produce pseudo-random pattern from a seed | CA + NOISE | L | Y | S |
| CL004 | Rule 90 Sierpinski | Pattern grows into a Sierpinski triangle | CA + SYMMETRIZE | L | Y | S |
| CL005 | Totalistic Rule Code | Cell states depend only on neighbour totals | CA | L | Y | S |
| CL006 | Margolus Block Partition | Alternate block partitions are updated so physical reversibility is kept | CA + SCRAMBLE | L | Y | S |
| CL007 | Reversible CA Second Order | New state is rule plus the state before last, so time can run backward | CA + DELAY | L | Y | S |
| CL008 | Larger Than Life Radius | Rule counts over a bigger radius | CA + SMOOTH | M | Y | S |
| CL009 | Lenia Continuous Blob | Blob-like cells glide and morph | CA + SMOOTH + THRESH | M | N | S |
| CL010 | Langton's Ant Highway | Ant turns on cell colour and builds a highway after chaos | CA + ROTATE + TRANSLATE | L | Y | S |
| CL011 | Brian's Brain Refractory | Firing cells fade then recover | CA + DELAY | L | Y | S |
| CL012 | Wireworld Signal | Signals run along wire structures | CA + EMIT | L | Y | S |
| CL013 | Generations Decay Trail | Cells fade through states, leaving trails | CA + DECAY | L | Y | S |
| CL014 | Cyclic CA Spiral | Spirals of rotating state appear | CA + ROTATE | L | Y | S |
| CL015 | Hodge Podge Wave | Chemical-like waves of infection and recovery | CA + ACCUM | M | Y | S |
| CL016 | Sandpile Toppling | Cells topple to neighbours when over threshold | CA + THRESH + EXCHANGE | L | Y | S |
| CL017 | Majority Vote Smoothing | Cell takes majority state of neighbours | CA + SELECT | L | Y | S |
| CL018 | Voter Model Drift | Cell copies a randomly chosen neighbour | CA + COPY + NOISE | L | Y | S |
| CL019 | Greenberg-Hastings Pulse | Pulses of activity run and die | CA + THRESH + DELAY | L | Y | S |
| CL020 | Self-Replicating Loop | Looped structure reads its own tape and makes a copy | CA + COPY | M | Y | S |
| CL021 | Glider Emission | Pattern translates diagonally | CA + TRANSLATE | L | Y | S |
| CL022 | Garden of Eden Hole | Creates a pattern that can't have been produced by the rule | CA + SCRAMBLE | L | Y | S |
| CL023 | Neighbourhood Shape Swap | Changes which cells count as neighbours | CA + SELECT | L | Y | S |

### information theory (IT, 21)

Compression, error correction, entropy and noisy channels as creature self-knowledge and corruption.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| IT001 | Shannon Entropy Gauge | Measures how unpredictable its own signals are and exposes it as a parameter | SENSE + ACCUM | L | A | S |
| IT002 | Huffman Compaction | Frequent actions get short genome codes | COMPRESS + RANK | M | Y | S |
| IT003 | Run Length Squash | Repeated parts become one part with a count | COMPRESS | L | Y | S |
| IT004 | Run Length Expand | A counted part is unrolled into many | COPY | L | Y | S |
| IT005 | Kolmogorov Simplify | Body is replaced by the shortest rule that regenerates it | COMPRESS + SELECT | H | N | S |
| IT006 | Mutual Information Link | Strength of coupling follows how much two parts predict each other | SENSE + COUPLE | M | A | S |
| IT007 | Channel Noise Corrupt | Signals between parts are corrupted by noise at a given rate | NOISE + EXCHANGE | L | Y | S |
| IT008 | Hamming Parity Guard | Adds check bits so a one-bit gene error is repaired | COMPRESS + SELECT | L | Y | S |
| IT009 | Reed-Solomon Burst Repair | Damaged segments are rebuilt from parity segments | COPY + SENSE | M | Y | S |
| IT010 | Error Detect Checksum | Detects tampered or mutated segments and marks them | ACCUM + SELECT | L | Y | S |
| IT011 | Rate-Distortion Trade | Body detail is dropped in return for energy saved | COMPRESS + DECAY | M | A | S |
| IT012 | Cross-Entropy Surprise | Penalty when its own prediction disagrees with what it senses | SENSE + ACCUM | M | A | S |
| IT013 | KL Divergence Steer | Steers its habits toward a target distribution | SENSE + ADAPT | M | A | S |
| IT014 | Fisher Sensitivity | Marks parameters that matter most so they are mutated less | SENSE + RANK | M | A | S |
| IT015 | Arithmetic Coding Interval | A message is stored as a shrinking interval | COMPRESS + SCALE | M | A | S |
| IT016 | Source Separation Unmix | Unmixes signals from several neighbours | SENSE + SCRAMBLE | M | A | S |
| IT017 | Information Bottleneck | Squeezes state to what predicts the future | COMPRESS + SENSE | M | A | S |
| IT018 | Maximum Entropy Spread | Distributes the population as evenly as constraints allow | NOISE + SMOOTH | L | Y | S |
| IT019 | Perfect Hash Index | Unique indices for a fixed set of keys | SCRAMBLE + RANK | M | Y | S |
| IT020 | One-Time Pad Mask | Signal is XOR-masked by a shared random key | SCRAMBLE | L | Y | S |
| IT021 | Steganographic Hide | Data is hidden in the least significant bits of appearance | SCRAMBLE + COLOR | L | Y | V |

### control theory (CT, 23)

Feedback controllers and their pathologies: PID, windup, backlash, predictive planning, safe states.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| CT001 | PID Correct | Pulls a parameter to a target using present, past and trend of error | FEEDBACK + ACCUM + SHARPEN | M | Y | S |
| CT002 | Bang-Bang Switch | Full force on or off around a setpoint | THRESH + DRIVE | L | Y | S |
| CT003 | Lead Compensator | Responds to where the error is going rather than where it is | SHARPEN + FEEDBACK | L | Y | S |
| CT004 | Lag Compensator | Slows the response to cut noise sensitivity | SMOOTH + FEEDBACK | L | Y | S |
| CT005 | Feedforward Anticipate | Applies a counter-action ahead of a sensed disturbance | SENSE + DELAY + DRIVE | M | Y | S |
| CT006 | Integral Windup Clamp | Stops accumulated error from growing without bound | ACCUM + THRESH | L | Y | S |
| CT007 | Dead Zone | No response when the error is within a band | THRESH | L | Y | S |
| CT008 | Backlash Slop | Small gap before a push is transmitted, so reversal is delayed | DELAY + THRESH | L | Y | S |
| CT009 | Saturation Actuator | Maximum force cap | THRESH + SCALE | L | Y | S |
| CT010 | Slew Rate Limit | Output may only change a fixed amount per tick | DAMP + THRESH | L | Y | S |
| CT011 | Sliding Mode Chatter | Rapid switching keeps the state on a chosen surface | THRESH + FEEDBACK + OSC | L | Y | S |
| CT012 | Model Predictive Plan | Simulates a few steps ahead and applies the first action of the best plan | COPY + RANK + SELECT | H | N | S |
| CT013 | Observer State Estimate | Infers hidden body state from a few sensors | SENSE + FEEDBACK + BLEND | M | A | S |
| CT014 | Adaptive Gain Schedule | Control strength changes with sensed state | SELECT + SCALE | L | Y | S |
| CT015 | Cascade Loop Nest | A fast limb controller nested inside a slow body goal | FEEDBACK + DELAY | M | Y | S |
| CT016 | Smith Predictor Deadtime | Uses a model to act as if feedback were immediate | DELAY + FEEDBACK | M | A | S |
| CT017 | Notch Disturbance Reject | Cancels periodic push from environment | OSC + REFLECT + SENSE | M | A | S |
| CT018 | Gain Margin Back-Off | Reduces gain if oscillation starts | SENSE + THRESH + DAMP | L | Y | S |
| CT019 | Lyapunov Descent Guarantee | Updates are accepted only if a stability measure falls | SENSE + SELECT | M | A | S |
| CT020 | Zero-Order Hold Staircase | Output held constant between samples | QUANT + DELAY | L | Y | S |
| CT021 | Dither Limit Cycle | Small standing oscillation from coarse control | QUANT + FEEDBACK + OSC | L | Y | S |
| CT022 | Bode Roll-Off | High-frequency inputs are attenuated at a set slope | SMOOTH | L | Y | S |
| CT023 | Kill Switch Safe State | On error the body returns to a safe neutral shape | THRESH + SELECT + SCALE | L | Y | S |

### game theory (GM, 22)

Games between creatures: cooperation, signalling, bargaining, punishment and reputation.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| GM001 | Nash Equilibrium Settle | Strategies settle where no creature does better by switching | FEEDBACK + SELECT | M | Y | S |
| GM002 | Prisoner's Dilemma Round | Two creatures pick share or hoard and exchange accordingly | SELECT + EXCHANGE | L | Y | S |
| GM003 | Tit for Tat Mirror | Does to a neighbour what it did last time | SENSE + DELAY + SELECT | L | Y | S |
| GM004 | Grim Trigger | After one betrayal always refuses to share with that neighbour | THRESH + SELECT + REPEL | L | Y | S |
| GM005 | Stag Hunt Coordination | Joint action pays well only if enough partners join | SENSE + THRESH + COUPLE | L | Y | S |
| GM006 | Hawk Dove Contest | Fight for a resource or retreat depending on strategy mix | SELECT + REPEL + EXCHANGE | L | Y | S |
| GM007 | Evolutionarily Stable Mix | Population holds a mix of strategies that rare mutants can't invade | SELECT + FEEDBACK | L | Y | S |
| GM008 | Replicator Dynamics | Strategy share rises in proportion to excess payoff | FEEDBACK + SELECT | L | Y | S |
| GM009 | Minimax Cautious Move | Picks the action whose worst outcome is least bad | SENSE + RANK + SELECT | M | Y | S |
| GM010 | Zero-Sum Contest | Energy won equals energy lost by rival | EXCHANGE + REPEL | L | Y | S |
| GM011 | Auction Bid | Creatures bid energy for a resource, highest wins | SELECT + EXCHANGE | L | Y | S |
| GM012 | Public Goods Pool | Creatures put energy in a pool shared out equally | EXCHANGE + ACCUM | L | Y | S |
| GM013 | Tragedy of Commons Overgraze | Resource collapses when many take too much | ABSORB + DECAY + FEEDBACK | L | Y | S |
| GM014 | Signalling Game Handshake | Creatures show a costly marker so partners can trust | EMIT + SENSE + SELECT | M | Y | S |
| GM015 | Cheap Talk Babble | Broadcasts that may be ignored if not credible | EMIT + SENSE | L | Y | S |
| GM016 | Coalition Shapley Share | Reward is split among a group by each member's contribution | ACCUM + EXCHANGE | M | A | S |
| GM017 | Bargaining Split | Two creatures settle a split of a surplus | EXCHANGE + SELECT | L | Y | S |
| GM018 | Matching Pennies Mixed | Must be unpredictable to avoid exploitation | NOISE + SELECT | L | Y | S |
| GM019 | Pursuit Evasion Pairing | Two-agent chase with relative speeds | SENSE + DRIVE + REPEL | M | Y | S |
| GM020 | Mechanism Design Incentive | World rule that rewards the behaviour designer wants | ADAPT + SELECT | M | Y | S |
| GM021 | Reputation Ledger Score | Remembers partners' past behaviour to decide whom to trust | ACCUM + SENSE + SELECT | L | Y | S |
| GM022 | Punishment Costly Sanction | Spends energy to reduce a cheater's energy | EXCHANGE + DECAY | L | Y | S |

### logic & type theory (LT, 22)

Rule firing, unification, type checks, self-reference and fixpoints on genome logic.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| LT001 | Modus Ponens Chain | If condition A holds and rule A->B is armed, B fires | SELECT | L | Y | S |
| LT002 | Contrapositive Flip | Inverts an if-then reflex so it triggers on the opposite condition | REFLECT + SELECT | L | Y | S |
| LT003 | Negation Invert | Flips a bit-valued signal | REFLECT | L | Y | S |
| LT004 | Belnap Four-Valued Tag | Signals carry a status including contradictory and unknown | SELECT + SCRAMBLE | L | Y | S |
| LT005 | Unification Match | Two patterns merge if a consistent binding exists | SENSE + MERGE | M | Y | S |
| LT006 | Resolution Clash | Contradictory signals cancel leaving a derived signal | SENSE + CUT + MERGE | M | Y | S |
| LT007 | Fixpoint Operator | A rule that refers to itself repeats until stable | FEEDBACK + DAMP | M | Y | S |
| LT008 | Lambda Abstraction Hole | Leaves a placeholder in the genome to be filled later | SELECT + CUT | L | Y | S |
| LT009 | Beta Reduction Fill | Fills a placeholder with a concrete value | COPY + MERGE | L | Y | S |
| LT010 | Type Check Reject | Mismatched connections are refused | SENSE + SELECT | L | Y | S |
| LT011 | Subtyping Coerce | A part may stand in for a more general slot | SELECT + BLEND | L | Y | S |
| LT012 | Dependent Type Shape | Slot shape is determined by a value elsewhere in the genome | SELECT + SCALE | M | Y | S |
| LT013 | Linear Resource Use Once | Item is consumed on use and cannot be copied or dropped | ABSORB + CUT | L | Y | S |
| LT014 | Monad Sequencing | Actions chain with a threaded side-state | DELAY + ACCUM | L | Y | S |
| LT015 | Continuation Capture | Saves 'what happens next' to resume later | DELAY + COPY | M | Y | S |
| LT016 | Pattern Match Branch | Chooses behaviour by recognising a structure in inputs | SENSE + SELECT | L | Y | S |
| LT017 | Curry-Howard Proof Body | Interprets a body shape as a proof checked by wiring | SELECT + SYMMETRIZE | H | N | S |
| LT018 | Gödel Self-Reference | A gene encodes a pointer to its own genome | COPY + FEEDBACK | M | Y | S |
| LT019 | Halting Probe Timeout | A fixed step budget kills runaway loops | ACCUM + THRESH + CUT | L | Y | S |
| LT020 | Non-Monotonic Retract | Drops earlier conclusions when contradicting evidence arrives | SENSE + CUT | L | Y | S |
| LT021 | Fuzzy Membership Soften | Binary condition becomes a graded one | SMOOTH + SELECT | L | A | S |
| LT022 | Modal Possibility Branch | Tries a hypothetical branch without committing | COPY + SELECT + CUT | M | Y | S |

### color science & visual design (CV, 25)

Hue, contrast, blending and composition rules; mostly visual-only appearance operators.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| CV001 | Hue Rotate | Entire palette cycles around the wheel | COLOR | L | Y | V |
| CV002 | Saturation Pump | Colours become vivid or washed out | COLOR | L | Y | V |
| CV003 | Complementary Flip | Switches to the opposite colour | COLOR + REFLECT | L | Y | V |
| CV004 | Triadic Split | Palette splits into three evenly spaced hues across parts | COLOR + SYMMETRIZE | L | Y | V |
| CV005 | Analogous Drift | Adjacent parts take slightly different neighbouring hues | COLOR + SMOOTH | L | Y | V |
| CV006 | Gradient Ramp | Colour varies smoothly along the body | COLOR + BLEND | L | Y | V |
| CV007 | Radial Gradient Glow | Centre-bright halo with falloff | COLOR + SMOOTH | L | Y | V |
| CV008 | Value Contrast Edge | Lightens one side, darkens the other | COLOR + SHARPEN | L | Y | V |
| CV009 | Gamma Curve Warp | Tone curve brightens shadows or darkens highlights | COLOR + QUANT | L | A | V |
| CV010 | Posterise Bands | Smooth colour becomes flat stepped bands | COLOR + QUANT | L | Y | V |
| CV011 | Colour Temperature Shift | Tints toward orange or blue with energy | COLOR | L | Y | V |
| CV012 | Iridescent Angle Shift | Colour rotates as the body turns | COLOR + ROTATE | L | Y | V |
| CV013 | Afterimage Complement Fade | Leaves a faded opposite-hue ghost on moving away | COLOR + DELAY + DECAY | L | Y | V |
| CV014 | Simultaneous Contrast Pop | Colour shifts to oppose its surroundings | COLOR + SENSE | L | Y | V |
| CV015 | Alpha Transparency Fade | Skin becomes see-through with depth | PHASE + COLOR | L | Y | V |
| CV016 | Additive Glow Blend | Overlapping parts brighten toward white | COLOR + BLEND | L | Y | V |
| CV017 | Multiply Shadow Blend | Overlaps get darker like ink layers | COLOR + BLEND | L | Y | V |
| CV018 | Golden Ratio Proportion | Sub-parts sized by the golden ratio | SCALE + COPY | L | A | S |
| CV019 | Rule of Thirds Offset | Places its focal part at a third of the body | TRANSLATE | L | Y | S |
| CV020 | Negative Space Carve | Hollows form deliberately shaped gaps | CUT + SELECT | L | Y | S |
| CV021 | Rhythm Repetition Motif | Motif repeated with variation along the body | COPY + OSC | L | Y | S |
| CV022 | Emphasis Focal Accent | One part is made brighter and bigger than the rest | SCALE + COLOR | L | Y | V |
| CV023 | Visual Weight Balance | Heavy parts offset by others on the opposite side | SENSE + TRANSLATE | M | A | S |
| CV024 | Optical Illusion Warp | Parallel lines appear to bend | BEND + COLOR | L | Y | V |
| CV025 | Chromatic Neighbour Bleed | Colour from adjacent regions seeps into neighbours | COLOR + SMOOTH | L | Y | V |

### music & rhythm (MU, 26)

Tempo, meter, motif and harmony as timing structure across body parts and groups.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| MU001 | Tempo Accelerate | All periodic behaviour speeds up | OSC | L | Y | S |
| MU002 | Rubato Stretch | Beat timing wobbles around an average | OSC + NOISE | L | Y | S |
| MU003 | Syncopation Offbeat | Pulses shifted onto off-beats | OSC + DELAY | L | Y | S |
| MU004 | Polyrhythm 3 Against 2 | Two parts pulse at ratio 3:2 | OSC + OSC | L | Y | S |
| MU005 | Euclidean Rhythm Spread | Pulses distributed as evenly as possible in a cycle | OSC + QUANT | L | Y | S |
| MU006 | Swing Shuffle | Alternate beats are lengthened | OSC + DELAY | L | Y | S |
| MU007 | Accelerando Ramp | Tempo rises steadily | OSC + ACCUM | L | Y | S |
| MU008 | Ritardando Slow | Tempo falls steadily | OSC + ACCUM | L | Y | S |
| MU009 | Crescendo Swell | Amplitude of motion rises | SCALE + ACCUM | L | Y | S |
| MU010 | Diminuendo Fade | Amplitude of motion falls | SCALE + DECAY | L | Y | S |
| MU011 | Staccato Clip | Motions are brief with gaps | THRESH + DELAY | L | Y | S |
| MU012 | Legato Glide | Motions blend smoothly into each other | SMOOTH + DELAY | L | Y | S |
| MU013 | Arpeggio Sequence | Parts activate in sequence | DELAY + SELECT | L | Y | S |
| MU014 | Harmonic Overtone Stack | Layers of ripples at integer multiples of the base frequency | OSC + COPY | L | Y | S |
| MU015 | Consonance Lock | Neighbours tune pulse ratios to simple fractions | COUPLE + QUANT | L | A | S |
| MU016 | Dissonance Beating | Near-equal pulses make a slow throb | OSC + BLEND | L | Y | S |
| MU017 | Canon Delay Echo | Followers repeat the leader's motion with a lag | SENSE + DELAY + COPY | L | Y | S |
| MU018 | Fugue Voice Entry | Several creatures re-enter with the same motif at different pitches or phases | COPY + DELAY + TRANSLATE | M | Y | S |
| MU019 | Retrograde Reverse | Sequence is replayed in reverse | DELAY + REFLECT | L | Y | S |
| MU020 | Inversion Motif Flip | Upward moves become downward | REFLECT | L | Y | S |
| MU021 | Ostinato Loop | Short loop repeated while others vary | OSC + COPY | L | Y | S |
| MU022 | Drone Pedal | One part holds a constant tone while others move | DAMP + OSC | L | Y | S |
| MU023 | Call and Response | One creature's pulse triggers a reply | SENSE + EMIT + DELAY | L | Y | S |
| MU024 | Time Signature Meter Shift | Cycle length changes | OSC + QUANT | L | Y | S |
| MU025 | Pitch Quantise Scale | Continuous values snap to scale degrees | QUANT | L | Y | S |
| MU026 | Reverb Tail | Motions leave a decaying echo | DELAY + DECAY + SMOOTH | L | Y | S |

### typography / shape grammar (TY, 22)

Typeface and shape-grammar moves: serifs, ligatures, kerning, rewriting and recursion for body outlines.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| TY001 | Kerning Tighten | Gaps between adjacent parts adjusted by pair | TRANSLATE + SENSE | L | Y | S |
| TY002 | Serif Foot | Limb tips grow small flat feet | GROW + SHEAR | L | Y | S |
| TY003 | Sans Strip | Limb tip ornaments are removed | CUT | L | Y | S |
| TY004 | Stroke Contrast Modulate | Limb width varies with direction | SCALE + ROTATE | L | Y | S |
| TY005 | Counter Hollow | Enclosed space in the body is opened or closed | CUT + GLUE | L | Y | S |
| TY006 | Ligature Join | Two touching parts join into a single continuous shape | MERGE + SMOOTH | L | Y | S |
| TY007 | Italic Slant | Whole body leans over | SHEAR | L | Y | S |
| TY008 | Variable Weight Axis | Stroke thickness slides continuously | SCALE | L | Y | S |
| TY009 | Optical Size Compensate | Small parts are given thicker features | SCALE + SENSE | L | Y | S |
| TY010 | Baseline Shift Offset | Part is raised or lowered relative to its row | TRANSLATE | L | Y | S |
| TY011 | Tracking Spread | All gaps between parts open or close equally | SCALE + TRANSLATE | L | Y | S |
| TY012 | Ascender Reach | Upward limbs extend | GROW | L | Y | S |
| TY013 | Descender Drop | Downward limbs extend | GROW | L | Y | S |
| TY014 | Stencil Bridge Break | Bridges cut in closed shapes | CUT | L | Y | S |
| TY015 | Glyph Substitution | Swaps a part for an alternate form | SELECT + COPY | L | Y | S |
| TY016 | Split Grammar Rewrite | A shape is replaced by a set of sub-shapes | SPLIT + SELECT | M | Y | S |
| TY017 | Subdivision Recursion | Each shape is divided into smaller copies | SPLIT + SCALE | M | Y | S |
| TY018 | Stroke Order Draw | Parts appear in a stroke-by-stroke order | DELAY + PHASE | L | Y | S |
| TY019 | Outline Inline | Draws only the outline or inner line | SHARPEN + COLOR | L | Y | V |
| TY020 | Blackletter Angular | Curves become angular facets | QUANT + BEND | L | Y | S |
| TY021 | Ornament Flourish | Tips curl in a swash | BEND + GROW + TWIST | L | Y | S |
| TY022 | Dingbat Replace | A part becomes an abstract icon | SELECT + COPY | L | Y | S |

### origami / folding (OR, 23)

Folds, creases and flat-foldable tessellations as body folding.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| OR001 | Valley Fold | Part folds forward along a crease | FOLD | L | Y | S |
| OR002 | Mountain Fold | Part folds backward along a crease | FOLD | L | Y | S |
| OR003 | Reverse Fold Tuck | A tip is tucked inward through itself | FOLD + INVERT | M | Y | S |
| OR004 | Squash Fold Open | Pocket opened and flattened to a diamond | FOLD + SHEAR | M | Y | S |
| OR005 | Petal Fold Lift | A pointed flap rises and flattens in a petal | FOLD + GROW | M | Y | S |
| OR006 | Rabbit Ear Pinch | Narrow ear forms from a triangle corner | FOLD + SCALE | L | Y | S |
| OR007 | Sink Fold Dent | A corner is pushed into the body | FOLD + INVERT | M | Y | S |
| OR008 | Pleat Accordion | Fan-folded stack | FOLD + OSC | L | Y | S |
| OR009 | Crimp Step | Zig-zag jog in a flap | FOLD + TRANSLATE | L | Y | S |
| OR010 | Waterbomb Collapse | A flat pattern collapses into a 3D form | FOLD + SYMMETRIZE | M | Y | S |
| OR011 | Miura Ori Compress | Entire sheet shrinks to a fraction along both axes in a single motion | FOLD + SCALE + SYMMETRIZE | M | Y | S |
| OR012 | Kirigami Cut Expand | Cut pattern lets sheet bulge when pulled | CUT + SCALE + BEND | M | Y | S |
| OR013 | Twist Fold Tower | Polygon twists folded into a twisting tower | FOLD + TWIST | M | Y | S |
| OR014 | Bird Base Four Flaps | A square sheet is folded into four narrow flaps | FOLD + SPLIT | M | Y | S |
| OR015 | Flat-Foldable Check | Creases are valid only if angles alternate to sum to 180 | SELECT + SENSE | M | Y | S |
| OR016 | Origami Unfold | All folds are opened back to the flat sheet | FOLD | L | Y | S |
| OR017 | Origami Refold | A stored fold sequence is applied again | FOLD + COPY | L | Y | S |
| OR018 | Tuck Pocket Lock | A flap is tucked into a slot to fasten | FOLD + ADHERE | L | Y | S |
| OR019 | Curved Crease Saddle | Fold along a curve makes a saddle | FOLD + BEND | M | A | S |
| OR020 | Fractal Fold Recursion | Each fold is folded recursively | FOLD + COPY | M | Y | S |
| OR021 | Self-Folding Actuate | A flat strip folds itself when a trigger arrives | THRESH + FOLD | M | Y | S |
| OR022 | Fold Rotation Hinge | Panels rotate on hinge lines | FOLD + ROTATE | L | Y | S |
| OR023 | Box Pleat Corner | Stacked corner points form a box shape | FOLD + SYMMETRIZE | L | Y | S |

### materials science (MA, 23)

Elasticity, plasticity, fatigue, fracture, healing and microstructure.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| MA001 | Elastic Stretch | Body stretches under load and springs back | SCALE + FEEDBACK | L | Y | S |
| MA002 | Plastic Set | Overstretched part keeps its new shape | THRESH + SCALE | L | Y | S |
| MA003 | Work Hardening Stiffen | Repeated bending makes a part stiffer | ACCUM + SCALE | L | Y | S |
| MA004 | Fatigue Crack | After many cycles a crack starts and grows | ACCUM + THRESH + CUT | M | Y | S |
| MA005 | Creep Slump | Body sags slowly under constant push | DRIVE + DAMP + SCALE | L | Y | S |
| MA006 | Brittle Shatter | Part cracks into pieces on impact | THRESH + SPLIT + EMIT | M | Y | S |
| MA007 | Ductile Neck | Stretched part thins locally before snapping | SCALE + THRESH + CUT | L | Y | S |
| MA008 | Shape Memory Recall | Deformed body returns to its stored shape on warming | THRESH + BLEND + COPY | M | Y | S |
| MA009 | Auxetic Expand | Stretching in one direction also widens in the other | SCALE + SHEAR | L | Y | S |
| MA010 | Foam Cell Porosity | Body is filled with bubble-like cavities, lighter and softer | CUT + PHASE + NOISE | M | Y | S |
| MA011 | Composite Layup | Stacked layers of different stiffness | COPY + SELECT | L | Y | S |
| MA012 | Sintering Fuse | Grains neck together into a solid | ADHERE + MERGE | M | Y | S |
| MA013 | Annealing Soften | Reduces internal stress and softens | DECAY + SMOOTH | L | Y | S |
| MA014 | Quenching Harden | Fast cooling freezes the body hard and brittle | THRESH + ADHERE | L | Y | S |
| MA015 | Grain Boundary Seam | Domains with different orientation meet at seams | SYMMETRIZE + ROTATE + SPLIT | M | Y | S |
| MA016 | Dislocation Glide | Slip propagates one row at a time like a rug ruffle | SHEAR + CA | M | Y | S |
| MA017 | Corrosion Pit | Surface pits eat inward | CUT + DECAY | L | Y | S |
| MA018 | Piezo Voltage | Squeezing a part generates a signal | SENSE + EMIT | L | Y | S |
| MA019 | Magnetostrictive Twitch | Part changes length in a magnetic field | SENSE + SCALE | L | Y | S |
| MA020 | Self-Healing Seal | Cracks reseal by released healing agent | SENSE + GROW + ADHERE | M | Y | S |
| MA021 | Weld Bond | Two parts are fused along a seam | ADHERE + MERGE + EXCHANGE | M | Y | S |
| MA022 | Metamaterial Cell Tile | Repeating unit cell gives unusual overall behaviour | COPY + SYMMETRIZE | M | Y | S |
| MA023 | Viscoelastic Lag | Part springs back slowly with delay | SCALE + DELAY + DAMP | L | Y | S |

### organic / bodily (OB, 108)

Visceral, bodily, behavioural verbs: engulfing, expelling, hooking, oozing, budding, swarming. Most are defined by local contact, so groups produce them without a script.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| OB001 | Phase Through Contact | Body goes intangible on contact and passes through the neighbour, then re-solidifies on the other side | PHASE + SENSE | L | Y | S |
| OB002 | Solidify Lock | Intangible parts become solid again, pushing out anything inside | PHASE + REPEL | L | Y | S |
| OB003 | Phase Flicker | Parts blink between solid and ghost, sometimes snagging neighbours | PHASE + OSC + NOISE | L | Y | S |
| OB004 | Dematerialise Dissolve | Body parts dissolve into drifting motes and lose mass | PHASE + EMIT + DECAY | M | Y | S |
| OB005 | Rematerialise Coalesce | Scattered motes gather and rebuild the body | ATTRACT + ABSORB + MERGE | M | Y | S |
| OB006 | Evaporate Wisp | Outer layer sublimes into faint wisps that rise and thin the body | DECAY + EMIT + SMOOTH | M | Y | S |
| OB007 | Condense Gather | Nearby wisps gather as droplets on the body | ABSORB + ATTRACT + GROW | M | Y | S |
| OB008 | Explode Burst | Body bursts into radiating fragments with outward velocity | SPLIT + EMIT + DRIVE | M | Y | S |
| OB009 | Implode Collapse | Body shrinks violently inward, squeezing contents into the core | SCALE + ATTRACT + DAMP | M | Y | S |
| OB010 | Slide Glide | Creature skates along a contacted surface with almost no drag | SENSE + TRANSLATE + DAMP | L | Y | S |
| OB011 | Slip Lose Grip | Grip fails on slick contact and the body skids sideways | SENSE + THRESH + SHEAR + DRIVE | L | Y | S |
| OB012 | Hook Grapple | Tip curls into a hook and snags on contact, letting the creature pull itself or the other | BEND + ADHERE + SENSE | M | Y | S |
| OB013 | Hug Embrace | Two limbs curve around a contacted neighbour and squeeze gently | SENSE + BEND + ENCLOSE + ATTRACT | M | Y | S |
| OB014 | Engulf Wrap | Body flows around a contacted smaller creature until enclosed, then holds it inside | SENSE + ENCLOSE + ABSORB | H | Y | S |
| OB015 | Expel Retch | Contracts body in spasms and ejects enclosed contents outward | SCALE + EMIT + DRIVE | M | Y | S |
| OB016 | Regurgitate Offer | Brings stored energy back out to hand to a neighbour | EMIT + EXCHANGE | L | Y | S |
| OB017 | Spike Extrude | Sharp points shoot out from the skin | GROW + SHARPEN | L | Y | S |
| OB018 | Spike Retract | Points withdraw into the skin | SCALE + CUT | L | Y | S |
| OB019 | Swim Undulate | Wave travels head to tail and pushes against the medium | OSC + BEND + DRIVE | M | Y | S |
| OB020 | Paddle Row | Limbs power-stroke back then recover forward | OSC + TRANSLATE + DRIVE | L | Y | S |
| OB021 | Jet Propel | Squeezes a cavity, ejecting medium backwards to thrust forward | SCALE + EMIT + DRIVE | M | Y | S |
| OB022 | Ooze Creep | Body flows forward like a slime, front extending and rear draining | GROW + CUT + SMOOTH + DAMP | M | Y | S |
| OB023 | Bud Offshoot | A small bud swells on the skin and grows into a new child | GROW + SPLIT | M | Y | S |
| OB024 | Pinch Off | A narrowing waist tightens until two parts separate | SCALE + THRESH + SPLIT | M | Y | S |
| OB025 | Latch On | Touching part sticks and holds against pull | SENSE + ADHERE | L | Y | S |
| OB026 | Latch Release | Held contact is released | ADHERE + REPEL | L | Y | S |
| OB027 | Coil Spiral Up | Long body winds into a spiral | BEND + TWIST | L | Y | S |
| OB028 | Uncoil Spring | Coiled body springs open, flinging its end | BEND + TWIST + DRIVE | M | Y | S |
| OB029 | Wriggle | Body bends at random in travelling waves | NOISE + BEND + OSC | L | Y | S |
| OB030 | Pulse Throb | Body swells and contracts rhythmically | OSC + SCALE | L | Y | S |
| OB031 | Shed Skin | Outer skin comes loose and is left behind as a husk | CUT + EMIT + PHASE | M | Y | S |
| OB032 | Swarm Flock | Individuals avoid crowding, match heading and stay near the group, forming a flock | REPEL + ALIGN + ATTRACT + SENSE | M | Y | S |
| OB033 | Fuse Flesh | Touching bodies grow together across the contact patch | SENSE + ADHERE + MERGE | M | Y | S |
| OB034 | Tear Rip | A flaw spreads along the line of stress in a ragged tear | THRESH + CUT + CA | M | Y | S |
| OB035 | Reach Pseudopod | A blunt arm flows out toward sensed food or contact | SENSE + GROW | M | Y | S |
| OB036 | Retract Recoil | Limb or body withdraws quickly | SCALE + DRIVE | L | Y | S |
| OB037 | Inflate Puff | Body inflates like a balloon | SCALE + ABSORB | L | Y | S |
| OB038 | Deflate Sag | Body flattens and wrinkles | SCALE + EMIT | L | Y | S |
| OB039 | Flatten Squash | Body spreads thin against a surface | SCALE + SENSE | L | Y | S |
| OB040 | Bulge Swell | A local blister grows on the surface | GROW + SMOOTH | L | Y | S |
| OB041 | Dimple Pit | A local dent presses into the surface | CUT + SMOOTH | L | Y | S |
| OB042 | Pucker Purse | An opening tightens like a drawstring | SCALE + FOLD | L | Y | S |
| OB043 | Gape Open | A slit opens wide | CUT + SCALE | L | Y | S |
| OB044 | Gulp Swallow | Wave of contraction pulls food from mouth to core | ABSORB + OSC + TRANSLATE | M | Y | S |
| OB045 | Bite Nip | Two opposed parts snap closed on contact, cutting off a piece | SENSE + SCALE + CUT + ABSORB | M | Y | S |
| OB046 | Chew Grind | Cycles of squeeze and shear break contacted object into small pieces | OSC + SCALE + SHEAR + SPLIT | M | Y | S |
| OB047 | Lick Probe | A thin organ flicks out to sense chemistry of contact | GROW + SENSE | L | Y | S |
| OB048 | Tentacle Whip | Long limb cracks like a whip, tip moving fast | BEND + OSC + DRIVE | M | Y | S |
| OB049 | Flail Thrash | Limbs swing without coordination | NOISE + ROTATE + DRIVE | L | Y | S |
| OB050 | Slither Glide | Body S-curves anchor on contact and propel forward | OSC + BEND + ADHERE + TRANSLATE | M | Y | S |
| OB051 | Inchworm Crawl | Anchor tail, arch the middle, extend and anchor head, release tail | BEND + GROW + ADHERE + TRANSLATE | M | Y | S |
| OB052 | Hop Spring | Coil, release, leave the ground, land | SCALE + DRIVE + SENSE | M | Y | S |
| OB053 | Pounce Lunge | Crouch then fast leap toward sensed target | SENSE + SCALE + DRIVE | M | Y | S |
| OB054 | Burrow Dig | Pushes material aside and into a tunnel behind | DRIVE + ROTATE + CUT + SENSE | M | Y | S |
| OB055 | Climb Cling | Alternate gripping limbs move body up a surface | ADHERE + TRANSLATE + SENSE | M | Y | S |
| OB056 | Spin Silk Thread | Extrudes a thread that sticks and trails behind | EMIT + ADHERE + GROW | M | Y | S |
| OB057 | Secrete Slime Trail | Deposits slick trail that others may follow or slip on | EMIT + SMOOTH | L | Y | S |
| OB058 | Drip Fall | Heavy droplets collect at low points and fall | ABSORB + SPLIT + DRIVE | L | Y | S |
| OB059 | Weep Bleed | Wound leaks material or energy | SENSE + EMIT | L | Y | S |
| OB060 | Scab Seal | Hard patch forms over a break | SENSE + ADHERE + GROW | M | Y | S |
| OB061 | Sprout Tendril | Slender shoot grows toward stimulus | GROW + SENSE + BEND | M | Y | S |
| OB062 | Wither Shrivel | Part shrinks and wrinkles from lack of energy | DECAY + SCALE + FOLD | L | Y | S |
| OB063 | Bloom Unfurl | Folded layers open outward in a spiral | FOLD + ROTATE + GROW | M | Y | S |
| OB064 | Curl Up Ball | Body folds into a tight ball | FOLD + SCALE + BEND | L | Y | S |
| OB065 | Flinch Recoil | Instant pull away from a sudden approach | SENSE + THRESH + DRIVE | L | Y | S |
| OB066 | Startle Freeze | Motion halts when a threat is sensed | SENSE + DAMP + THRESH | L | Y | S |
| OB067 | Shiver Tremble | Body shakes rapidly from cold or fear | OSC + NOISE | L | Y | S |
| OB068 | Convulse Spasm | Body seizes in strong contractions | NOISE + SCALE + THRESH | L | Y | S |
| OB069 | Twitch | A small part jerks | NOISE + TRANSLATE | L | Y | S |
| OB070 | Stretch Yawn | Body extends fully then relaxes | GROW + DELAY + SCALE | L | Y | S |
| OB071 | Breathe Cycle | Whole body slowly swells and recedes, powering an energy intake | OSC + SCALE + ABSORB | L | Y | S |
| OB072 | Cough Burst | A quick burst clears material from the front | SCALE + EMIT + THRESH | L | Y | S |
| OB073 | Shove Push | Pushes a neighbour away on contact | SENSE + REPEL + DRIVE | L | Y | S |
| OB074 | Drag Pull | Hooks and drags a neighbour along | SENSE + ADHERE + DRIVE | M | Y | S |
| OB075 | Carry Hoist | Takes a smaller neighbour onto the body and moves it | ENCLOSE + ADHERE + DRIVE | M | Y | S |
| OB076 | Drop Release | Releases the carried thing | ADHERE + REPEL | L | Y | S |
| OB077 | Throw Fling | Whips held object and lets go so it flies | BEND + DRIVE + ADHERE | M | Y | S |
| OB078 | Catch Grab | Closes on an incoming object and absorbs its velocity | SENSE + ADHERE + DAMP | M | Y | S |
| OB079 | Squeeze Compress | Two parts press a contacted object, deforming it | SENSE + SCALE + REPEL | M | Y | S |
| OB080 | Stir Churn | Moves a limb through the medium to mix content | ROTATE + DRIVE + NOISE | L | Y | S |
| OB081 | Knead Fold-Press | Body is repeatedly folded and pressed, mixing layers | FOLD + SCALE + SMOOTH | L | Y | S |
| OB082 | Rub Chafe | Repeated rubbing wears down contact surfaces and heats them | SENSE + DAMP + DECAY | L | Y | S |
| OB083 | Peel Strip | Surface layer is lifted and pulled off | CUT + BEND + TRANSLATE | M | Y | S |
| OB084 | Zip Seam Close | Two edges join from one end to the other | ADHERE + CA + GLUE | M | Y | S |
| OB085 | Unzip Open | A joined edge opens progressively | CUT + CA | M | Y | S |
| OB086 | Tangle Snarl | Long bodies in contact snag and knot irregularly | SENSE + ADHERE + TWIST | M | Y | S |
| OB087 | Weave Braid | Three or more strands cross over in a repeating pattern | TWIST + GLUE + OSC | M | Y | S |
| OB088 | Graft Stitch | Torn edges are joined by small links | ADHERE + MERGE | M | Y | S |
| OB089 | Autotomy Drop Limb | On being gripped, a limb detaches and keeps moving as a decoy | SENSE + THRESH + CUT + EMIT | M | Y | S |
| OB090 | Digest Metabolise | Breaks engulfed contents down, gaining energy and shrinking them | ABSORB + DECAY + EXCHANGE | M | Y | S |
| OB091 | Excrete Waste | Releases inert matter that can be sensed | EMIT + DECAY | L | Y | S |
| OB092 | Brood Gestate | Keeps a developing child inside, feeding it before birth | ENCLOSE + EXCHANGE + GROW | M | Y | S |
| OB093 | Birth Expel | Pushes a developed child out of the body | SPLIT + EMIT + DRIVE | M | Y | S |
| OB094 | Nurse Feed | Passes energy to nearby small creatures | SENSE + EXCHANGE | L | Y | S |
| OB095 | Huddle Pack | Creatures press together to reduce shared loss | ATTRACT + ADHERE + EXCHANGE | L | Y | S |
| OB096 | Disperse Scatter | Creatures spread out from a crowd | REPEL + NOISE | L | Y | S |
| OB097 | Mill Vortex Ring | Followers chase the one ahead, forming a rotating ring | SENSE + ALIGN + ATTRACT + ROTATE | M | Y | S |
| OB098 | Trail Following | Climbs a trail's gradient and reinforces it | SENSE + DRIVE + EMIT | L | Y | S |
| OB099 | Stampede Panic | Panic signal spreads and everyone flees together | SENSE + THRESH + EMIT + DRIVE | M | Y | S |
| OB100 | Aggregate Clump | Free creatures stick into a clump | SENSE + ADHERE + MERGE | L | Y | S |
| OB101 | Peristaltic Squeeze | A ring of squeeze travels along, pushing content ahead | OSC + SCALE + TRANSLATE | M | Y | S |
| OB102 | Ciliate Row Beat | Many tiny hairs beat in metachronal waves, moving fluid or the body | OSC + COUPLE + DRIVE | M | Y | S |
| OB103 | Magnetise Align | Body rotates to align with an ambient field direction | SENSE + ROTATE | L | Y | S |
| OB104 | Chemotaxis Climb | Biases random moves toward higher concentration | SENSE + DRIVE + NOISE | L | Y | S |
| OB105 | Phototaxis Turn | Steers toward the brighter side | SENSE + ROTATE + DRIVE | L | Y | S |
| OB106 | Thigmotaxis Hug Wall | Keeps contact with edges as it moves | SENSE + ATTRACT + DRIVE | L | Y | S |
| OB107 | Run and Tumble | Runs straight, then randomly turns when gradient worsens | DRIVE + NOISE + ROTATE + SELECT | L | Y | S |
| OB108 | Metachronal Ripple | Sequence of limbs beat with fixed phase lag | OSC + DELAY | L | Y | S |

### neuroscience (NE, 15)

Spiking, plasticity, reflexes and pattern generators as the creature's internal controller.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| NE001 | Integrate and Fire Spike | Accumulates input and fires one spike at threshold, then resets | ACCUM + THRESH + EMIT | L | Y | S |
| NE002 | Refractory Silence | Briefly deaf after firing | DELAY + DAMP | L | Y | S |
| NE003 | STDP Timing Rule | Link strengthens if sender fires just before receiver, weakens if after | SENSE + ADAPT + DELAY | L | Y | S |
| NE004 | Winner Take All | The most active unit silences the rest | RANK + REPEL + THRESH | L | Y | S |
| NE005 | Population Vector Steer | Heading is the weighted sum of many direction-tuned cells | SENSE + ACCUM + DRIVE | M | A | S |
| NE006 | Sensory Adaptation Habituate | Ignores a steady input after a while | SENSE + DECAY | L | Y | S |
| NE007 | Sensitisation Boost | Reacts more strongly after a shock | SENSE + ACCUM | L | Y | S |
| NE008 | Central Pattern Generator Gait | A closed loop of neurons produces alternating limb rhythm | OSC + COUPLE + DRIVE | M | Y | S |
| NE009 | Reflex Arc Loop | A sensed trigger fires a motor response without deliberation | SENSE + THRESH + DRIVE | L | Y | S |
| NE010 | Place Cell Anchor | Creature builds map units that fire at specific locations | SENSE + SELECT + ADAPT | M | A | S |
| NE011 | Grid Cell Tiling | Periodic hex grid of position signals | OSC + SYMMETRIZE | M | A | S |
| NE012 | Lateral Geniculate Edge | Responds to local contrast not absolute level | SMOOTH + SHARPEN + SENSE | L | Y | S |
| NE013 | Neuromodulator Mood | A global signal modifies the gain of many behaviours | EMIT + SCALE | L | Y | S |
| NE014 | Dopamine Reward Surge | Positive surprise amplifies the last action's weight | SENSE + ADAPT + ACCUM | L | Y | S |
| NE015 | Sleep Replay Consolidate | While idle, replays recent experience to consolidate | DELAY + COPY + ADAPT | M | Y | S |

### probability & statistics (ST, 15)

Random-walk, Markov and Bayesian rules as noise and decision structure.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| ST001 | Gaussian Jitter | Motion noise follows a bell curve | NOISE | L | A | S |
| ST002 | Heavy Tail Lévy Flight | Mostly short moves with rare very long jumps | NOISE + TRANSLATE | L | A | S |
| ST003 | Poisson Spike Train | Events at random times with a fixed average rate | NOISE + THRESH | L | Y | S |
| ST004 | Markov Hop | Next behaviour is drawn from a table keyed by the current one | SELECT + NOISE | L | Y | S |
| ST005 | Hidden Markov Mask | Visible behaviour is a noisy signal of an unseen internal state | SELECT + NOISE + COMPRESS | M | Y | S |
| ST006 | Bayesian Update | Belief about a neighbour shifts by new evidence | SENSE + BLEND + ACCUM | M | A | S |
| ST007 | Thompson Sampling Pick | Chooses an option by drawing from its uncertainty | NOISE + SELECT | L | Y | S |
| ST008 | Bootstrap Resample | Population sampled with replacement to estimate spread | COPY + SELECT + NOISE | L | Y | S |
| ST009 | Regression to Mean | Unusually extreme traits are pulled back toward the population mean | FEEDBACK + SMOOTH | L | Y | S |
| ST010 | Outlier Reject | Ignores sensor values too far from the median | RANK + THRESH + CUT | L | Y | S |
| ST011 | Moving Average Window | Smooths a signal over the last n values | ACCUM + SMOOTH | L | Y | S |
| ST012 | Exponential Smoothing | Smooths with a decaying memory | SMOOTH + DECAY | L | Y | S |
| ST013 | Central Limit Blur | Summing many small random effects tends to a smooth bell | NOISE + ACCUM | L | Y | S |
| ST014 | Copula Dependence Tie | Two parts' random choices are tied in the tails | COUPLE + NOISE | M | A | S |
| ST015 | Monte Carlo Probe | Throws many random probes and averages outcomes | NOISE + ACCUM | M | Y | S |

### astronomy & cosmology (AS, 12)

Orbits, tides, collapse and expansion at creature scale.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| AS001 | Orbital Resonance Lock | Two orbiting parts lock into a ratio | COUPLE + OSC + ATTRACT | M | Y | S |
| AS002 | Tidal Lock | Spin synchronises with its orbit so one face always points inward | COUPLE + ROTATE | L | Y | S |
| AS003 | Tidal Stretch Spaghettify | Body stretched along the line to a heavy neighbour and compressed across | SCALE + SENSE | M | Y | S |
| AS004 | Roche Limit Break-up | Body that comes too close breaks into a ring | THRESH + SPLIT + ROTATE | M | Y | S |
| AS005 | Accretion Disc Spiral | Free matter spirals around a heavy core and heats up | ATTRACT + ROTATE + DECAY | M | Y | S |
| AS006 | Event Horizon Trap | Anything inside a radius cannot leave | THRESH + ATTRACT + PHASE | M | Y | S |
| AS007 | Hawking Evaporate | Core loses mass over a very long time as faint emission | EMIT + DECAY | L | Y | S |
| AS008 | Gravitational Slingshot | Speed is gained passing a moving attractor | SENSE + ATTRACT + DRIVE | L | A | S |
| AS009 | Hubble Expansion Stretch | Distances between distant parts grow proportionally | SCALE + TRANSLATE | L | Y | S |
| AS010 | Supernova Core Bounce | Implosion bounces and blasts the outer layers away | SCALE + EMIT + DRIVE | M | Y | S |
| AS011 | Pulsar Beacon Sweep | Narrow beam sweeps in a periodic lighthouse pattern | ROTATE + EMIT + COLOR | L | Y | SA |
| AS012 | Redshift Fade | Colour shifts toward red as parts recede | COLOR + SENSE | L | Y | V |

### geology & earth science (GE, 12)

Erosion, faults, eruptions, strata and slow geological build-up.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| GE001 | Tectonic Subduct | Edge of one layer slides under a neighbour and sinks | SHEAR + TRANSLATE + FOLD | M | Y | S |
| GE002 | Fault Slip Quake | Stored strain suddenly releases as a jerk along a line | ACCUM + THRESH + SHEAR | M | Y | S |
| GE003 | Erosion Carve | Flow cuts channels into a surface proportional to slope | SENSE + CUT + DRIVE | M | Y | S |
| GE004 | Sediment Deposit | Layers build up where flow slows | ABSORB + GROW | L | Y | S |
| GE005 | Stratified Bands | Body shows banded layers | COPY + COLOR + SHEAR | L | Y | SA |
| GE006 | Volcanic Vent Eruption | Pressure accumulates below a cap then erupts with debris | ACCUM + THRESH + EMIT | M | Y | S |
| GE007 | Stalactite Drip Growth | Slow drips build a hanging spike over time | ABSORB + GROW + DRIVE | L | Y | S |
| GE008 | Avalanche Slump | Material slides when a slope exceeds its angle of repose | THRESH + SHEAR + CA | L | Y | S |
| GE009 | Dune Migration | Ridge profile advances downwind | DRIVE + TRANSLATE + SHEAR | L | Y | S |
| GE010 | Geode Hollow Crystal | Hollow with crystals growing inward | CUT + GROW + SYMMETRIZE | M | Y | S |
| GE011 | Magma Convection Swirl | Hot rises and cool sinks in a lazy overturn | DRIVE + ROTATE + DAMP | L | Y | S |
| GE012 | Permafrost Heave | Repeated freezing pushes the surface into mounds | ACCUM + GROW + THRESH | L | Y | S |

### computer graphics & animation (CG, 16)

Rigging, blending, procedural noise and animation principles.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| CG001 | Skeletal Rig Bend | Body is a chain of joints and each joint rotates the child | ROTATE + BEND | M | Y | S |
| CG002 | Skinning Blend Weights | Skin follows nearby bones in proportion to weights | BLEND + SENSE | M | Y | S |
| CG003 | Inverse Kinematics Reach | Chain of joints bends so tip reaches a sensed target | SENSE + BEND + FEEDBACK | M | A | S |
| CG004 | Morph Target Blend | Mixes weighted stored body shapes | BLEND + COPY | L | Y | S |
| CG005 | Subdivision Smooth Surface | Coarse mesh is refined into a smooth surface | SMOOTH + SPLIT | M | A | S |
| CG006 | Displacement Noise Map | Surface is displaced by a noise field | NOISE + TRANSLATE | M | A | S |
| CG007 | Normal Map Bump | Surface looks bumpy without changing geometry | SHARPEN + COLOR | L | Y | V |
| CG008 | Perlin Flow Field | Creature drifts along a smooth noise vector field | NOISE + SMOOTH + DRIVE | L | A | S |
| CG009 | Voxel Block Quantise | Body snaps to a blocky grid | QUANT | L | Y | S |
| CG010 | Metaball Merge | Nearby blobs blend into a single smooth surface | SENSE + MERGE + SMOOTH | M | A | S |
| CG011 | Particle Emitter Plume | Emits a stream of particles with random velocity and lifetime | EMIT + NOISE + DECAY | M | Y | S |
| CG012 | Motion Blur Smear | Moving parts are smeared along their motion path | SMOOTH + DELAY + COLOR | L | Y | V |
| CG013 | Squash and Stretch | Body stretches along motion and squashes on impact keeping volume | SCALE + SENSE | L | Y | S |
| CG014 | Anticipation Wind-Up | A small opposite move precedes the main action | DRIVE + REFLECT + DELAY | L | Y | S |
| CG015 | Follow Through Overshoot | Loose parts continue and settle after the body halts | DELAY + FEEDBACK + OSC | L | Y | S |
| CG016 | Easing Curve Smoothstep | Replaces linear motion with ease in and ease out | SMOOTH + QUANT | L | Y | S |

### cryptography (CR, 10)

Hash and cipher-like scrambling used as cheap non-linear mixing and commitments.

| id | name | effect | core verbs | $ | int | type |
|---|---|---|---|---|---|---|
| CR001 | Hash Avalanche Scramble | Any small change in a gene scrambles half its expression | SCRAMBLE + FEEDBACK | L | Y | S |
| CR002 | Feistel Round Swap | Halves of the body are swapped with a mixed copy each round | SCRAMBLE + SPLIT + MERGE | L | Y | S |
| CR003 | S-Box Substitute | Each value is replaced by a table lookup | SCRAMBLE + SELECT | L | Y | S |
| CR004 | Diffie-Hellman Shared Secret | Two creatures derive a shared key from public tokens | EXCHANGE + SCRAMBLE | M | N | S |
| CR005 | Merkle Tree Seal | Each part is hashed into a parent hash, so any change is detected at the root | SCRAMBLE + MERGE + COMPRESS | M | Y | S |
| CR006 | Commit Reveal Lock | Creature locks a choice with a hash and reveals later | SCRAMBLE + DELAY | L | Y | S |
| CR007 | Proof of Work Grind | Spends energy on a brute-force search before an action is allowed | NOISE + DECAY + THRESH | M | Y | S |
| CR008 | Zero-Knowledge Handshake | Shows it holds a secret without exposing it | SCRAMBLE + SENSE + SELECT | M | N | S |
| CR009 | Linear Feedback Shift Rotor | Cheap repeatable pseudo-random bit stream | SCRAMBLE + DELAY | L | Y | S |
| CR010 | Salt Diversify | Individual random tag makes identical genomes act differently | NOISE + SCRAMBLE | L | Y | S |

## 8. What to measure before believing any of this

1. **Legality soak**: random 16-bit verb words for 10^9 steps, expect zero faults and energy conserved to ledger precision.
2. **Identity check**: every verb with a = 0 leaves state bit-identical.
3. **Inverse check**: operator then its inverse returns within quantisation tolerance; report the error per operator.
4. **Local-verb silence**: with no neighbours, every local verb must leave state unchanged.
5. **Emergence checks, no operator hard-coded**: engulf events (contained-object count), flock polarisation order parameter, mill detection (angular momentum of group), bud-and-separate counts, fusion counts. Compare seeded evolved populations against a shuffled-genome control.
6. **Cost audit**: measure ns per word and per local query; replace the L/M/H guesses with numbers.
7. **Visual-only audit**: confirm toggling the viewer's shadow pass does not change the replay hash.
8. **Open-endedness**: novelty and unique-behaviour counts over time; expect plateau, not unlimited growth, unless shown otherwise.
