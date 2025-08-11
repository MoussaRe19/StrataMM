### **✨ StrataMM – Tiered Handle-Based Memory Manager with Defragmentation**

**StrataMM** is a memory manager written in C, designed as an educational project to explore advanced memory allocation techniques. This project represents my initial steps into building a robust memory management system that I intend to use as the default allocator for my future work.

**StrataMM** features:

  - 🔒 **Safe, handle-based memory access**: It avoids the use of raw pointers to prevent common memory-related bugs.
  - ⚙️ **Tiered allocation pools**: Memory is managed in pools of different sizes (e.g., TINY, SMALL) for efficient allocation.
  - 🧹 **In-pool defragmentation**: A defragmentation system is included to consolidate free memory within pools.
  - 📈 **Dynamic pool expansion**: Pools can grow as needed to accommodate more allocations.
  - 🧵 **Modular and configurable architecture**: The system is designed to be easily adapted and extended.
  - 💡 **Fallback to `malloc()`**: When internal pools are full, it can fall back to the system's `malloc` as a last resort.

-----

### **⚠️ Development and Licensing Notice**

This project is currently a work in progress and has not yet been formally released. Its efficiency has not been proven or benchmarked. While it is completely free to use, it does not currently have a formal license. Any user should be aware of its developmental status and use it accordingly.

-----

### **📁 Project Structure**

```
stratamm/
├── CMakeLists.txt         # Build config
├── README.md              # Project overview
├── example_usage.c        # Usage demo
├── include/
│   └── strata/
│       ├── memory_manager.h         # Public API
│       └── internal/
│           ├── memory_internal.h
│           └── memory_constants.h
├── src/
│   └── strata/
│       ├── advanced/                # Extended APIs
│       ├── core/                    # Handle logic
│       ├── debug/                   # Logging/asserts
│       ├── optimization/            # Inline/flags
│       ├── pools/                   # Tiered pool logic
│       ├── profiling/               # Performance hooks
│       ├── regions/                 # Memory regions
│       ├── stats/                   # Tracking & metrics
│       ├── threading/               # Optional threading
│       └── utils/                   # Helpers & alignment
├── build/                 # CMake build output
└── tests/                 # Unit tests
```

-----

### **🚀 Features**

  - **Handle-based abstraction**: Memory is accessed via handles, allowing for relocatable and safe memory management.
  - **Tiered pools**: Efficiently uses memory by allocating from pools optimized for different sizes.
  - **Defragmentation**: Actively compacts fragmented memory within pools to free up space.
  - **Pool expansion**: Pools can expand dynamically to meet growing memory needs.
  - **Thread-safe (optional)**: The architecture supports optional threading capabilities.
  - **Fallback mode**: Can use the system's `malloc` if all other options are exhausted.

-----

### **📄 Quick API**

```c
MEM_HANDLE h = MEM_MALLOC(128);
void* ptr = MEM_DEREFERENCE(h);
MEM_FREE(h);

MEM_HANDLE resized = MEM_REALLOC(h, 256);
```

**⚠️ Important:** Dereferenced pointers are temporary. You must re-dereference a handle after any memory operation that could cause relocation (e.g., `MEM_REALLOC`, `MEM_FREE`).

-----

### **⚙️ Build**

```bash
mkdir build && cd build
cmake ..
make
```

-----

### **🧪 Example**

```c
#include <strata/memory_manager.h>
#include <string.h>
#include <stdio.h>

int main() {
    MEM_HANDLE h = MEM_MALLOC(128);
    if (h == INVALID_HANDLE) return 1;

    void* ptr = MEM_DEREFERENCE(h);
    if (!ptr) { MEM_FREE(h); return 1; }

    memcpy(ptr, "Hello, Strata!", 15);
    printf("%s\n", (char*)ptr);

    MEM_FREE(h);
    return 0;
}
```

-----

### **🧠 Memory Model**

The core principle is a multi-layered approach:

* **`MEM_HANDLE`** → An internal table maps each handle to a physical memory block.
* **Block migration** is possible without invalidating the handle, ensuring safe and relocatable memory access.
* The system prioritizes **preferred pools per size**, then **defragments**, **expands pools if enabled**, **escalates to larger tiers**, and finally **falls back to `malloc()`** as a last resort.

-----

### **📬 Contribute**

This is an open-source project. Your contributions are welcome\!

  - Open issues to report bugs or suggest features.
  - Submit pull requests for bug fixes or new functionality.
  - Share ideas and feedback to help improve the design.