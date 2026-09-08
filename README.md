# MAPD — Real-Time Multi-Agent Pickup and Delivery Heuristics

Source code and data supporting the article
**"Solving Real-Time Distribution of Pickup and Delivery Tasks with Multiple Robotic Agents"**
(J. R. Mouro, A. B. Vieira, H. S. Bernardino).

This repository implements three centralized, decoupled heuristics for the Multi-Agent
Pickup and Delivery (MAPD) problem in real-time settings, together with the benchmark
instances and the result files used in the paper.

## Heuristics

| Name in code | Article | Description |
|---|---|---|
| `NP`  | **NP** — Nearest Pickup       | Baseline: assign the task whose pickup endpoint is closest to the agent. |
| `TTP` | **TTP** — Threshold Task Path | Requires both pickup and delivery paths to meet a Minimum Path Quality Threshold (MPQT). |
| `SDT` | **SDT** — Split Delivery Task | Extends TTP by allowing the delivery to be split at an intermediate waypoint (task fractionation). |

Path quality is `Q(p) = |IP(p)| / |p|`, where `IP(p)` is the ideal path between the
endpoints (ignoring other agents but considering static obstacles), pre-computed with A*.

## Requirements

- A C++17 compiler (`g++`)
- [SFML](https://www.sfml-dev.org/) (used by the rendering utilities) — on Debian/Ubuntu:
  `sudo apt install libsfml-dev`

## Build

From the `mapd/` directory:

```bash
cd mapd
./build.sh
```

This produces the `mapd` executable. The build is a single `g++` invocation listing the
source files (the original NetBeans project is not required).

## Running

```bash
# small-scale instances (500 tasks): 5 maps kiva-{10,20,30,40,50}-500-5
./mapd tp_small [NP|TTP|SDT|*] [map_index]

# large-scale instances (1000 tasks): 5 maps kiva-{100,200,300,400,500}-1000-50
./mapd tp_large [NP|TTP|SDT|*] [map_index]
```

- `[NP|TTP|SDT|*]` selects the heuristic (`*` runs all three).
- `[map_index]` selects a single map (`1`–`5`); `0` (default) runs all maps.
- Large instances take a while to start because the endpoint-to-endpoint ideal paths are
  pre-computed with A* before the simulation begins.

Results are written as CSV to `results/small/` and `results/large/`.

## Repository layout

```
mapd/
  *.h, *.cpp        heuristics, agents, tokens, A* path planning
  build.sh          build script (g++, C++17)
  Instances/
    small/          5 maps (500 tasks) used in the paper
    large/          5 maps (1000 tasks) used in the paper
  results/
    small/, large/  result CSVs backing the paper's tables (NP / TTP / SDT),
                    plus comparison files against the literature
Map/                map/matrix support library
```

## Note on energy

An earlier line of this codebase modeled battery energy and recharging. That constraint is
**not** part of the article studied here, so the energy-capacity checks were neutralized in
the task selectors: agents are always considered energy-fit, matching the paper's setting of
unconstrained, real-time task distribution.

## License

Released under the [MIT License](LICENSE).
