# Pathfinding Algorithm Visualizer

An interactive pathfinding visualizer built with **C++17** and **raylib**. Explore how BFS, DFS, Dijkstra, and A* navigate the same maze, watch each search unfold, and compare the resulting routes.

## Features

- Four pathfinding algorithms: **Breadth-First Search**, **Depth-First Search**, **Dijkstra**, and **A***.
- Animated exploration and final path visualization.
- Weighted tiles (costs 2–9), impassable walls, a start tile, and a destination tile.
- Interactive maze editor: toggle walls and change tile costs using the mouse.
- Side-by-side comparison of explored cells, move counts, and total path costs.
- Adjustable animation speed, pause/resume, and built-in weighted demo maze.
- Dark-themed raylib desktop UI.

## Screenshots

### Main interface

![Map editor and algorithm selector](assets/screenshots/01-main-interface.png)

An interactive map editor with tile editing, algorithm selection, and a live-results panel.

### A* pathfinding

![A* search visualization and route statistics](assets/screenshots/02-astar-path.png)

A* exploration with the final route highlighted and statistics for explored cells, moves, and total cost.

### Algorithm comparison

![Four-algorithm comparison panel](assets/screenshots/03-algorithm-comparison.png)

Compare BFS, DFS, Dijkstra, and A* on the same map using explored-cell counts, moves, and route costs.

### Weighted grid and Dijkstra

![Weighted terrain demonstrating cost-aware pathfinding](assets/screenshots/04-weighted-dijkstra.png)

Weighted terrain demonstrates why fewer moves do not necessarily mean a cheaper route. Dijkstra and A* avoid expensive tiles to find the lowest-cost path.

## Controls

| Input | Action |
| --- | --- |
| `1`, `2`, `3`, `4` | Run BFS, DFS, Dijkstra, or A* |
| Click an algorithm | Run the selected algorithm |
| Left click a tile | Toggle a wall (except start/end) |
| Right click a tile | Cycle through weighted costs (except start/end/walls) |
| `Tab` / Compare All | Switch between live results and algorithm comparison |
| `Space` | Pause or resume animation |
| `+` / `-` | Increase or decrease animation speed |
| `T` | Toggle weighted demo maze |
| `R` | Reset the current maze to its original layout |
| `C` | Clear search results |

## How the algorithms differ

| Algorithm | Main objective | Weighted costs? |
| --- | --- | --- |
| BFS | Fewest moves (unweighted shortest path) | Does not optimize cost |
| DFS | Find a reachable route | Does not optimize cost or moves |
| Dijkstra | Lowest total path cost | Yes |
| A* | Lowest total path cost using Manhattan-distance guidance | Yes |

Each move enters an adjacent tile in the four cardinal directions. Entering a normal tile costs **1**, while entering a numbered tile costs its digit value (**2–9**). The start has zero initial cost. The Manhattan heuristic is admissible here because every move has a cost of at least 1.

## Download for Windows

**[Download PathfindingVisualizer.exe (Windows)](https://github.com/nunussdev/pathfinding-algorithm-visualizer/releases/download/v1.0.0/PathfindingVisualizer.exe)**

Or download the **[Windows ZIP package](https://github.com/nunussdev/pathfinding-algorithm-visualizer/releases/download/v1.0.0/PathfindingVisualizer-Windows-v1.0.0.zip)** (includes the executable and README).

See the **[v1.0.0 release page](https://github.com/nunussdev/pathfinding-algorithm-visualizer/releases/tag/v1.0.0)** for release notes. Windows may display a SmartScreen warning because the executable is not code-signed.

For newer builds, see the automated [GitHub Actions](https://github.com/nunussdev/pathfinding-algorithm-visualizer/actions/workflows/build-windows.yml) artifacts.

## Build with CMake

Prerequisites: a **C++17 compiler**, **CMake 3.20+**, and **Git**. The provided CMake configuration automatically fetches raylib 5.5 during setup; an internet connection is needed for the initial configuration.

```sh
cmake -S . -B build
cmake --build build --config Release
```

On Windows, the executable is typically `build/Release/pathfinding_visualizer.exe` with multi-config generators, or `build/pathfinding_visualizer.exe` with single-config generators. The exact path depends on the generator.

Alternatively, if you already use the [raylib Quickstart](https://github.com/raylib-extras/raylib-quickstart) project, copy `src/main.cpp` into its `src/main.cpp` and use the Quickstart's existing build task.

## Project structure

```text
pathfinding-algorithm-visualizer/
├── src/
│   └── main.cpp
├── assets/
│   └── screenshots/
│       ├── 01-main-interface.png
│       ├── 02-astar-path.png
│       ├── 03-algorithm-comparison.png
│       └── 04-weighted-dijkstra.png
├── .github/
│   └── workflows/
│       └── build-windows.yml
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Implementation notes

The search algorithms return a `SearchResult` containing their final path, processed-cell count, total route cost, and exploration order. Drawing and animation are handled separately by the raylib interface. This design allows the same algorithm implementations to power both live animations and comparisons.

## Future ideas

- Random maze generation and more board sizes.
- Save/load custom maps.
- Additional heuristics and step-through controls.