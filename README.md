# Mini-VectorForge

A lightweight, high-performance in-memory vector search and storage engine with Write-Ahead Logging (WAL) persistence built in C++17.

## Architecture & Project Structure

```
Mini-VectorForge/
├── include/
│   ├── DistanceMetric.h    # Distance metric Strategy interface & implementations
│   ├── VectorStore.h       # In-memory storage & dimension validation
│   ├── LogManager.h        # RAII append-only Write-Ahead Log (WAL)
│   ├── SearchEngine.h      # Top-K search algorithm & Observer pattern
│   └── VectorEngine.h      # Core coordinator / engine Façade
├── src/
│   ├── DistanceMetric.cpp
│   ├── VectorStore.cpp
│   ├── LogManager.cpp
│   ├── SearchEngine.cpp
│   └── VectorEngine.cpp
├── cli/
│   └── main.cpp            # Interactive CLI interface
├── tests/
│   └── test_engine.cpp     # Unit tests & crash recovery verification
├── data/
│   └── operations.log      # Persistent WAL operation log
├── CMakeLists.txt          # Build system configuration
└── README.md
```

## Features & Design Patterns
* **Strategy Pattern**: Swap similarity distance metrics (`l2`, `cosine`, `dot`) dynamically at runtime.
* **Write-Ahead Logging (WAL)**: Ensures crash recovery and durability by persisting all insert/delete ops to disk before mutating state.
* **RAII & Non-Copyable Managers**: Automatic file handle management with deleted copy constructors to prevent resource leakage.
* **Observer Pattern**: Non-intrusive execution step tracing during top-K nearest-neighbor search.

## Build Instructions

```bash
mkdir build && cd build
cmake ..
make -j4
```

## Running Tests

```bash
./vectorforge_tests
```

## Running CLI

```bash
./vectorforge_cli [dimension]
```
