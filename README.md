# Real-Time Stock Sliding-Window Maximum Engine

> **Course**: 1BAI303 &middot; Data Structures and Applications &middot; III Semester &middot; 2026–27  
> **Course Instructor**: Prof. Aman Kumar (Prof AK)  
> **Evaluation**: Capstone AAT &middot; Bloom's L3 Apply &middot; 10 Marks  
> **Application**: Real-Time Stock Market Sliding-Window Maximum  
> **Core Data Structure**: Custom Monotonic Double-Ended Queue (Deque)  

---

## 👥 Team Members & Contribution Breakdown

| Name | USN | Project Role | Core Contributions |
| :--- | :--- | :--- | :--- |
| **[Atharv Nimbalkar]** | `1DS25AI015` | Data Structure Architect | Implemented core custom Doubly-Linked Deque (`pushFront`, `pushRear`, `popFront`, `popRear`, pointer safety, dynamic memory allocation/free). |
| **[Mokshith]** | `1DS25AI061` | Algorithmic Trading Lead | Developed the Monotonic Sliding Window algorithm, expired element eviction logic, breakout trigger signals, and dataset simulation. |
| **[Ayushmann Sharma]** | `1DS25AI020` | Systems & Benchmarking | Built the interactive menu, input validation, edge-case handlers (empty/full/duplicate/invalid), and empirical benchmark suite ($O(1)$ vs $O(K)$). |

---

## 📌 1. The Problem: Sliding-Window Maximum in Quantitative Trading

In algorithmic stock trading and technical market analysis, portfolio managers and automated execution algorithms constantly track the **rolling peak price** of an asset over a moving time window $K$ (e.g., past 20 minutes, 20 days, or 500 ticks):

- **Donchian Channels & Turtle Trading**: Generates buy breakout signals whenever the current price touches the $K$-period rolling maximum.
- **Dynamic Trailing Stop-Loss**: Adjusts stop-loss levels based on the highest price attained in the recent $K$-window.
- **Volatility & Liquidity Spikes**: Pinpoints sudden surges in quote prices to detect institutional block orders.

### ⚠️ The Computational Challenge
In modern financial markets, tick data feeds process tens of thousands of trades per second ($N > 10^6$). 
- If an algorithm naively scans all $K$ prices in the window for every incoming tick, the time complexity is **$O(N \cdot K)$**.
- For high-frequency windows ($K = 5,000$), this requires $5 \times 10^9$ operations, introducing critical latency spikes that ruin trading performance.
- **Goal**: Ingest each tick and compute the current window maximum in **$O(1)$ amortized time** using an auxiliary data structure.

---

## 💡 2. Why This Data Structure (Deque) and Why Not Another?

To achieve real-time throughput, we evaluated four candidate data structures for maintaining a dynamic sliding window of size $K$:

| Data Structure | Query Max Time | Ingestion / Slide Time | Deletion of Outdated Items | Overall Time for $N$ Ticks | Space Complexity | Decision & Tradeoff Justification |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| **Naive Array / Buffer** | $O(1)$ | $O(K)$ | Implicit via overwrite | $O(N \cdot K)$ | $O(K)$ | ❌ **Rejected**: Unacceptable latency when $K$ is large ($K > 1000$). |
| **Max-Heap (Priority Queue)** | $O(1)$ | $O(\log K)$ | $O(K)$ to search & remove arbitrary item | $O(N \cdot K)$ or $O(N \log N)$ with lazy deletion | $O(N)$ with lazy deletion | ❌ **Rejected**: Deleting an expired item not at the root requires either an $O(K)$ linear scan in the heap array or lazy deletion that balloons memory to $O(N)$. |
| **Self-Balancing BST (AVL / RB-Tree)** | $O(1)$ | $O(\log K)$ | $O(\log K)$ | $O(N \log K)$ | $O(K)$ | ❌ **Rejected**: While $O(\log K)$ is acceptable, pointer balancing, node rotations, and cache misses cause high constant-factor overhead. |
| **Monotonic Deque (Doubly-Linked)** | **$O(1)$** | **$O(1)$ amortized** | **$O(1)$** | **$O(N)$** | **$O(K)$** | ✅ **SELECTED (Optimal)**: Every element is pushed into the deque once and popped at most once. Both eviction of expired items and maintenance of descending order happen strictly at the ends ($O(1)$). |

### 🔍 Deep Dive: The Monotonic Deque Invariant
Our custom Deque enforces a **strictly monotonic decreasing property** from front to rear:
$$\text{price}(\text{Node}_1) > \text{price}(\text{Node}_2) > \dots > \text{price}(\text{Node}_m)$$

1. **Front is always the Maximum**: Since nodes are ordered in descending price, `front->price` is *always* the maximum value in the active window.
2. **Sub-optimal Element Elimination (Rear Pop)**: If a newly arrived price $P_t$ at time $t$ is greater than or equal to an older price $P_j$ ($j < t$), the older price $P_j$ will **never again** be the maximum in this window or any future window (it is both older and smaller). Hence, it is popped from the rear immediately.
3. **Window Expiration (Front Pop)**: If the tick timestamp of `front` satisfies $\text{tick} \le t - K$, it has moved outside the moving window and is popped from the front in $O(1)$.

```
   Incoming Tick: (T=4, $155.10), Window K=4
   ---------------------------------------------------------------------
   Before:  [Front] (T=1, $152.40) <===> (T=2, $149.80) [Rear]
   Action:  $155.10 >= $149.80 -> Pop Rear (T=2)
            $155.10 >= $152.40 -> Pop Rear (T=1)
            Push Rear: (T=4, $155.10)
   After:   [Front] (T=4, $155.10) [Rear]  --> Current Window Max = $155.10
```

---

## 🏗️ 3. Architecture & Data Structure Design

We engineered our data structure from first principles in **ANSI C** (`main.c`) and **Modern C++** (`main.cpp`) without using `std::deque`, `std::vector`, or any standard library collection.

```
       +-----------------------------------------------------------+
       |                        CUSTOM DEQUE                       |
       |  front*                                           rear*   |
       +-----+-----------------------------------------------+-----+
             |                                               |
             v                                               v
      +--------------+      +--------------+      +--------------+
NULL<-| prev         |<-..->| prev         |<-..->| prev         |
      | tick: 1      |      | tick: 3      |      | tick: 4      |
      | price: 155.0 |      | price: 152.0 |      | price: 148.5 |
      | next         |->..->| next         |->..->| next         |->NULL
      +--------------+      +--------------+      +--------------+
       (Window Max)                                (Latest Cand.)
```

### Core Operations & Time Complexities

| Operation | Function Signature | Description | Time Complexity | Space Complexity |
| :--- | :--- | :--- | :---: | :---: |
| **Create Deque** | `createDeque(capacity)` | Allocates and initializes deque header | $O(1)$ | $O(1)$ |
| **Is Empty** | `isDequeEmpty(dq)` | Checks if `size == 0` | $O(1)$ | $O(1)$ |
| **Is Full** | `isDequeFull(dq)` | Checks if `size >= capacity` | $O(1)$ | $O(1)$ |
| **Push Rear** | `pushRear(dq, tick, price)` | Inserts new node at tail | $O(1)$ | $O(1)$ |
| **Push Front** | `pushFront(dq, tick, price)` | Inserts new node at head | $O(1)$ | $O(1)$ |
| **Pop Front** | `popFront(dq, &t, &p)` | Removes and frees head node | $O(1)$ | $O(1)$ |
| **Pop Rear** | `popRear(dq, &t, &p)` | Removes and frees tail node | $O(1)$ | $O(1)$ |
| **Peek Front** | `peekFront(dq, &t, &p)` | Inspects head without removal | $O(1)$ | $O(1)$ |
| **Peek Rear** | `peekRear(dq, &t, &p)` | Inspects tail without removal | $O(1)$ | $O(1)$ |
| **Search Price** | `searchDeque(dq, target, eps)` | Traverses nodes to find matching price | $O(K)$ | $O(1)$ |
| **Display** | `displayDeque(dq)` | Visualizes node pointers and values | $O(K)$ | $O(1)$ |
| **Ingest Tick** | `ingestStockTick(engine, price)` | Monotonic window sliding & max query | **$O(1)$ amortized** | $O(1)$ |

---

## 🛡️ 4. Edge Cases Handled

Per Section 4 of the Capstone rules, our implementation rigorously tests and handles all edge cases:

1. **Empty Deque**:
   - Calling `popFront`, `popRear`, `peekFront`, or `peekRear` on an empty deque returns an explicit status code `0` (`false`) without crashing or causing segmentation faults.
2. **Full Deque (Capacity Bounds)**:
   - Configurable capacity ceiling (`DEFAULT_DEQUE_CAPACITY = 10000`). If memory limits are hit, `pushRear` and `pushFront` safely reject the insert with a warning.
3. **Invalid Input**:
   - Stock prices $\le 0$ are rejected with descriptive error notifications.
   - Non-numeric strings in menu prompts are intercepted using robust input buffer flushing (`getSafeInt`, `getSafeDouble`, `readInt`).
   - Window size $K \le 0$ is rejected and defaulted to $K=5$.
4. **Duplicate Prices**:
   - If consecutive ticks have identical prices, the monotonic condition (`rearPrice <= price`) replaces the older identical tick with the newer tick, ensuring optimal lifetime inside the window.
5. **Item Not Found**:
   - Searching for a price not currently held in the deque returns `-1` gracefully.

---

## 🚀 5. Quickstart: Compilation & Execution

### Option A: ANSI C Version (`main.c`)
```bash
# Compile with GCC / Clang
gcc -O2 -Wall main.c -o stock_engine

# Run the interactive menu program
./stock_engine
```

## 🖥️ 6. Sample Execution Trace

### Interactive Monotonic Deque Ingestion (Window $K=4$)
```text
>> [TICK 000] Ingesting NVDA @ $150.25 (Window K=4)
   [PUSH REAR] Inserted Tick 0 ($150.25)
   [CURRENT MAX] Window [0 .. 0] Maximum = $150.25 (Set at Tick 0)
   [DEQUE] (Front) [T:0 | $150.25] (Rear) | Size: 1

>> [TICK 001] Ingesting NVDA @ $152.40 (Window K=4)
   [ELIMINATE REAR] Popped Tick 0 ($150.25) because New Price $152.40 is >= it
   [PUSH REAR] Inserted Tick 1 ($152.40)
   [CURRENT MAX] Window [0 .. 1] Maximum = $152.40 (Set at Tick 1)
   [DEQUE] (Front) [T:1 | $152.40] (Rear) | Size: 1

>> [TICK 002] Ingesting NVDA @ $149.80 (Window K=4)
   [PUSH REAR] Inserted Tick 2 ($149.80)
   [CURRENT MAX] Window [0 .. 2] Maximum = $152.40 (Set at Tick 1)
   [DEQUE] (Front) [T:1 | $152.40] <===> [T:2 | $149.80] (Rear) | Size: 2

>> [TICK 003] Ingesting NVDA @ $155.10 (Window K=4)
   [ELIMINATE REAR] Popped Tick 2 ($149.80) because New Price $155.10 is >= it
   [ELIMINATE REAR] Popped Tick 1 ($152.40) because New Price $155.10 is >= it
   [PUSH REAR] Inserted Tick 3 ($155.10)
   [CURRENT MAX] Window [0 .. 3] Maximum = $155.10 (Set at Tick 3)
   [DEQUE] (Front) [T:3 | $155.10] (Rear) | Size: 1
```

### Performance Benchmark Output
```text
============================================================
   PERFORMANCE BENCHMARK: MONOTONIC DEQUE vs NAIVE ARRAY
   Data Size: 50,000 ticks | Sliding Window Size K: 500
============================================================

[RESULTS]
1. Custom Monotonic Deque Time:       2.14 ms  [O(1) amortized / O(N) total]
2. Naive Nested Scan Time:           78.60 ms  [O(K) per tick / O(N*K) total]
>> Speedup Factor:                   36.73x FASTER
>> Correctness Check:                PASSED (100% IDENTICAL)
============================================================
```

---

