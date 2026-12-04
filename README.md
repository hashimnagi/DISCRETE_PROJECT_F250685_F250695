# Discrete Structures Project — Propositional Logic & Graph Theory

A menu-driven C++ console project implementing core **Discrete Structures** algorithms from scratch without relying on STL containers (`<vector>`, `<algorithm>`). The project is divided into two main modules: a **Propositional Logic & Inference System** and a **Graph Theory Analyzer**.

---

## Project Members

| Roll Number | Name |
| :--- | :--- |
| **F250685** | *MUHAMMAD HASHIM* |
| **F250695** | *UZWA SHAHID* |

**Repository:** `https://github.com/hashimnagi/DISCRETE_PROJECT_F250685_F250695`

---

## Key Features

### 1. Propositional Logic & Inference System
Built with a custom recursive-descent expression parser supporting up to 4 propositional variables (`p`, `q`, `r`, `s`) and full operator precedence (`()`, `!`/`~`, `&`, `|`, `->`, `<->`):

* **Truth Table Generation & Classification:** Evaluates built-in or custom compound propositions across all $2^n$ combinations and classifies them as a **Tautology**, **Contradiction**, or **Contingency**.
* **Logical Equivalence & De Morgan's Verification:** Compares any two propositions $P$ and $Q$ across all truth assignments and lists every counterexample where $P \neq Q$.
* **Normal Forms (DNF & CNF):** Automatically constructs **Disjunctive Normal Form** (sum of minterms) and **Conjunctive Normal Form** (product of maxterms), handling tautology and contradiction edge cases.
* **Rules of Inference & Argument Validity:** Validates multi-premise arguments by evaluating $(P_1 \wedge P_2 \wedge \dots \wedge P_k) \rightarrow C$ and reporting counterexample assignments for invalid arguments.

### 2. Graph Theory Analyzer
Built using fixed-size adjacency matrices (`MAXV = 30`) with two built-in test graphs plus custom undirected graph input:

* **Bipartite Check & Odd-Cycle Repair:** Uses BFS 2-coloring to determine bipartiteness, prints the two partition sets when bipartite, or extracts an exact odd-cycle witness and lets the user subdivide cycle edges until the graph becomes bipartite.
* **Hamiltonian Path & Circuit Analysis:** Uses backtracking DFS to find Hamiltonian paths and circuits, diagnoses structural barriers (disconnected components, vertices of degree $< 2$, bridges, odd vertex count, or unequal bipartite partitions), and supports interactive edge additions while preserving bipartiteness.
* **Weighted Graph & Kruskal's MST:** Assigns weights to graph edges, connects separate components if needed, sorts edges with a custom insertion sort, and runs **Kruskal's Algorithm** using Disjoint Set Union (path compression + union by rank) with step-by-step `ACCEPTED` / `REJECTED (cycle)` decisions and total MST weight.

---

## Suggested Repository Structure

```text
DISCRETE_PROJECT_F250685_F250695/
├── Question1_Logic/
│   ├── LogicSystem.h       # Function declarations and constants
│   ├── LogicSystem.cpp     # Parser, truth tables, equivalence, DNF/CNF, inference
│   └── main.cpp            # Main menu and program entry point
├── Question2_Graphs/
│   └── main.cpp            # Main menu and program entry point
|   └── GraphTheory.cpp     # Graph struct, bipartite check, Hamiltonian DFS, Kruskal MST
|   └── GraphTheory.h       # Function declarations and constants
└── README.md
