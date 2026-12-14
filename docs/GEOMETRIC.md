# Geometric layer

Tensors are one product. A creature also turns, reflects, grows, permutes a body plan, tiles a membrane, and stores a binding. v0 puts those in small exact algebras instead of approximating all of them with a matrix. They run on the host as library calls, and the ISA has GP, ROT, PERM, BIND, BNDL, and TILE for the same operations on short values. None of this is a claim that the algebra is free of bits. The coefficients are integers. The bits are the encoding.

## Clifford algebra

`FsaCl2` is Cl(2,0): basis 1, e1, e2, e12, with e1^2 = e2^2 = 1 and e12^2 = -1. The geometric product is the bilinear extension of the blade product: concatenate, swap with a sign, and contract squares. The reverse flips sign by grade as (-1)^{g(g-1)/2}. A rotor sandwich is R v R̃.

The checked identity is a half-turn: e12 * e1 * e21 = -e1. Coefficients are integers. A 90 degree rotor needs √2 and is not in this exact path; it would go through posit16 and is roadmap.

`FsaCl3` is Cl(3,0), eight coefficients, same rules. Dilation by an integer k multiplies a grade-g blade by k^g. A vector (2, 3) and a bivector area 6 become (6, 9) and 54 when k = 3. That is the Hoberman operation in the only sense that stays exact: lengths scale by k, areas by k^2, volumes by k^3. A conformal dilator, with null vectors and hyperbolic functions, is the same geometric idea and is roadmap. 3D PGA motors (translate and rotate as one sandwich) are roadmap; v0's rigid motion is the pose below.

## SE(2) by quarter turns

`FsaPose` is an integer translation plus a heading in {0, 1, 2, 3} quarter turns. Composition rotates the other's translation and adds. Inverse then multiply is the identity, tested. This is the group SE(2) restricted to the rotation subgroup C4, which is why no trig appears. Continuous headings are a posit16 angle on top of this, not instead of it, and are roadmap.

## Permutations

An element is a map of 8 positions, stored as 8 bytes. Multiply, inverse, and a breadth-first search for a word in a generating set are implemented. The demo uses two generators (a 4-cycle on each half), scrambles with a known word of length 4, and the search returns a word of length 4 after expanding 12 states. That is a finite permutation group, not a 3×3 Rubik's cube. The cube group is the same kind of object at a larger order and is roadmap. Programs-as-words means a genome can be a sequence of generator ids; `PERM` applies one generator to an 8-byte state in memory.

## Wang tiles

`fsa_sierpinski_assemble` grows a grid by the attachment rule: the new cell is the XOR of the cell above and the cell above-left, with zeros off the edge, and the origin is 1. The result matches Lucas' criterion, C(y, x) odd iff every bit set in x is set in y, for the tested 16×16. The abstract Tile Assembly Model is Turing-complete; this tile set computes one fractal, which is a counter in disguise (each row is the previous row convolved with [1, 1] over GF(2)). A general aTAM interpreter, with arbitrary glue strengths and a temperature, is roadmap. TILE in the ISA writes one cell of this rule.

## Hyperdimensional memory

Bipolar vectors, entries in {+1, -1}. Bind is elementwise multiply (its own inverse). Bundle is the sign of the sum, and a tie of 0 becomes +1 so the result stays bipolar. Permute is a rotation. The dot product is the similarity.

Unbinding is exact: bind(bind(A, B), A) equals B, and the dot against B is the dimension. The demo checks dimension 256. The same functions take any length; a 10,000-d call is a loop, not a different opcode. The owner's VSA cell (X8) is the native one when the geometry is a plain vector or a torus. Role-filler codebooks and a cleanup memory larger than one bind are roadmap.

## How a creature uses this

The ring forager does not yet carry a pose. The pieces are composable as follows, and only the first is wired into the tick:

- The controller is the layered net in `docs/WORLD.md`.
- A body pose would be an `FsaPose` updated by the same action that steps the ring.
- A genome can be a word in the permutation group; mutation appends a generator, which is always a legal word.
- A membrane can be a tile row. The Sierpinski rule is the demonstration that a tile set computes.
- An episodic trace can be a bound hypervector. Sleep replay would re-bundle those traces. Replay is roadmap.

`ftl demo geom` runs the identities above and returns 0 only if they hold.
