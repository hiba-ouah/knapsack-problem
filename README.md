# knapsack-problem
Implementation and experimental analysis of 0/1 and Fractional Knapsack algorithms.

## 1. Project Overview

This project focuses on solving the **0/1 Knapsack Problem** using different algorithmic approaches. The objective is to implement and compare eight algorithms in terms of execution time, efficiency, and performance across datasets of different sizes.

## 2. Algorithms Implemented

The project implements the following eight algorithms:

### Exhaustive Search
- Recursive Depth-First Search (DFS)
- Iterative Depth-First Search (DFS)
- Breadth-First Search (BFS)

### Dynamic Programming
- Top-Down Dynamic Programming
- Bottom-Up Dynamic Programming

### Greedy Algorithms
- Ratio Greedy
- Highest Value Greedy
- Lowest Weight Greedy

## 3. Datasets

The algorithms are tested using multiple datasets containing different numbers of items.

The datasets include instances with:
- 10 items
- 20 items
- 30 items
- 50 items
- 75 items
- 100 items
- 150 items
- 250 items
- 400 items
- 650 items
- 1000 items
- 1600 items
- 2500 items
- 4000 items
- 10000 items

Each instance contains item weights, item profits, and a knapsack capacity.

## 4. Project Structure

The project contains:
- **main.cpp:** Main program responsible for loading datasets and executing benchmarks.
- **knapsack.h:** Header file containing the main data structures.
- **Algorithm files:** Separate C++ implementations of the eight algorithms.
- **Dataset folders:** Input files used for testing.
- **Benchmark results:** CSV files containing execution times and algorithm results.

## 5. Performance Evaluation

The algorithms are evaluated based on:
- Execution time (milliseconds).
- Solution value.
- Total weight.
- Optimality of the obtained solution.

Each algorithm is executed multiple times, and the average execution time is calculated to provide more reliable comparisons.

Some algorithms have execution or memory limitations depending on the dataset size.

## 6. Statuts possibles d'un résultat

| Statut | Signification |
|---|---|
| `COMPLETED` | L'algorithme a terminé normalement |
| `SKIPPED` | Algorithme non exécuté (trop coûteux, ex: n > 20) |
| `TIMEOUT` | Interrompu en cours (temps limite dépassé) |

---
 ZIDI HADA F README
## 7. Technologies Used

- C++
- Code::Blocks
- GitHub
- Microsoft Excel

