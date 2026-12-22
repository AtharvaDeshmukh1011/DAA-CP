# TSP: Exact & Approximate Algorithms

![tests](https://github.com/AtharvaDeshmukh1011/DAA-CP/actions/workflows/tests.yml/badge.svg)

A DAA course project on the Travelling Salesperson Problem: four algorithms
implemented in C++, driven by an interactive GUI that animates each
algorithm's actual step-by-step execution rather than just showing a final
answer.

- **Exact**: Brute Force (O(n!)), Held-Karp Dynamic Programming (O(n²·2ⁿ))
- **Approximate**: Nearest Neighbor (O(n²)), Greedy Edge (O(n² log n))

## Algorithms at a glance

| Algorithm        | Type        | Time        | Space     | Idea                                                        | GUI limit |
|------------------|-------------|-------------|-----------|-------------------------------------------------------------|-----------|
| Brute Force      | Exact       | O(n!)       | O(n)      | Try every permutation, keep the shortest                    | n ≤ 10    |
| Held-Karp (DP)   | Exact       | O(n²·2ⁿ)    | O(n·2ⁿ)   | Best path through each subset ending at each city           | n ≤ 20    |
| Nearest Neighbor | Approximate | O(n²)       | O(n)      | Always walk to the closest unvisited city                   | none      |
| Greedy Edge      | Approximate | O(n² log n) | O(n²)     | Add shortest edges first, skip ones that close a cycle early or give a city degree > 2 | none |

## Project structure

```
cpp/
  include/exact/     brute_force.hpp, held_karp.hpp
  include/approx/    nearest_neighbor.hpp, greedy_edge.hpp
  include/           lower_bound.hpp (MST bound), step_emitter.hpp, tsp_types.hpp
  src/solver.cpp     CLI entry point, streams JSON steps
  tests/             correctness tests
gui/
  app.py             CustomTkinter window and controls
  canvas_view.py     drawing cities, edges, arrows, distances
  solver_bridge.py   runs solver.exe and reads its output
docs/
  TSP_Guide.docx           beginner's guide to the project
  TSP_Research_Paper.docx  write-up of the algorithms and results
  TSP_Presentation.pptx    project slides
  ppt_build/               scripts that build the slides and GUI screenshot
```

## Why it's built this way

The GUI (`gui/`) never reimplements the algorithms — it spawns the real C++
binary and animates the execution trace it streams back. One source of
truth for correctness (C++, covered by `cpp/tests/`), one place for visuals
(Python/CustomTkinter). See `cpp/src/solver.cpp` for the exact streaming
protocol.

Approximate algorithms are also scored against an MST-based lower bound
(`cpp/include/lower_bound.hpp`) — for metric TSP the optimal tour is always
≥ the MST weight, so this gives a rigorous quality bound even for instances
too large for an exact algorithm to solve.

## Requirements

- A C++17 compiler such as `g++` (MSYS2 / MinGW on Windows)
- Python 3.9 or newer for the GUI
- `customtkinter` (installed from `gui/requirements.txt`)

## Build

Requires a C++17 compiler (tested with `g++`). No `cmake`/`vcpkg` needed.

```
cd cpp
./build.sh        # or build.bat on plain cmd
```

This produces `cpp/bin/solver.exe` and `cpp/bin/test_correctness.exe`.

Run the correctness tests:

```
cpp/bin/test_correctness.exe
```

The tests check that every algorithm returns a valid tour, that Brute Force
and Held-Karp agree, that approximate tours are never shorter than the
optimum or the MST lower bound, and edge cases such as empty input,
duplicate cities and tied edges.

GitHub Actions runs the same build and tests on Linux and Windows for every
push, and checks that the GUI Python files compile.

Or build and test in one step with `cpp/run_tests.sh` (or `cpp\run_tests.bat`).

## Run the GUI

```
pip install -r gui/requirements.txt
python gui/app.py
```

Click the canvas to place cities (or use "Generate Random"), pick an
algorithm, and hit Run. Brute Force and Held-Karp are capped at n≤10 and
n≤20 respectively since they're exact/exponential; the GUI shows this and
refuses to run past the cap. Check "Instant result" to skip the animation
for large instances. Press Enter to run and Escape to stop. Right-click a city to remove it.
The Copy button next to Run History puts the history on the clipboard.
Save Cities writes the map to a text file in the same format the solver reads,
and Load Cities opens one again, so you can rerun a map or pipe it straight
into `solver.exe`. A saved file looks like this:

```
3
120.00 80.50
400.25 310.00
220.00 500.75
```

City 0 is labelled "start": every tour begins and ends there.

The Run History box shows each run's length divided by the MST lower bound
(`/LB`). A value close to 1 means the tour is near optimal.

## Step format

Each algorithm prints its own kind of `"type":"step"` line:

| Algorithm        | Fields                                          |
|------------------|-------------------------------------------------|
| Brute Force      | `path`, `best_len`, `best_path`, `improved`     |
| Held-Karp        | `subset`, `last`, `cost`                        |
| Nearest Neighbor | `from`, `to`, `dist`, `path_so_far`             |
| Greedy Edge      | `edge`, `dist`, `accepted`                      |

Add `quiet` after the algorithm name to skip the steps and print only the
final line.

## Keyboard shortcuts

| Key         | Action                     |
|-------------|----------------------------|
| Enter       | Run                        |
| Escape      | Stop                       |
| Ctrl+R      | Generate a new random map  |
| Ctrl+S      | Save cities                |
| Ctrl+O      | Load cities                |
| Ctrl+I      | Toggle instant result      |
| Delete      | Clear all cities           |
| Right-click | Remove the nearest city    |

## Troubleshooting

- **"solver.exe not found"** in the GUI: build the C++ code first (see Build).
- **GUI won't start**: it needs Python 3.9 or newer and `customtkinter`.
- **Brute Force / Held-Karp refuse to run**: they are capped at 10 and 20 cities.

## Solver CLI (used internally by the GUI, also runnable standalone)

```
echo "5
0 0
10 0
10 10
0 10
5 5" | cpp/bin/solver.exe nearest_neighbor
```

Short names work too: `bf`, `hk`, `nn`, `ge`. Run `solver.exe --help` for usage or `solver.exe --version` for the version.

Prints one JSON line per algorithm step, ending with a `"type":"done"` line
containing the final tour, length, timing, and lower bound. If something
goes wrong (bad input, unknown algorithm, too many cities for an exact
algorithm) it prints one `{"type":"error","message":"..."}` line instead and
exits with code 1. A successful run exits with code 0.

For the example above, the last line looks like this:

```
{"type":"done","algo":"nearest_neighbor","n":5,"tour":[0,4,1,2,3],"length":44.14213562,"time_ms":0.06,"lower_bound":28.28427125}
```
