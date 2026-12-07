# Graph: mean packet delay vs network load, one curve per priority class (Weighted config).
# Usage (from lte_sched/):  python plot_delay.py
import glob
import re
import statistics
from collections import defaultdict

import matplotlib.pyplot as plt

# Users per class, same as the weights in omnetpp.ini [Config Weighted].
CLASSES = {"HP (W=8)": range(0, 2), "MP (W=2)": range(2, 7), "LP (W=1)": range(7, 10)}

# delays[load][class] = list of class means, one per seed
delays = defaultdict(lambda: defaultdict(list))
# CHANGE: the simulation settings are read from the result files, to be displayed on the graph.
settings = None   # settings that must be the same in all runs
send_ia = {}      # sendIaTime for each load

for path in glob.glob("results/Weighted-*.sca"):
    load, user_mean, current = None, {}, None
    par = {}  # CHANGE: module parameters and ini options of this run
    with open(path) as f:
        for line in f:
            if line.startswith("itervar load "):
                load = float(line.split()[2])
            # CHANGE: keep the "par <module> <name> <value>" and "config <name> <value>" lines.
            if line.startswith("par "):
                _, module, name, value = line.split(maxsplit=3)
                par[module.replace("RadioSch2.", "") + "." + name] = value.strip()
            elif line.startswith("config "):
                _, name, value = line.split(maxsplit=2)
                par[name] = value.strip()
            m = re.match(r'statistic \S+ "delay user (\d+)"', line)
            if m:
                current = int(m.group(1))
            elif line.startswith("statistic"):
                current = None
            elif current is not None and line.startswith("field mean "):
                user_mean[current] = float(line.split()[2]) * 1000  # s -> ms
    assert load is not None and len(user_mean) == 10, f"unexpected content in {path}"
    for name, users in CLASSES.items():
        delays[load][name].append(statistics.mean(user_mean[u] for u in users))
    # CHANGE: stop if old and new result files are mixed, because the graph would be wrong.
    run_settings = {
        "users": par["scheduler.gateSize"],
        "channels": par["scheduler.nrOfChannels"],
        "period": par["scheduler.schedulingPeriod"],
        "packets": par["user[0].generator.nrPackets"],
        "max_sim": float(par["user[0].generator.maxSimTime"].removesuffix("s")),
        "warmup": par["warmup-period"],
        "seeds": par["repeat"],
        "weights": [int(par[f"user[{u}].weight"]) for u in range(10)],
    }
    assert settings in (None, run_settings), f"{path} was run with other settings, rerun all the simulations"
    settings = run_settings
    send_ia[load] = float(par["user[0].generator.sendIaTime"].removesuffix("ms"))

loads = sorted(delays)
# CHANGE: wider figure, with room on the right for the settings box.
plt.figure(figsize=(11, 5.5))
for name in CLASSES:
    means = [statistics.mean(delays[l][name]) for l in loads]
    stdev = [statistics.stdev(delays[l][name]) for l in loads]
    plt.errorbar(loads, means, yerr=stdev, marker="o", capsize=4, label=name)
    print(name, " ".join(f"load {l}: {m:.3f} ms" for l, m in zip(loads, means)))

plt.xlabel("Network load")
plt.ylabel("Mean packet delay (ms)")
# CHANGE: shorter title, the settings are now in the box.
plt.title("WRR scheduler: delay per priority class, bursty traffic")
plt.xticks(loads)
plt.grid(alpha=0.3)
plt.legend()
# CHANGE: box with all the settings of the simulation.
s = settings
box = ["Simulation settings", "",
       "Scheduler: Weighted Round Robin", "  p[i] = W[i] x time since last served",
       f"Channels (nrOfChannels): {s['channels']}",
       f"Scheduling period: {s['period']}",
       f"Users (usersCount): {s['users']}"]
for name, users in CLASSES.items():
    weights = sorted({s["weights"][u] for u in users})
    box.append(f"  {name[:2]}: users {users[0]}-{users[-1]}, weight {', '.join(map(str, weights))}")
box += [f"Packets per burst (nrPackets): {s['packets']}",
        "Time between bursts: exponential,", "  mean (sendIaTime):"]
box += [f"  load {l}: {send_ia[l]:.2f} ms" for l in loads]
box += [f"Stop time (maxSimTime): {s['max_sim']:.2f} s", f"Warm-up: {s['warmup']}",
        f"Runs per load (seeds): {s['seeds']}", "Error bars: +/- 1 std. deviation"]
plt.gca().text(1.03, 1, "\n".join(box), transform=plt.gca().transAxes, va="top", fontsize=9,
               bbox=dict(boxstyle="round", facecolor="whitesmoke", edgecolor="gray"))
plt.tight_layout()
# CHANGE: new file name, so the old graph (30 channels, 1 packet) is kept.
plt.savefig("results/delay_vs_load_burst.png", dpi=150)
print("saved results/delay_vs_load_burst.png")
