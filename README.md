# City Route Finder – DSA Mini Project

Demonstrates how a road network can be modeled using the **Graph** data structure
(weighted undirected graph stored in an adjacency matrix) to compute the shortest
route using **Dijkstra's Algorithm** and discover reachable cities using
**Breadth-First Search (BFS)**.

## How to run

1. Open this folder in VS Code.
2. Double-click `index.html`, or right-click it and choose **Open with Live Server**
   (if you have the Live Server extension).
3. To run the C implementation directly in a terminal:

```bash
gcc city_route_finder.c -o city_route_finder
./city_route_finder
```

No installation, internet connection, or build step is needed for the web demo.

## Files

| File                  | Purpose                                                      |
|-----------------------|--------------------------------------------------------------|
| `index.html`          | Interactive web app: SVG road graph, Dijkstra, BFS, C code   |
| `city_route_finder.c` | Menu-driven C program implementing Graph, Dijkstra, and BFS  |
| `README.md`           | Project documentation and usage guide                        |

## How it works

Two core structures maintain the road map (up to `MAX = 10` cities, with `INF = 9999` denoting no direct road):

- `city[10]` – stores the names of added cities
- `graph[10][10]` – weighted adjacency matrix storing road distances in km

| Action          | Steps                                                                                    |
|-----------------|------------------------------------------------------------------------------------------|
| Add City        | Saves city name in `city[n]` and initializes its matrix row/column to `INF` (`0` on diagonal) |
| Add Road        | Updates symmetric edges `graph[i][j] = graph[j][i] = d` for positive distance `d`        |
| Shortest Route  | Executes Dijkstra's algorithm (`O(V^2)`) and traces `parent[]` back to print the path    |
| Reachable (BFS) | Traverses connected cities from starting city `s` using a FIFO queue                     |

## Try this in the demo

1. Click **Mysuru → Hyderabad** under Quick Examples to highlight the shortest path (`715 km`).
2. Click **Step by step** to watch `dist[]`, `visited[]`, and `parent[]` update at each iteration.
3. Click **BFS from Mysuru** to view the Breadth-First Search visit order (`1`, `2`, `3`, `4`).
4. Add a new city (such as `Pune`) and add a road to `Goa` to update the live adjacency matrix.

## Team Members

- **Praveen Kumar Saini** (`1AX25CS106`)
- **Prashant Singh Shekhawat** (`1AX25CS102`)
- **Pradeep Thagunna** (`1AX25CS097`)
- **Pavanraj K Sheregar** (`1AX25CS091`)

## Git Branching Demonstration
This update demonstrates Git branching and version control.
