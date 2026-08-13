# Multi-Threaded Limit Order Book Engine

A high-performance, low-latency financial matching engine built in modern **C++17**. The engine processes incoming limit and market orders concurrently with strict **Price-Time Priority**, achieving $O(1)$ order cancellations and lock-free/low-contention thread synchronization.

---

## Key Features

- **Price-Time Priority Matching (FIFO):** Matches buy and sell orders based on best price first, breaking ties by arrival timestamp.
- **$O(1)$ Instant Order Cancellations:** Utilizes hash table lookup mapping order IDs directly to doubly-linked list nodes.
- **Thread-Safe Producer-Consumer Architecture:** Safely receives order submissions across concurrent producer threads protected by `std::mutex` and `std::condition_variable` to eliminate CPU busy-waiting.
- **Zero Memory Leaks & Type Safety:** Built using strict `enum class` domain abstractions and fixed-width `uint64_t` fixed-point currency units to prevent floating-point rounding errors.
- **Cross-Platform Build & Test Suite:** Configured with modern **CMake** and automated unit testing via **Google Test (GTest)**.

---

## Core Architecture & Data Structure Design

To achieve low-latency performance, the engine combines three complementary data structures:

```text
               BIDS MAP (std::map sorted descending)
               
  Key (Price: uint64_t)            Value (std::list<Order>)
┌─────────────────────────┐        ┌─────────┐   ┌─────────┐
│ $105.00  (10500 cents)  │ ─────► │ Order A │◄─►│ Order B │  (FIFO Queue)
├─────────────────────────┤        └─────────┘   └─────────┘
│ $100.50  (10050 cents)  │
└─────────────────────────┘
                                        ▲
  order_lookup (std::unordered_map)    │  Direct O(1) Memory Access
┌───────────────────────────────────────┴─┐
│ Key: Order ID  ──► Value: List Iterator │
└─────────────────────────────────────────┘