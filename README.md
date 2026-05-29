# StrataMM

**StrataMM** is an experimental handle-based memory manager written in C.

I started this project during the summer of 2025 as a low-level systems programming exercise to better understand how allocators, relocation, fragmentation, and memory abstraction layers work internally.

The original goal was not to compete with production allocators like jemalloc or mimalloc, but to explore ideas such as:

* handle-based memory access
* relocatable allocations
* pool-based allocation strategies
* in-pool defragmentation
* allocator extensibility
* memory tracking and statistics

Over time the project evolved into a modular allocator architecture that I plan to continue experimenting with in future systems projects.

---

# Why Handles Instead of Raw Pointers?

The central idea behind StrataMM is simple:

Instead of exposing raw pointers directly to the user, the allocator returns a `MEM_HANDLE`.

That handle internally maps to a memory block managed by the allocator.

This makes it possible to:

* move allocations during defragmentation
* reorganize memory pools
* track allocations centrally
* avoid some categories of invalid pointer usage
* experiment with relocatable memory systems

Example:

```c
MEM_HANDLE h = MEM_MALLOC(128);

void* ptr = MEM_DEREFERENCE(h);

MEM_FREE(h);
```

After relocation-sensitive operations, pointers obtained from a handle should be considered temporary and re-acquired when needed.

---

# Current Features

## Tiered Allocation Pools

The allocator separates allocations into multiple pool classes depending on allocation size.

Current design includes concepts similar to:

* tiny allocations
* small allocations
* medium allocations
* large allocation fallback paths

This reduces fragmentation and improves locality compared to a single generic pool.

---

## In-Pool Defragmentation

StrataMM includes an experimental defragmentation mechanism capable of compacting allocations inside pools.

Because allocations are referenced through handles rather than raw pointers, blocks can be relocated internally without invalidating the external handle.

This was one of the main ideas I wanted to experiment with while building the project.

---

## Dynamic Pool Expansion

Pools are capable of growing when memory demand increases.

The allocator attempts multiple recovery/allocation strategies before failing:

1. allocate from preferred pool
2. reuse freed blocks
3. defragment the pool
4. expand pool capacity
5. escalate to larger pools
6. fallback to system allocator

---

## Modular Architecture

The codebase is intentionally split into independent subsystems to make experimentation easier.

Some modules are still incomplete or heavily changing.

Areas currently explored include:

* statistics collection
* profiling hooks
* optional threading support
* debugging utilities
* region abstractions
* allocation policies

---

# Project Structure

```text
stratamm/
├── CMakeLists.txt
├── README.md
├── example_usage.c
│
├── include/
│   └── strata/
│       ├── memory_manager.h
│       └── internal/
│           ├── memory_internal.h
│           └── memory_constants.h
│
├── src/
│   └── strata/
│       ├── advanced/
│       ├── core/
│       ├── debug/
│       ├── optimization/
│       ├── pools/
│       ├── profiling/
│       ├── regions/
│       ├── stats/
│       ├── threading/
│       └── utils/
│
├── tests/
└── build/
```

---

# Build

```bash
mkdir build
cd build

cmake ..
make
```

---

# Example

```c
#include <stdio.h>
#include <string.h>

#include <strata/memory_manager.h>

int main(void)
{
    MEM_HANDLE h = MEM_MALLOC(128);

    if (h == INVALID_HANDLE)
        return 1;

    char* ptr = MEM_DEREFERENCE(h);

    if (!ptr)
    {
        MEM_FREE(h);
        return 1;
    }

    strcpy(ptr, "Hello from StrataMM");

    printf("%s\n", ptr);

    MEM_FREE(h);

    return 0;
}
```

---

# Design Notes

This project is primarily educational and experimental.

A lot of the implementation decisions were made to explore allocator architecture rather than maximize benchmark performance.

Some parts of the allocator are intentionally over-engineered because the project was also used as a way to study:

* low-level memory systems
* fragmentation behavior
* allocator metadata design
* relocation strategies
* systems architecture in C

---

# Current State

StrataMM is still under active development.

Things that are incomplete or subject to change:

* API stability
* thread safety guarantees
* allocator policies
* benchmarking
* fragmentation heuristics
* profiling systems
* documentation

At the moment there are no guarantees regarding performance, portability, or production readiness.

---

# Future Ideas

Some ideas I may continue exploring:

* lock-free allocation paths
* slab allocators
* NUMA-aware pools
* memory arenas
* page-level allocators
* custom virtual memory backends
* allocation tracing visualizers
* allocator benchmarking suite

---

# License

No formal license yet.

For now the project is public mainly for learning, experimentation, and discussion purposes.

---

# Contributing

Suggestions, discussions, and pull requests are always welcome.

This project is still evolving, so feedback about allocator design, architecture, fragmentation handling, or systems programming in general is appreciated.
