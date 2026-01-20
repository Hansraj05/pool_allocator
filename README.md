# ⚡ pool_allocator
A high-performance C++ Memory Management Engine designed for deterministic, sub-microsecond allocation latency.



## 🚀 The Challenge
Standard memory allocators (like `malloc`) are general-purpose. They must handle requests of any size, leading to complex searching algorithms ($O(n)$ or $O(\log n)$), external fragmentation, and unpredictable "latency spikes" when the system calls the OS kernel.

## 💡 The Solution
The `pool_allocator` implements a **Slab Allocation** strategy. By pre-allocating a large contiguous memory buffer and slicing it into uniform "slots," we eliminate search complexity entirely:
* **Allocation:** Pop a block from the internal Free Stack ($O(1)$).
* **Deallocation:** Push the block back onto the Free Stack ($O(1)$).

## 📊 Performance Benchmarks
Benchmark conducted on **10,000,000 (10 Million)** allocation/deallocation cycles.

| Allocator Type | Execution Time (Seconds) | Performance Gap |
| :--- | :--- | :--- |
| **pool_allocator** | **0.016126s** | **~22x Faster** |
| Standard `malloc` | 0.364472s | (Baseline) |

## 🛠️ Technical Features
* **Memory Architecture:** Contiguous memory pool with an embedded Singly Linked List metadata structure.
* **Complexity:** Guaranteed constant time $O(1)$ regardless of pool depth.
* **Cache Friendliness:** High spatial locality due to sequential block placement in the buffer.
* **Optimization:** Benchmark includes `volatile` sinks to prevent compiler dead-code elimination.



## 💻 Usage & Compilation
To replicate the benchmarks on your local machine:

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/YOUR_USERNAME/pool_allocator.git](https://github.com/YOUR_USERNAME/pool_allocator.git)
