# Humunculus

The shape comes from the owner's design study, Humunculus, persistent embodied learning agents (PeerCompute design study 001, version 0.1, 4 November 2026). This tree does not run a browser, a peer network, or a speech stack. What runs is a headless body and a small policy inside the substrate. `ftl demo hume` prints the measurements.

The fast loop is the physics step and the motor command. A router tick is every 6th step, and a slow specialist tick is every 30th. Those dividers sit next to the world scheduler's gears. A slow result carries the epoch and the tick it was built under. The actuator does not read it on the same tick, and a mismatched epoch is dropped. A language hook may write a note. It does not write the force.

An observation is rejected when the schema version is wrong, a required channel is masked off, or a value is not finite or is outside the declared bound. A deadline miss holds the last force for three steps, then returns to neutral. Those steps increment a miss counter and do not increment the skill counter. On the clean suite the miss rate is 0.

The body is a point with a horizontal force and a jump. The jump leaves the ground. The follow task is one-dimensional: a moving target, a wall, velocity retention as the condition that can change. Articulated bodies and a FlyWire specialist are not in this tree.

Identity is an id plus an epoch. The policy gains are hashed with SHA-256. Restoring a checkpoint with the wrong epoch does not apply it. Two agents do not share position. Memory has a working slot, an append-only episode (who is the id, where is x, when is the tick, plus outcome), a semantic weight that points at that episode, and a procedural note of the friction it was fit on. Retrieval is those few slots, not a growing prompt.

The policy is two gains. A grid records the best error so far, which is the learning curve. One run on this machine:

| measurement | value | proposed gate |
| --- | --- | --- |
| reach, 100 unseen episodes, friction 0.95 | 100/100 | ≥ 90 |
| mean stuck steps | 0.010 | report |
| mean wall hits | 0.160 | report |
| policy step p95 | 0.001 us on this VM | ≤ 10 ms |
| deadline misses on that suite | 0 | < 1% |
| seeds where the refit beat the frozen policy on friction 0.6 | 5/5 | 5 |
| reach of the refit policy back on friction 0.95 | 100/100 | retention |

The curve on that fit moved from 0.897 to 0.374 mean distance. The policy hash is printed by the demo; it changes if the gains change. These numbers are from this build VM.

A separate factor-graph step is the decision layer for a two-state, two-action task. Variational free energy is a number. Expected free energy picks approach when the observation says the agent is far. Each evaluation debits ATP into heat on the 11-pool ledger, and the ledger still closes. A workspace softmax picks the highest salience among modules and the probabilities sum to 1. A diagonal Fisher shrinks the weight step, so a protected coordinate moves less than an unprotected one under the same gradient. A two-path trajectory-balance loss falls after gradient steps. A one-unit predictive coder with a local update reduces squared error. A linear JEPA fit on a toy pair of views reduces latent error. None of these is a copy of upstream source.

## Stage ladder

| stage | state |
| --- | --- |
| Fast and slow loops, versioned results, deadline hold | built |
| Observation and policy-step checks | built |
| Point body, force, jump | built |
| Follow, adapt, checkpoint hash, five seeds, 100-episode suite | built, gates above |
| Energy debit on the free-energy step and on policy steps | built |
| Workspace, Fisher memory, GFlowNet loss, local predictive coder | built, small |
| Language model on the actuator path | not built; the hook cannot write the force |
| Articulated or self-designed body | roadmap |
| FlyWire specialist | roadmap |
| Speech, host handoff, browser, WebGPU | not this tree |
| Diagonal SSM follower, grid-fit gains | partial | `src/hume_next.c`. Mean error beats a zero policy on a 40-step ramp. Not a CfC network and not a spiking net |
| Router weight vs fixed-schedule ablation | partial | the trained weight sends novelty 0.9 to slot 2 and the ablation stays on slot 1. One threshold, not option-critic |
| Composed goal that reads a remembered place | partial | with the slot, error to 2.5 is under 0.5; without it the body walks toward 0 |
| CfC trained on the same plant | not kept | 1-state: train 0.2313 vs 0.2148, held-out 0.2962 vs 0.2632, reach 100/100 both. 4-state CfC on harder held-out terrain (friction 0.6, faster target): 1.3572 vs two-gain 0.8548. Not kept |
