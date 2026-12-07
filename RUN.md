# How to run

## GUI (Qtenv)
1. In the OMNeT++ IDE: right-click `lte_sched` → **Build Project** (only after `.cc`/`.h` changes).
2. Right-click `lte_sched/omnetpp.ini` → **Run As → OMNeT++ Simulation**.
3. Pick config **Sched1**, run **#0**.
4. Press **F4** to step one event, or **F7 (Express)** to finish the run. Avoid F5: animating the whole run takes hours.
5. Results: `lte_sched/results/Sched1-#0.sca`.

**Rerun:** click **Rebuild network** (circular arrow) in Qtenv, or the green **Run** button in the IDE.

## Command line (all runs)
Open `C:\omnetpp-6.5.0\mingwenv.cmd`, then:

```bash
cd /c/Users/Ionut/Desktop/sem1_an4/cad/lte-dl-scheduler-omnetpp/lte_sched
make                                                # build
./lte_sched -u Cmdenv -c Sched1 -r 0                # one run
opp_runall -j12 ./lte_sched -u Cmdenv -c Weighted   # all 20 runs (4 loads × 5 seeds)
```

Add `'--*.maxSimTime=5s'` for a quick 5 s test run.

## Graph
After the `Weighted` runs, from `lte_sched/`: `python plot_delay.py` → `results/delay_vs_load_burst.png`.

## Notes
- `.ned` / `.ini` changes need no rebuild; `.cc` / `.h` changes do.
- A run ends at `maxSimTime` = 10000 × `sendIaTime` at load 0.9: about 74 s of simulated time for `Weighted`, 22 s for `Sched1`. Delays are saved only after the 1 s warm-up.
