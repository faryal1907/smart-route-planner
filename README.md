# 🗺️ Smart Route Planner



## 📌 Problem Statement

Modern urban navigation involves far more than finding the shortest distance between two points. Real-world route planning must account for **traffic congestion**, **road types** (highway vs. local), and **dynamic conditions** that change the effective travel cost of each road segment.

This project implements a **Smart Route Planner** that simulates a GIS-based navigation system. It models a city road network as a **weighted directed graph** and computes the most efficient path using **Dijkstra's Algorithm**, enhanced with a composite cost function that incorporates distance, traffic weight, and road-type priority.

---

## 🎯 Objectives

- Implement an efficient route-finding system using graph-based algorithms
- Incorporate real-world constraints such as traffic congestion and road priority
- Analyse and optimize algorithm performance in terms of **time and space complexity**
- Demonstrate practical application of DSA concepts in solving a GIS engineering problem
- Provide an interactive graphical interface for visualizing routes on a simulated road map

---

## 🏗️ System Architecture

### Conceptual Model

```
Road Network  ──►  Weighted Graph  ──►  Dijkstra's Algorithm  ──►  Optimal Route
   (GIS)             (Adjacency            (Min-Heap Priority           (Visualised
                        List)                   Queue)                   in SFML GUI)
```

### Cost Function

Each edge (road) in the graph carries a composite weight computed as:

```
Cost = (Distance × RoadFactor) + (Traffic × 0.8 × Distance)
```

| Road Type | Road Factor | Effect |
|-----------|-------------|--------|
| `highway` | 0.60 | Fastest — reduces base cost by 40% |
| `main`    | 0.85 | Moderate speed |
| `local`   | 1.30 | Slowest — increases cost by 30% |

Traffic values range from **0.0** (no congestion) to **1.0** (fully congested).

---

## 📁 Project Structure

```
smart-route-planner/
│
├── src/
│   ├── main.cpp          # Application entry point, SFML GUI, interaction loop
│   ├── Graph.h           # Graph, Node, Edge data structures & declarations
│   └── Graph.cpp         # Graph methods: addNode, addEdge, Dijkstra, file loader
│
├── data/
│   └── map.txt           # Road network definition (nodes + edges with weights)
│
├── build/                # Compiled executable output directory
│   └── SmartRoutePlanner.exe
│
├── CMakeLists.txt        # CMake build configuration
└── README.md             # This file
```

### File Descriptions

#### `src/Graph.h` — Data Structures

Defines the core data structures used throughout the project:

```cpp
struct Node  { int id; std::string name; double x, y; };

struct Edge  {
    int to;
    double distance, traffic;
    std::string roadType;
    double getCost() const;   // composite cost formula
};

class Graph  {
    std::vector<Node>               nodes;    // all nodes
    std::vector<std::vector<Edge>>  adjList;  // adjacency list
    ...
    std::pair<std::vector<int>, double> dijkstra(int start, int end) const;
    void loadFromFile(const std::string& filename);
};
```

#### `src/Graph.cpp` — Algorithm Implementation

- **`Edge::getCost()`** — composite cost formula (distance × roadFactor + traffic penalty)
- **`Graph::dijkstra()`** — Dijkstra's algorithm using `std::priority_queue` (min-heap)
- **`Graph::loadFromFile()`** — parses `map.txt` to build the graph at runtime
- **`Graph::getPathAsString()`** — reconstructs and formats the path from predecessor array

#### `src/main.cpp` — Interactive GUI

- Renders the road network using **SFML 3** graphics
- Handles mouse clicks and keyboard events for node selection and route finding
- Colour-codes edges by road type and highlights the computed optimal path

#### `data/map.txt` — Map Definition

Plain-text file that defines the road network. Format:

```
# Comments start with #
N <id> <name> <x> <y>          ← Node definition
E <from> <to> <dist> <traffic> <roadType>  ← Edge definition
```

---

## 🧮 Data Structures & Algorithms Used

### Data Structures

| Structure | Usage in Project |
|---|---|
| **Graph (Adjacency List)** | `std::vector<vector<Edge>>` — stores the road network; O(V+E) space |
| **Min-Heap Priority Queue** | `std::priority_queue` with `greater<>` comparator — drives Dijkstra efficiently |
| **Vector** | Node list, distance array, predecessor array, path reconstruction |
| **String** | Node names, road type tags, status messages |

### Algorithm — Dijkstra's Shortest Path

```
Algorithm Dijkstra(G, source, destination):
  1. Initialise dist[v] = ∞ for all v, dist[source] = 0
  2. Insert (0, source) into min-heap priority queue
  3. While priority queue is not empty:
       a. Pop (cost, u) with minimum cost
       b. If cost > dist[u], skip (stale entry)
       c. For each neighbour v of u:
            newCost = cost + edge(u,v).getCost()
            If newCost < dist[v]:
              dist[v] = newCost
              prev[v] = u
              Push (newCost, v) into queue
  4. Reconstruct path from destination to source using prev[]
  5. Return (path, dist[destination])
```

**Time Complexity:** O((V + E) log V) — where V = vertices, E = edges  
**Space Complexity:** O(V + E) — adjacency list + dist/prev arrays

### Why Dijkstra?

- All edge weights are **non-negative** (distances and traffic penalties are always ≥ 0), which is the key precondition for Dijkstra's correctness
- The **min-heap** ensures we always process the currently cheapest unvisited node first
- The composite cost function makes it act as a **weighted multi-factor** shortest path, not just raw distance

---

## 🖥️ Interactive GUI — How it Works

The application renders the full road map in a live SFML window with the following visual language:

| Visual Element | Meaning |
|---|---|
| **Cyan edge** | Highway road |
| **Gold/Yellow edge** | Main road |
| **Orange edge** | Local road |
| **km label** on edge | Distance in kilometres |
| **t=x.x label** on edge | Traffic congestion level (0=clear, 1=heavy) |
| 🟢 **Green node** | Selected START location |
| 🔴 **Red node** | Selected DESTINATION |
| 🟡 **Gold nodes/edges** | Computed optimal route |
| **Status bar (bottom)** | Full path string + total weighted cost |

### Controls

| Input | Action |
|---|---|
| **Left-click a node** | Select as Start (first click) or Destination (second click) |
| **Press `F`** | Run Dijkstra → compute and highlight optimal route |
| **Press `R`** | Reset all selections and clear path |

---

## 🗺️ Sample Map — Karachi Road Network

The included `data/map.txt` models 7 key areas of Karachi:

```
Nodes: Saddar (0), Clifton (1), Defence (2), Korangi (3),
       North Nazimabad (4), Gulshan-e-Iqbal (5), Malir (6)

Edges (bidirectional):
  Saddar  ↔ Clifton          6.5 km  traffic=0.3  main
  Saddar  ↔ Defence          9.0 km  traffic=0.1  highway
  Clifton ↔ Defence          4.0 km  traffic=0.8  local
  Clifton ↔ Korangi         10.5 km  traffic=0.4  main
  Defence ↔ Korangi          7.0 km  traffic=0.2  highway
  Saddar  ↔ North Nazimabad  5.0 km  traffic=0.6  main
  N.Nzbd  ↔ Korangi         11.0 km  traffic=0.5  local
  Clifton ↔ Gulshan-e-Iqbal  5.5 km  traffic=0.2  main
  Gulshan ↔ Korangi          8.0 km  traffic=0.3  main
  Defence ↔ Malir           12.0 km  traffic=0.4  highway
  Malir   ↔ Korangi          9.5 km  traffic=0.6  main
```

### Example Route Calculation

**Saddar → Korangi:**

| Path | Cost Breakdown | Total |
|------|---------------|-------|
| Saddar → Clifton → Korangi | (6.5×0.85 + 0.3×0.8×6.5) + (10.5×0.85 + 0.4×0.8×10.5) | ~19.7 |
| Saddar → Defence → Korangi | (9.0×0.60 + 0.1×0.8×9.0) + (7.0×0.60 + 0.2×0.8×7.0) | **~11.6** ✅ |
| Saddar → N.Nzbd → Korangi | (5.0×0.85 + 0.6×0.8×5.0) + (11.0×1.30 + 0.5×0.8×11.0) | ~22.7 |

→ The highway route via Defence wins despite being longer in raw distance.

---

## 🔧 Prerequisites

| Tool | Version | Install via |
|---|---|---|
| **MSYS2 MinGW-w64** | Any | [msys2.org](https://www.msys2.org/) |
| **g++** | ≥ 14 | `pacman -S mingw-w64-x86_64-gcc` |
| **SFML** | **3.0.x** | `pacman -S mingw-w64-x86_64-sfml` |
| **CMake** *(optional)* | ≥ 3.10 | `pacman -S mingw-w64-x86_64-cmake` |

> ⚠️ This project uses the **SFML 3** API. Do **not** install SFML 2.x — the event and font APIs are incompatible.

---

## ▶️ How to Build & Run

### Method 1 — Direct g++ (Recommended, no CMake needed)

Open **PowerShell** or **MSYS2 MINGW64 terminal** in the project root and run:

```powershell
# Step 1: Add MinGW to PATH (PowerShell only — not needed inside MSYS2 terminal)
$env:PATH = "C:\msys64\mingw64\bin;" + $env:PATH

# Step 2: Compile
g++ -std=c++17 `
    -I"C:\msys64\mingw64\include" `
    -L"C:\msys64\mingw64\lib" `
    src/main.cpp src/Graph.cpp `
    -lsfml-graphics -lsfml-window -lsfml-system `
    -o build/SmartRoutePlanner.exe

# Step 3: Run (from project root so data/map.txt is found)
.\build\SmartRoutePlanner.exe
```

> 💡 **Important:** Always run from the **project root directory** (`smart-route-planner/`), not from inside `build/`, so the program can find `data/map.txt`.

### Method 2 — CMake

```powershell
$env:PATH = "C:\msys64\mingw64\bin;" + $env:PATH

cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
cd ..
.\build\SmartRoutePlanner.exe
```

### Troubleshooting — Missing DLL error

If you see a *"DLL not found"* error when launching, copy the required runtime DLLs once:

```powershell
Copy-Item "C:\msys64\mingw64\bin\sfml-graphics-3.dll",
          "C:\msys64\mingw64\bin\sfml-window-3.dll",
          "C:\msys64\mingw64\bin\sfml-system-3.dll",
          "C:\msys64\mingw64\bin\libstdc++-6.dll",
          "C:\msys64\mingw64\bin\libgcc_s_seh-1.dll",
          "C:\msys64\mingw64\bin\libwinpthread-1.dll" `
          -Destination "build\"
```

---

## 📊 Algorithm Performance Analysis

| Metric | Value |
|---|---|
| **Time Complexity** | O((V + E) log V) |
| **Space Complexity** | O(V + E) |
| **Graph Type** | Undirected, weighted |
| **Nodes (V)** | 7 (extensible via map.txt) |
| **Edges (E)** | 11 (22 directed, bidirectional) |
| **Heap operations** | At most E insertions → O(E log V) |

The min-heap priority queue ensures that each node is processed in order of its current best known cost, guaranteeing the **globally optimal solution** when all weights are non-negative.

### Edge Cases Handled

- ✅ **Disconnected nodes** — Dijkstra returns cost = -1; GUI displays "No route found"
- ✅ **Same source and destination** — path returns immediately with cost 0
- ✅ **High traffic** — traffic penalty term increases composite cost, routing away from congested roads
- ✅ **Multiple optimal paths** — algorithm naturally selects one; the minimum-cost one is always returned

---

## ➕ Extending the Map

To add new locations, simply edit `data/map.txt` — **no code changes needed**:

```
# Add a new node
N 7 Gulistan_e_Johar 12 7

# Connect it with edges
E 5 7 3.5 0.4 main
E 7 3 6.0 0.3 highway
```

Re-compile and the new node appears on screen automatically. Node positions are derived from the x,y coordinates in the file.

---

## 🔮 Future Enhancements

| Feature | Description |
|---|---|
| **A\* Algorithm** | Heuristic-guided search using Euclidean distance — faster on large maps |
| **Real-time traffic** | Dynamic edge weight updates simulating live congestion changes |
| **Real GIS data** | Load OpenStreetMap `.osm` files for actual city maps |
| **Multiple routes** | Show top-3 alternative paths with cost comparison |
| **Turn-by-turn output** | Print step-by-step navigation instructions to console |
| **Save/Load sessions** | Persist route history using file handling |

---

## 📚 References

1. Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). *Introduction to Algorithms* (4th ed.). MIT Press. — Chapter 24: Single-Source Shortest Paths
2. Sedgewick, R., & Wayne, K. (2011). *Algorithms* (4th ed.). Addison-Wesley. — Chapter 4.4: Shortest Paths
3. SFML Documentation. (2024). *SFML 3.0 API Reference*. https://www.sfml-dev.org/documentation/3.0.0/
4. Dijkstra, E. W. (1959). A note on two problems in connexion with graphs. *Numerische Mathematik, 1*(1), 269–271.

---

*Smart Route Planner — CS-250 DSA Complex Engineering Problem | IGIS–SCEE | BE'24*
