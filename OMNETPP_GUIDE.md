# OMNeT++ 6.5 — how to open, build and run anything

Your setup (checked 2026-12-02):

- OMNeT++ is installed and built in `C:\omnetpp-6.5.0`.
- The IDE workspace is `C:\omnetpp-6.5.0\samples`. It contains the samples plus INET 4.7.0.
- The project code lives in this repo: `C:\Users\Ionut\Desktop\sem1_an4\cad\lte-dl-scheduler-omnetpp`.

---

## 1. Open OMNeT++

**Recommended way:**

1. Double-click `C:\omnetpp-6.5.0\mingwenv.cmd`. A bash shell opens with OMNeT++ on the PATH.
2. Type `omnetpp` and press Enter. The IDE starts.
3. If it asks for a workspace, choose `C:\omnetpp-6.5.0\samples` (the one you already use). Tick "Use this as default" so it stops asking.

**Shortcut:** right-click `C:\omnetpp-6.5.0\ide\opp_ide.exe` → *Send to → Desktop (create shortcut)*. Opening the IDE this way also works. Use the `mingwenv.cmd` shell whenever you run things from the command line (section 5).

**First-time tip:** INET 4.7.0 is in your workspace but this project doesn't use it, and building it takes a long time. Right-click `inet-4.7.0` → **Close Project**. You can reopen it any time. The "75 warnings" in the Problems view come from samples and INET, not from your code. Ignore them.

---

## 2. Run an existing project (samples, or a project someone gives you)

**Sample from the workspace** (aloha, fifo, tictoc...):

1. In **Project Explorer**, if the folder icon is closed, right-click it → **Open Project**.
2. Right-click the project → **Build Project**. Wait until the Console view shows `Build Finished`. (Don't use Ctrl+B: it is "Build All" and builds every open project, INET included.)
3. Right-click `omnetpp.ini` inside the project → **Run As → OMNeT++ Simulation**.
4. The Qtenv window opens (section 4).

**Project folder from somewhere else** (a colleague's project, a git clone):

- If the folder already has `.project`, `.cproject` and `.oppbuildspec` files, use **File → Import → General → Existing Projects into Workspace**. Browse to the folder, leave **"Copy projects into workspace" unticked** so you keep editing the original, then **Finish**.
- If it's only `.ned/.cc/.h/.ini` files (like `Source files-20261119/`), create a project for it (section 3).

---

## 3. Build and run this project (the teacher's code)

The teacher's files are flat (all files in one folder), like `samples/fifo`. So we make a flat OMNeT++ project inside the repo, which keeps it under git.

### 3.1 Create the project (once)

1. **File → New → OMNeT++ Project**.
2. Project name: `lte_sched`.
3. **Untick "Use default location"**. Location: `C:\Users\Ionut\Desktop\sem1_an4\cad\lte-dl-scheduler-omnetpp\lte_sched`. The path must not contain spaces.
4. **Next**. Template: **Empty project** (the one *without* src/simulations folders). **Finish**.
5. In Windows Explorer, copy **all 15 files** from `Source files-20261119\` into `lte-dl-scheduler-omnetpp\lte_sched\` (`.ned`, `.cc`, `.h`, `omnetpp.ini`).
6. In the IDE, right-click `lte_sched` → **Refresh** (F5). The files appear.

Don't build from `Source files-20261119\` itself: its name contains a space, which breaks the Windows build.

### 3.2 Build

- Right-click `lte_sched` → **Build Project**. Avoid **Ctrl+B**: it means "Build All" and also builds INET and every other open project, which takes 30+ minutes.
- The Console view shows the compiler output. It must end with `Build Finished` and no `error:` lines.
- The result is `lte_sched.exe` (release) or `lte_sched_dbg.exe` (debug) in the project folder. The `out/` folder holds object files and is already in `.gitignore`.
- Compile errors appear in the **Problems** view. Double-click one to jump to the line.

### 3.3 Run with the GUI (Qtenv)

1. Right-click `lte_sched/omnetpp.ini` → **Run As → OMNeT++ Simulation**.
2. Qtenv asks which config to run. Pick **Sched1**.
3. If it asks for a value for `qlp`, type `0`. That's bug #4 in `CODE_CHANGES.md`; once you add `= default(0)` it stops asking.
4. Press **Run** (F5) and watch the messages flow: users → sink, scheduler ↔ users.

Next time, just press the green **Run** button in the toolbar. It reruns the last launch.

### 3.4 After you change code

- **`.cc` / `.h` changed:** right-click `lte_sched` → **Build Project**, then Run again. Qtenv always uses the last build.
- **`.ned` / `.ini` changed:** no rebuild needed, just Run again. Both files are read at startup.
- **Strange errors after renaming or moving files:** **Project → Clean...** → select `lte_sched` → Clean, then build again.

---

## 4. Qtenv (the simulation window) in 60 seconds

| Button | Key | What it does |
|---|---|---|
| Step | F4 | Process one event. Best for following the flow message by message. |
| Run | F5 | Run with animation. |
| Fast | F6 | Run fast, refreshing the screen only occasionally. |
| Express | F7 | Run as fast as possible, almost no screen updates. |
| Stop | F8 | Pause. |
| Rebuild network | — | Restart the run from t = 0 (toolbar icon). |

- **Log panel at the bottom:** shows every `EV << ...` line from your code. That's your `printf` debugging.
- **Double-click a module** (scheduler, `user[0]`, `myqq`) to open it. The inspector on the left shows its fields, e.g. the `queue` and its length.
- **Simulation time** is shown at the top. It's simulated time, not wall-clock time.
- When the run ends (sim time limit, `endSimulation()`, or you close the window), `finish()` runs and results are written to `results/`.

---

## 5. Run from the command line (batch experiments)

Use this for the load sweep (many runs, no GUI). Open the `mingwenv.cmd` shell, then:

```bash
cd /c/Users/Ionut/Desktop/sem1_an4/cad/lte-dl-scheduler-omnetpp/lte_sched

make                                     # build (the IDE created the Makefile in 3.2)
./lte_sched -u Qtenv  -c Sched1          # one run with the GUI
./lte_sched -u Cmdenv -c Sched1          # one run in text mode, no GUI
./lte_sched -c Weighted -q numruns       # how many runs a config expands to
./lte_sched -u Cmdenv -c Weighted -r 0   # run only run #0 of that config
opp_runall -j12 ./lte_sched -u Cmdenv -c Weighted   # all runs, 12 in parallel (you have 12 cores)
```

- **`-u`** picks the interface: Qtenv (GUI) or Cmdenv (text).
- **`-c`** is the `[Config ...]` name from `omnetpp.ini`.
- **`-r`** picks one run number when the config has `${...}` sweeps or `repeat`.
- If the IDE built the debug version, the file is `./lte_sched_dbg` instead.

**Project with no IDE at all** (only files in a folder): run `opp_makemake -f` once in that folder to generate a Makefile, then `make`. Don't do this in a folder the IDE manages, because the IDE writes its own Makefile.

---

## 6. Look at the results

Every run writes to `lte_sched/results/`:

- `*.sca`: scalars, one value per run (e.g. `delay user 0:mean`).
- `*.vec`: vectors, values over time.

**In the IDE:**

1. Double-click a `.sca` file. Accept creating an `.anf` (analysis) file.
2. Open the **Browse Data** tab → **Scalars**. Filter by name, e.g. `delay user*`.
3. Select rows → right-click → **Plot**. Export charts as PNG/SVG for the report.

**From the shell:** export to CSV and plot in Python:

```bash
opp_scavetool export -F CSV-R -o results.csv results/*.sca
```

---

## 7. Debug a crash

- Right-click `omnetpp.ini` → **Debug As → OMNeT++ Simulation**. It builds and starts the debug version under gdb.
- When it crashes, the IDE stops at the line that crashed. The **Variables** view shows the values.
- To stop at a specific line, double-click in the left margin of the `.cc` file to set a breakpoint.

---

## 8. Common errors and what they mean

| Error | Cause / fix |
|---|---|
| `No value for parameter 'x'` | A NED parameter has no `default(...)` and isn't set in the ini. Add one of the two. |
| `Network 'X' not found` | `network =` in the ini doesn't match the `network` name in the `.ned` file (here `RadioSch2`). |
| `Class "X" not found -- perhaps its code was not linked in` | The `.cc` file is missing `Define_Module(X);`, or you didn't rebuild after adding it. |
| `Cannot connect gate` / `gate index out of range` | Gate vector sizes don't match `usersCount` in the `.ned` files. |
| Build fails with odd path errors | Spaces in a path (project, workspace or OMNeT++ folder). |
| Qtenv shows an old behaviour | You forgot to rebuild after a `.cc` change (right-click project → Build Project). |
| `Error: ... no such module type` | A `.ned` file isn't in the project folder, or an `import` line is wrong. |
| IDE build is very slow | Close projects you don't use (INET). Add `C:\omnetpp-6.5.0` and the repo folder to the Windows Defender exclusions. |

---

## 9. Cheat sheet

```text
Open IDE         mingwenv.cmd  →  omnetpp
Build            right-click project → Build Project   (NOT Ctrl+B = Build All)
Run (GUI)        right-click omnetpp.ini → Run As → OMNeT++ Simulation
Rerun            green Run button in the toolbar
Step/Run/Fast    F4 / F5 / F6   (Stop F8)
Batch runs       mingwenv shell → cd project → opp_runall -j12 ./lte_sched -u Cmdenv -c <Config>
Results          results/*.sca → double-click → .anf → Browse Data
Clean build      Project → Clean...
```
