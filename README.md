# L2E — L2 Matching Engine

A high-performance, general-purpose Level 2 (L2) matching engine designed for mirroring, research, testing, and HFT-style order book simulations.  
This engine is fully based on [circular buffers](#circular-buffer) to maximize cache locality, minimize latency, and allow fast order processing.


## Basic Features

- **Mirror-capable**: can replicate market state and simulate orders.
- **FIX friendly**: support FIX protocol [TODO].
- **[Snapshots](#snapshot-buffer)**: support order book state updates after network problems.  
- **[Circular-Buffer-Based](#circular-buffer)**: for low-latency, cache-friendly operations.


## Architecture Overview

The engine is designed around [circular buffers](#circular-buffer).  
All main data structures — MPMC buffers, SPSC buffers, [order_books](#order-book), [snapshots](#snapshots-buffer), and [price ladders](#price-ladder) — use [circular buffers](#circular-buffer) for efficient memory access.

### Flow of Orders

![Matching Engine](https://github.com/user-attachments/assets/4404606f-b997-4690-84f5-a5d255f8efbd)

1. **[TODO] Market and Client Inputs**
   - Market data received via **FIX UDP**.  
   - Client orders received via **FIX TCP**.  

2. **[TODO] Input Processing**
   - Orders are first placed into a **Multi-Producer Multi-Consumer (MPMC) queue**.  
   - Each order is dispatched to the thread responsible for its symbol.

3. **[TODO] Per-Symbol SPSC Queue**
   - Each symbol has a **Single-Producer Single-Consumer (SPSC) queue**.  
   - This queue feeds the corresponding [order_book](#order-book) for that symbol.

4. **Order Book Updates**
   - The [order_book](#order-book) maintains bids and asks using the [price ladder](#price-ladder), which is a **circular buffer of circular buffers**.  
   - Prices are discretized into **ticks** for fast indexing and comparison.  

5. **[TODO] Output Processing**
   - After the order book update, a message is placed into an **output MPMC queue**.  
   - Process output messages and send them via **TCP FIX to clients** and **UDP FIX to market**.

## Structures

### Order Book

[`order_book`](include/data_structures/order_book.hpp)


A single symbol order book for managing **bids and asks**. It stores orders in two [price ladders](#price-ladder):
  - `asks` — ascending.  
  - `bids` — descending.  

Market orders are stored separately in `market_asks` and `market_bids`. They are kept in **small [circular buffers](#circular-buffer)** for immediate execution.  

---

### Price Ladder
![Price Ladder](https://github.com/user-attachments/assets/92e7107c-b790-4514-b351-9a4a07499d68)

[`price_ladder<LADDER_SIZE, PRICE_PRECISION, TICK_QUEUE_SIZE, TIMESTAMP_MARGIN, COMPARE>`](include/data_structures/price_ladder.hpp)

It stores [raw orders](#raw-order) by discrete price levels.

- Stores [snapshot buffers](#snapshots-buffer) of [raw orders](#raw-order) at each price level, optionally using `TIMESTAMP_MARGIN` to handle network hickups.
- Implemented as a **continuous array** using [`circular buffer`](#circular-buffer).
- Uses a **bitset (`usage_mask`)** to quickly find the next occupied price level, avoiding iteration over empty ticks.  


#### Template Parameters

- `LADDER_SIZE` — Number of price levels in the ladder (default: 256).  
- `PRICE_PRECISION` — Price granularity (default: 100).  
- `TICK_QUEUE_SIZE` — Maximum number of orders per price (default: 256).  
- `TIMESTAMP_MARGIN` — Optional timestamp margin for snapshots (-1 disables logging).  
- `COMPARE` — Comparator to define ascending or descending price order (default: `std::less<price<PRICE_PRECISION>>`).

---

### Circular Buffer
![Circular Buffer](https://github.com/user-attachments/assets/abdd71b9-274a-4861-9155-cc53f62697a9)

[`circular_buffer<T, MAX_CAPACITY, PRIORITY>`](include/data_structures/circular_buffer.hpp)

A **fixed-capacity circular buffer** supporting **O(1) push/pop operations** at both ends. It uses modular arithmetic over a bounded array to maintain elements efficiently.

#### Template Parameters

- `T` — Type of element stored in the buffer.  
- `MAX_CAPACITY` — Maximum number of elements the buffer can hold (default: 256).  
- [`PRIORITY`](#priority_level) — Insertion policy when full (`NONE`, `FRONT`, `BACK`).

#### Notes

- Internally, the `index<MAX_CAPACITY>` type is optimized for powers of two:
  - For `2^8` and `2^16`, it uses `uint8_t` and `uint16_t` to **avoid arithmetic overhead**.
  - For other powers of two, modulo is done using **bit shifts**.
  - For arbitrary sizes, it falls back to standard modulo operations.
---

### Snapshot Buffer

[`circular_buffer_snapshot<T, MAX_CAPACITY, TIMESTAMP_MARGIN>`](include/data_structures/circular_buffer_snapshot.hpp)

A **circular buffer with snapshot**, extending [circular_buffer](#circular-buffer) by keeping a **log of non-applied recent updates**. It allows **replaying missed updates** or **recovering the buffer** to a consistent state.  

#### Template Parameters

- `T` — Type of element stored in the buffer.  
- `MAX_CAPACITY` — Maximum number of elements in the buffer (default: 256).  
- `TIMESTAMP_MARGIN` — Timestamp margin for applying updates:
  - `-1` → Log feature is disabled; all updates are applied immediately.  
  - `>=0` → Updates are kept in the log and applied only if `timestamp <= cur_time + TIMESTAMP_MARGIN`.

#### Notes

- The log is implemented as a **circular buffer** itself, using [`PRIORITY_LEVEL::BACK`](#priority_level).  
- This design is particularly useful for **low-latency order books**, where network hickups or delayed updates may occur.

---

### Priority Level

[`PRIORITY_LEVEL`](include/data_structures/circular_buffer.inl) 

It is a `ENUM` that defines the **insertion policy** for circular buffers when the buffer is full:

| Value | Description |
|-------|-------------|
| `NONE`  | No special priority; if the buffer is full, new elements are **not inserted**. |
| `FRONT` | Always insert at the **front**, overwriting the back element if full. |
| `BACK`  | Always insert at the **back**, overwriting the front element if full. |

---
### Raw Order

[`raw_order`](include/types/orders.hpp)

Represents an order in the order book. It stores **minimal information** about an order:
  - `id` — Unique identifier of the order.  
  - `quantity` — Quantity of the order.  


This struct is used internally by [`order_book`](#order-book) for **fast order tracking**.


## Documentation (Optional)
The project supports **Doxygen**:

```bash
doxygen
```

## Examples
Here it is a micro example of the usage of the [Order Book](#order-book):

```cpp
#include "order_book.hpp"

l2e::order_book ob;

// Push a new ask order
l2e::raw_order ro{1, 100};
ob.push_ask(l2e::price<>(10.50), ro);

// Push a new bid order
l2e::raw_order ro2{2, 100};
ob.push_bid(l2e::price<>(9.36), bo2);

// Print current book
std::cout << ob << std::endl;

// Print current Spread
std::cout << ob.spread() << std::endl;
```

Other features are yet to be implemented.