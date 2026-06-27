# Metro Route Planner

A C++ CLI application simulating a metro network of **50 stations** across 4 lines.  
Uses **BFS** for fewest-stop routing and **Dijkstra's algorithm** for fastest travel-time routing.

---

## Features

| Feature | Details |
|---|---|
| Stations | 50 across Red, Blue, Green, Yellow lines |
| BFS | Unweighted shortest path (minimum stops) |
| Dijkstra | Weighted shortest path (minimum travel time) |
| Architecture | Modular: `graph`, `loader`, `cli`, `main` |
| Data loading | Dynamic CSV loading with built-in fallback |
| Performance | Route prediction under 100 ms |
| Output | Path, stop count, travel time via interactive CLI |

---

## Project Structure

```
metro_planner/
├── include/
│   ├── station.h     # Station and Edge structs
│   ├── graph.h       # Graph class (BFS + Dijkstra)
│   ├── loader.h      # CSV loader + default network
│   └── cli.h         # Display utilities
├── src/
│   ├── graph.cpp     # BFS and Dijkstra implementations
│   ├── loader.cpp    # CSV parsing + 50-station network
│   ├── cli.cpp       # Pretty-print path output
│   └── main.cpp      # Interactive CLI loop
├── data/
│   ├── stations.csv  # Station definitions
│   └── edges.csv     # Connections with travel times
├── Makefile
└── README.md
```

---

## Build & Run

### Prerequisites
- g++ with C++17 support (`g++ --version`)
- make

### Compile
```bash
make
```

### Run
```bash
./metro_planner
# or
make run
```

### Clean
```bash
make clean
```

---

## Usage

```
  ┌─────────────────────────────────────┐
  │  1. Route by station name            │
  │  2. Route by station ID              │
  │  3. List all stations                │
  │  4. About                            │
  │  0. Exit                             │
  └─────────────────────────────────────┘
```

**Example session:**
```
Choice: 1
SOURCE station name: Airport
DESTINATION station name: Downtown

  ┌─ BFS — Fewest Stops ──────────────────────────────┐
  │  🚉 [START]  Airport          (Blue Line)
  │         ➜   North Terminal   (Yellow Line)
  │         ➜   Suburbs North    (Yellow Line)
  │         ➜   Orchard          (Yellow Line)
  │         ➜   Garden City      (Yellow Line)
  │  🏁 [ END ]  Downtown         (Yellow Line)
  ├────────────────────────────────────────────────────┤
  │  Stops : 5
  │  Time  : 19 min
  └────────────────────────────────────────────────────┘
```

---

## Custom Network (CSV)

Place your own files in `data/`:

**stations.csv**
```
id,name,line
1,Central Station,Red
...
```

**edges.csv**
```
from_id,to_id,travel_time_minutes
1,2,4
...
```

If either file is missing, the built-in 50-station network loads automatically.

---

## Algorithms

### BFS — Breadth-First Search
- Explores all neighbours level by level
- Guarantees the path with the **fewest stops**
- Complexity: O(V + E)

### Dijkstra's Algorithm
- Priority-queue–based greedy search
- Guarantees the path with the **minimum travel time**
- Complexity: O((V + E) log V)

---

## Adding to GitHub

```bash
cd metro_planner
git init
git add .
git commit -m "Initial commit: Metro Route Planner with BFS and Dijkstra"
# Create a new repo on github.com, then:
git remote add origin https://github.com/YOUR_USERNAME/metro-route-planner.git
git branch -M main
git push -u origin main
```
