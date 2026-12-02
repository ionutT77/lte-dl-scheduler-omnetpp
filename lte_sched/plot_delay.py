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

for path in glob.glob("results/Weighted-*.sca"):
    load, user_mean, current = None, {}, None
    with open(path) as f:
        for line in f:
            if line.startswith("itervar load "):
                load = float(line.split()[2])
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

loads = sorted(delays)
for name in CLASSES:
    means = [statistics.mean(delays[l][name]) for l in loads]
    stdev = [statistics.stdev(delays[l][name]) for l in loads]
    plt.errorbar(loads, means, yerr=stdev, marker="o", capsize=4, label=name)
    print(name, " ".join(f"load {l}: {m:.3f} ms" for l, m in zip(loads, means)))

plt.xlabel("Network load")
plt.ylabel("Mean packet delay (ms)")
plt.title("WRR scheduler: delay per priority class (10 users, 30 RBs, 5 seeds)")
plt.xticks(loads)
plt.grid(alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig("results/delay_vs_load.png", dpi=150)
print("saved results/delay_vs_load.png")
