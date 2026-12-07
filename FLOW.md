# App flow

## Modules and files

| Module | Files | Role |
|---|---|---|
| Network | `RadioSch.ned` | Creates the scheduler, the sink and K users, and wires them together. Holds B, TB, load, packets per burst and stop time. |
| User | `user.ned` | Wraps one generator and one queue. Holds the weight W[i]. |
| Generator | `Source.ned`, `Source.cc` | Creates bursts of 8 packets ("job") at random times. |
| Queue | `myQ.ned`, `myQ.cc` | Stores the user's packets and reports its length. |
| Scheduler | `Scheduler.ned`, `Scheduler.h`, `Scheduler.cc` | Every 1 ms, shares the 12 blocks between users (WRR). |
| Sink | `Sink.ned`, `Sink.h`, `Sink.cc` | Receives packets and measures their delay. |
| Settings | `omnetpp.ini` | Number of users, load, weights, run length. |

## Data flow

```
             user[i]
 ┌───────────────────────────────┐
 │ Source ──"job"──► myQ (queue) │──"job"──────────► Sink
 │                    │    ▲     │                (measures delay)
 └────────────────────┼────┼─────┘
              "qInfo" │    │ "cmd"
           (ql_info)  ▼    │ (nrBlocks)
                    Scheduler
```

1. **Source → myQ:** `Source` creates 8 `job` packets at once and sends them to its queue, then waits a random (exponential) time and repeats.
2. **myQ → Scheduler:** after every change, `myQ` sends a `qInfo` message with its length (`ql_info`). The scheduler stores it in `q[i]`.
3. **Scheduler → myQ:** every 1 ms, the scheduler gives out the 12 blocks with WRR. It sends each served user a `cmd` message with `nrBlocks`.
4. **myQ → Sink:** the queue sends up to `nrBlocks` packets (1 packet per block), then reports its new length (step 2).
5. **Sink:** computes delay = arrival time − creation time and adds it to the user's statistics. At the end, `finish()` writes them to `results/*.sca`.

## Parameter flow

`omnetpp.ini` → `RadioSch.ned` (B, TB, load, users) → `Scheduler.ned` (B, TB) and `user.ned` (sendIaTime, nrPackets, maxSimTime, weight) → `Source.ned`.
The scheduler reads each user's `weight` directly from `user[i]` at start.
