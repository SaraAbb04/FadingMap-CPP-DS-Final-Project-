# FadingMap Data Structure Implementation in C++

A custom, zero-dependency C++ implementation of the **`FadingMap<Key>`** data structure. This project does not use STL container adapters or hash tables such as `std::unordered_map` or `std::priority_queue`.

`FadingMap` is designed to maintain keys associated with time-decaying weights, providing fast $O(1)$ access to the highest-weighted ("hottest") key while continuously fading stored weights without incurring expensive full-array traversals.

---

## 📑 Table of Contents
- [Key Features](#-key-features)
- [Architecture & System Components](#-architecture--system-components)
- [Core Mechanism: Global Decay Offset](#-core-mechanism-global-decay-offset)
- [File Structure](#-file-structure)
- [Build & Execution Guide](#-build--execution-guide)
- [Complexity Analysis](#-complexity-analysis)
- [Test Suite & Benchmark Results](#-test-suite--benchmark-results)

---

## 🌟 Key Features

1. **No $O(N)$ Iteration on Decay:** Decrementing weight across all elements via `Tick()` is achieved instantly by incrementing a global offset variable rather than iterating over elements.
2. **Custom Hash Map (`HashMap`):** Built from scratch using separate chaining (`vector<vector<Entry>>`) with automatic rehashing when the load factor exceeds `0.75`.
3. **Custom Max-Heap (`MaxHeap`):** Array-backed binary max-heap featuring recursive `BubbleUp` and `BubbleDown` algorithms, without relying on `std::priority_queue`.
4. **Two-Way Heap-Map Binding:** The hash map stores the current index of each key inside the heap array, enabling $O(\log N)$ weight updates and arbitrary deletions.
5. **Lazy Deletion:** Expired elements ($\text{RealWeight} \le 0$) are lazily purged from the heap root during operations, ensuring amortized time bounds.
6. **Leak-Free Memory Management:** Backed by continuous `std::vector` storage, eliminating raw `new`/`delete` calls and memory leak risks.

---

## 🏗 Architecture & System Components

The project consists of three core template classes:

| Component | Functionality | Implementation Details |
| :--- | :--- | :--- |
| `HashMap<Key>` | Maps `Key` $\to$ `heapIndex` | Uses `std::hash<Key>`, handles collisions via separate chaining, and rehashes dynamically. |
| `MaxHeap<Key>` | Maintains keys ordered by weight | Array-based heap; updates key positions in `HashMap` during every node `swap`. |
| `FadingMap<Key>` | Primary data structure wrapper | Coordinates `HashMap` and `MaxHeap` with a shared `Offset` variable. |

---

## 💡 Core Mechanism: Global Decay Offset

Directly iterating over all elements during a `Tick()` call introduces an unacceptable $O(N)$ overhead.

### Concept:
Instead of reducing the weight of every stored key individually:
- A single global integer variable `Offset` is tracked within `FadingMap` and incremented on every `Tick()`.
- **Stored Weight:** $\text{Weight} + \text{Offset}$ (computed on insertion)
- **Real Weight:** $\text{Stored Weight} - \text{Offset}$ (computed on lookup)

Through this abstraction, all key weights fade **simultaneously in $O(1)$ time** without touching heap memory. Expired keys ($\text{RealWeight} \le 0$) at the top of the heap are cleaned up via `LazyDeletion()`.

---

## 📁 File Structure

- **`main_test.cpp` (File 1):** Complete data structure source code paired with a functional test suite featuring colored terminal output.
- **`main_profiler.cpp` (File 2):** Benchmark runner analyzing scaling performance across 250,000, 1,000,000, and 4,000,000 combined operations.
- **`README.md`:** Documentation.

---

## 🛠 Build & Execution Guide

The codebase can be compiled using any C++11 (or newer) compliant compiler (e.g., GCC/G++) on Windows.
