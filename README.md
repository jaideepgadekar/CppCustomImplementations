# C++ Concurrency and Memory Primitives

From-scratch C++20 implementations of standard-library components and
low-level concurrency and memory-management primitives. Written to
understand what happens under the hood: ownership, reference counting,
memory ordering and allocation.

## Concurrency

| Component | Description |
|---|---|
| `SpinLock` | Test-and-set spinlock on `std::atomic_flag` with acquire/release ordering |
| `SPSCQueue` | Bounded lock-free single-producer/single-consumer ring buffer |
| `LockFreeStack` | Treiber stack using compare-and-swap |
| `LockStack` | Blocking thread-safe stack using a mutex and condition variable |
| `SharedMutex` | Reader-writer lock allowing concurrent readers, plus a simple latch |
| `ThreadPool` | Fixed-size worker pool with a shared task queue |

## Memory management

| Component | Description |
|---|---|
| `UniquePtr` | Move-only owning pointer |
| `SharedPtr` / `WeakPtr` | Reference-counted ownership with a control block tracking shared and weak counts |
| `MemoryPool` | Fixed-size block allocator backed by an intrusive free list |

## Containers and types

| Component | Description |
|---|---|
| `Vector` | Allocator-aware dynamic array with geometric growth and move semantics |
| `UnorderedMap` | Open-addressing hash map with tombstone deletion |
| `Variant` | Type-safe tagged union |
| `LinkedList` | Singly linked list |

## Networking

TCP and UDP client/server examples using POSIX sockets.

## Build

Each file is self-contained with a small test in `main`:

```bash
g++ -std=c++20 -O2 -Wall -Wextra -pthread SPSCQueue.cpp -o spsc
```

Concurrent components can be checked with ThreadSanitizer:

```bash
g++ -std=c++20 -g -fsanitize=thread -pthread LockFreeStack.cpp -o lfs
```

## Notes and limitations

- `LockFreeStack` does not solve safe memory reclamation; production use
  would need hazard pointers or epoch-based reclamation to avoid ABA and
  use-after-free.
- `MemoryPool` is single-threaded and serves fixed-size blocks only.
- These are learning implementations, not drop-in replacements for the
  standard library.
