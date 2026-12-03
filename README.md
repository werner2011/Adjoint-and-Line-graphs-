# Adjoint and Line Graphs

A C++ implementation of directed adjoint graph recognition, line graph recognition, and reconstruction of a corresponding root digraph from adjacency lists.

This completed academic project explores graph theory, discrete mathematics, graph transformations, and the practical use of data structures in C++.

## Features

- Read directed graphs from text files in adjacency-list format.
- Detect parallel arcs in the input graph.
- Recognize adjoint graphs by comparing sorted successor lists.
- Reconstruct a root digraph from an adjoint graph by identifying arc endpoints.
- Determine whether the input graph is a line graph under the convention described below.
- Display the reconstructed arcs and export the root graph to a text file.

## Mathematical background

Let $H=(V_H,A_H)$ be a directed graph. In its associated adjoint graph $G$, every arc of $H$ corresponds to a vertex of $G$. For two arcs $e_i=(u_i,v_i)$ and $e_j=(u_j,v_j)$, the corresponding vertices are adjacent in $G$ precisely when the end of the first arc is the beginning of the second:

$$
(i,j)\in A_G \iff v_i=u_j.
$$

For example, the following root digraph gives rise to a directed path in its adjoint graph:

```mermaid
flowchart LR
    subgraph H[Root digraph H]
        h1((1)) -->|a| h2((2)) -->|b| h3((3)) -->|c| h4((4))
    end
    subgraph G[Adjoint graph G]
        ga((a)) --> gb((b)) --> gc((c))
    end
```

### Adjoint graph recognition

Let $N^+(u)$ denote the set of successors of vertex $u$. The program checks that the input graph has no parallel arcs and that, for every pair of distinct vertices $u,v$, their successor sets are either disjoint or identical:

$$
N^+(u)\cap N^+(v)=\varnothing
\quad\text{or}\quad
N^+(u)=N^+(v).
$$

If this condition fails, the program rejects the input as an adjoint graph.

### Root digraph reconstruction and line graph recognition

For an accepted graph $G$, the program initially creates one arc with two distinct endpoints for every vertex of $G$. It then identifies endpoints according to the adjacency relations in $G$ and renumbers the resulting vertices consecutively.

Under the convention used in this project, an adjoint graph is classified as a line graph if its reconstructed root digraph has no parallel arcs. Self-loops are permitted; parallel arcs are not permitted in a root digraph used for the line graph classification.

The reconstruction produces one corresponding root digraph, not necessarily a unique root graph. Isolated vertices in a hypothetical original root graph cannot be recovered from its arcs alone.

## Implementation

The program uses the C++ standard library only: `std::vector`, `std::unordered_map`, file streams, string streams, and sorting algorithms.

| Function | Responsibility |
| --- | --- |
| `Czytaj_z_pliku()` | Read the graph and sort successor lists. |
| `wspolny_nastepnik()` | Detect a common successor using two pointers. |
| `Czy1_graf()` | Detect parallel arcs in sorted adjacency lists. |
| `Czy_Adjoint()` | Check the adjoint graph recognition condition. |
| `trans_H()` | Reconstruct the root digraph as a labelled arc list. |
| `konwert_luki_wierzcholki()` | Convert the arc list into adjacency lists. |
| `czy_liniowy()` | Check the reconstructed root digraph for parallel arcs. |
| `Zapisz_do_pliku()` | Export the reconstructed graph to a text file. |

### Computational complexity

Let $n=|V_G|$ and $m=|A_G|$.

- Adjoint recognition uses pairwise comparisons of sorted successor lists. Its worst-case time complexity is $O(n^2+nm)$, excluding the initial sorting of the input lists.
- The endpoint identification step in `trans_H()` scans all $n$ reconstructed arcs for each of the $m$ input arcs, giving $O(nm)$ time for this step.
- Sorting the reconstructed endpoint identifiers adds $O(n\log n)$ time. Hash-map operations are assumed to take constant time on average.
- The graph representation and auxiliary structures require $O(n+m)$ space.

## Repository structure

```text
.
├── README.md
├── ZadAKWB.sln
└── ZadAKWB/
    ├── ZadAKWB.cpp
    ├── ZadAKWB.vcxproj
    ├── ZadAKWB.vcxproj.filters
    ├── GrafG0.txt ... GrafG18.txt
    ├── GrafTest.txt
    ├── 11.txt
    └── *_result.txt
```

The repository includes sample input graphs and selected corresponding output files. The tree above omits Git configuration files and other supporting material for brevity.

## Build and run

### Requirements

- A C++ compiler (GCC or MSVC).
- C++17 is recommended for the commands below.
- No external libraries are required.

Clone the repository from its current GitHub URL, then open the cloned repository directory. Run the following commands from its root.

### Windows — PowerShell (GCC / MinGW-w64)

```powershell
cd ZadAKWB
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion ZadAKWB.cpp -o graphcheck.exe
.\graphcheck.exe
```

### Linux / WSL (GCC)

```bash
cd ZadAKWB
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion ZadAKWB.cpp -o graphcheck
./graphcheck
```

### Visual Studio 2022

1. Open `ZadAKWB.sln`.
2. Select a build configuration, such as `Debug | x64`.
3. Build the solution (`Ctrl+Shift+B`).
4. Run without debugging (`Ctrl+F5`).
5. Enter the path to a graph file. If needed, set the working directory to the `ZadAKWB` project directory.

The program prompts for a file name:

```text
Podaj nazwe pliku z grafem (np. graf.txt):
GrafG5.txt
```

Use a file path without spaces, as the current implementation reads the name using formatted stream extraction.

## Input and output format

The first line specifies the number of vertices. Each subsequent line gives a vertex number, a colon, and its space-separated successors. Vertices are numbered from 1 to $n$. An empty successor list is written as `i:`.

Example input (`example.txt`):

```text
3
1: 2
2: 3
3:
```

The program recognizes this graph as both adjoint and linear, and reconstructs a directed path with four vertices and three arcs. For an accepted graph it writes a file named `example_result.txt` beside the input (for ordinary file names such as those provided in the repository).

**Note:** Existing result files with the same name are overwritten. Run examples on a copy if you want to preserve the original outputs.

## Example: an adjoint graph that is not a line graph

A successful local execution with the supplied `GrafG5.txt` produced the following classification:

```text
WYNIKI:
 Adjoint: TRUE
 Liniowy: FALSE
```

The reconstructed root digraph has 16 vertices and 21 arcs. In particular, arcs labelled 17 and 19 have identical endpoints:

```text
Etykieta | u --> v
-----------------
   17   | 15 --> 16
   19   | 15 --> 16
```

These parallel arcs explain the negative line graph classification. The program reported saving the reconstructed graph to `GrafG5_result.txt`.

| Graph property | Input graph G | Reconstructed root H |
| --- | ---: | ---: |
| Vertices | 21 | 16 |
| Arcs | 33 | 21 |
| Parallel arcs | No | Yes |

## Project status and limitations

This is a completed academic implementation intended for correctly formatted graph instances. A local Windows execution of `GrafG5.txt` confirmed the displayed classification and reconstruction. The repository provides additional sample graphs, but no automated test suite is included.

The current version assumes valid vertex identifiers, complete adjacency lists, and readable input files. It does not provide comprehensive validation of malformed data. Compiler warnings may be reported by strict warning flags. Console messages and source-code identifiers are primarily in Polish.

## Author

Maksymilian Korbik — Bioinformatics student, Poznań University of Technology.

- [GitHub profile](https://github.com/werner2011)
- [Academic portfolio](https://werner2011.github.io/)
