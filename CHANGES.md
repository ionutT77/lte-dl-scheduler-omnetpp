# Changes

The latest changes are marked in the code with a `CHANGE:` comment.

## Latest: bursty traffic (teacher's suggestion)
- `omnetpp.ini`: `nrOfChannels` is 12 instead of 30.
- `RadioSch.ned`: `nrPackets` is 8 instead of 1. With 1 packet at a time, the blocks were enough for everyone at low load and all classes had the same delay. With bursts of 8, two users sending in the same 1 ms need 16 blocks and only 12 exist, so the weights matter even at low load. The average load stays the same.
- `RadioSch.ned`, `user.ned`: new `maxSimTime` = 10000 × `sendIaTime` at load 0.9 (about 74 s for `Weighted`), instead of a fixed 40 s.
- `plot_delay.py`: the graph displays all the simulation settings, read from the result files. It is saved as `delay_vs_load_burst.png`; the old graph is kept.

The sections below describe the first version (30 channels, 1 packet, 40 s).

## RadioSch.ned
- `usersCount` has a default of 3.
- New network parameters: `nrOfChannels` (B = 30), `schedulingPeriod` (TB), `load` and `nrPackets`, all defined in one place.
- The scheduler takes B and TB from the network.
- Each user's `sendIaTime` is computed from the load, using the formula in `Source.cc`.

## user.ned
- New `weight` parameter (W[i]), set per user in the ini.
- `nrPackets` and `sendIaTime` are passed down to the generator.

## Source.ned / Source.cc
- New `nrPackets` and `maxSimTime` (MAX_SiM) parameters.
- Each generation event creates `nrPackets` jobs, each carrying `PacketLength = 1`.
- The simulation ends when `maxSimTime` is reached.
- Times are read in seconds (`doubleValueInUnit("s")`), which fixes delays that came out 1000× too large.

## myQ.ned / myQ.cc
- `qlp` has a default value, so the simulation no longer stops asking for it.
- The queue reads `nrBlocks` before deleting the message and sends at most that many packets, instead of emptying the whole queue.

## Scheduler.ned
- New parameters: `nrOfChannels` (default 30), `maxBlocksPerUser` and `limitByWeight`.

## Scheduler.h / Scheduler.cc
- Lists sized to the number of users replace the fixed arrays of 10.
- New per-user data: weight `W` and last time served `tLast`.
- Queue reports are handled by gate index and the function returns right after `delete`, which fixes a use-after-delete bug.
- One scheduling algorithm for now: Weighted Round Robin. Each block goes to the user with the highest p[i] = W[i] × time since last served (`pickUser`). Allocation stops when all blocks are given or all queues are empty.
- The scheduling period is read in seconds.

## Sink.h / Sink.cc
- Delay statistics are kept per user and for the whole system, and skip the warm-up period.
- `finish()` saves count, mean, min and max delay to the results.

## omnetpp.ini
- `sim-time-limit` is removed; the run ends at `maxSimTime`.
- `cpu-time-limit` is disabled, because it stopped GUI runs before the end.
- New: `warmup-period = 1s`, `repeat = 5` and `nrOfChannels = 30`.
- `Sched1`: 3 users, load 0.5. This replaces the old fixed `sendIaTime = 0.2 ms`.
- New `Weighted` config: 10 users (HP W=8, MP W=2, LP W=1), loads 0.3 to 0.9.
