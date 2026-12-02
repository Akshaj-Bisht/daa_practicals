# Design and Analysis of Algorithms Practicals

Compile one C++17 source file at a time from this directory with GCC or MinGW.
Keep `svg_graph.h` and `csv_results.h` beside `12_sorting_comparison.cpp`.
Replace the source filename and executable name for the other practicals.

Linux

```sh
g++ -std=c++17 01_insertion_sort.cpp -o insertion
./insertion
```

Windows PowerShell with MinGW

```powershell
g++ -std=c++17 01_insertion_sort.cpp -o insertion.exe
.\insertion.exe
```

## Sorting practicals

Run an individual sorting program to print its practical results table. It
tests each size from 30 through 100 with 10 random arrays per size. The table
shows the average number of comparisons and the `n log2(n)` reference.
Counting Sort reports average time in nanoseconds. The table is printed in
the terminal.

Each individual sorting source includes a commented-out manual input example.

| Source | Terminal output | Time complexity | Graph filename stem |
| --- | --- | --- | --- |
| `01_insertion_sort.cpp` | Average comparisons | Best O(n), average and worst O(n²) | `insertion_sort` |
| `02_merge_sort.cpp` | Average comparisons | O(n log n) | `merge_sort` |
| `03_heap_sort.cpp` | Average comparisons | O(n) heap construction, O(n log n) worst-case sort | `heap_sort` |
| `04_quick_sort.cpp` | Average comparisons | O(n log n) average for random inputs, O(n²) worst case | `quick_sort` |
| `06_counting_sort.cpp` | Average time in nanoseconds | O(n + k) time, O(k) extra space | `counting_sort_time` |
| `12_sorting_comparison.cpp` | Saved CSV and SVG filenames | Uses the same four comparison sorts | `sorting_comparison` |

Quick Sort uses the last element as the Lomuto pivot. The benchmark command
`quick-randomized` selects a random pivot before each partition and uses the
filename stem `quick_sort_randomized`. Randomized Quick Sort has expected O(n log n) running time
for distinct values. Lomuto partitioning still takes quadratic time on
all-equal arrays in either mode.

Counting Sort uses buckets indexed relative to the smallest value, so negative
values are valid. Use a modest value range because the bucket count
`k = maximum - minimum + 1` determines the allocation size. Its experiment
measures average sorting time in nanoseconds, including bucket allocation.
Timing varies between runs and compiler settings.

### Experiments and graphs

Compile program 12 to generate CSV and SVG files from random inputs. Give it the
name of a sort, or use `all` for the combined graphs.

```sh
g++ -std=c++17 12_sorting_comparison.cpp -o comparison
./comparison insertion
./comparison quick-randomized
./comparison all
```

Other options are `merge`, `heap`, `quick`, and `counting`. With PowerShell,
use `.\comparison.exe insertion` for the insertion experiment. Running
`comparison` with no argument also generates the combined graphs.

For terminal results, add `--terminal`, for example
`./comparison insertion --terminal` or `./comparison all --terminal`.
This tests every integer size from 30 through 100, averages 10 random arrays
per size, and prints the results. Comparison sorts include the `n log2(n)`
reference. Counting Sort reports average time in nanoseconds.

- Each experiment uses 100 distinct sizes spaced roughly evenly from 30
  through 1,000. It averages 10 random arrays per size and plots all 100
  averages. A fixed seed of 42 generates input values from 0 to 999.
- Each comparison counter starts at zero for each sort. An element-value test
  counts even when it evaluates to false. Loop bounds, index checks, swaps and
  assignments are excluded.
- Each experiment saves its averages to a CSV and an SVG using its filename
  stem. Program 12 gives every sort an identical copy of
  each trial array and also writes `sorting_comparison_main.svg` with only
  Insertion Sort, Merge Sort, Heap Sort and the n log₂(n) reference.
- Graphs use solid lines with points for measurements and dashed lines for
  theoretical references. The references plot the mathematical functions
  n log₂(n) and n² directly, without fitting them to the measurements.
- Files appear in the working directory and are overwritten when the experiment
  runs again. To view a graph, open its `.svg` file in a web browser.
  Use the browser’s Print command for a paper or PDF copy.

## Other practicals

For graph inputs, number vertices from `0` to `V - 1`. Examples with input
can be entered as a single line. BFS and DFS both start at vertex `0` of
the same built-in undirected graph, with edges `0–1`, `0–2`, and `1–3`.
They print the data stored at the visited vertices.

| Source | Input | Example input → expected output | Time complexity |
| --- | --- | --- | --- |
| `05_strassen.cpp` | Square matrix order, then both matrices row by row | `2 1 2 3 4 5 6 7 8` → rows `19 22` and `43 50` | O(n^log₂(7)), approximately O(n^2.807) |
| `07_bfs.cpp` | Built-in graph and data | `BFS data: 10 20 30 40` | O(V + E) |
| `08_dfs.cpp` | Same built-in graph and data | `DFS data: 10 20 40 30` | O(V + E) |
| `09_prims.cpp` | `V E`, then E undirected `u v weight` edges | `3 3 0 1 2 0 2 5 1 2 1` → edges `0 1 2` and `1 2 1`, total 3 | O(V²) with an adjacency matrix |
| `10_dijkstra.cpp` | `V E`, then E directed `u v weight` edges, then source | `3 3 0 1 2 0 2 5 1 2 1 0` → distances `0, 2, 3` | O(V²) with an adjacency matrix |
| `11_knapsack.cpp` | Item count, capacity W, then each item as `weight value` | `3 5 2 6 3 10 4 12` → maximum value 16 | O(n(W + 1)) time and space |

Strassen pads to the next power of two and prints the product at the original
size. Use entries small enough for the intermediate calculations to fit in
`long long`. Prim starts at vertex 0 and accepts negative and zero weights.
It reports if the graph is disconnected. Dijkstra accepts nonnegative edge
weights and reports unreachable vertices. Knapsack allows each item at most once.
