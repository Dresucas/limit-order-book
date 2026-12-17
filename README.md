# Limit Order Book (C++ v1)

An educational C++ Limit Order Book (LOB) implementation built progressively from a functional prototype to an encapsulated `OrderBook` class using **price-time (FIFO) priority**.

---

## What Is a Limit Order Book (LOB)?

- **Electronic order ledger:** Tracks active buy orders (**bids**) and sell orders (**asks**) at discrete price levels.
- **Two-sided market view:** Separates buyers (willing to pay up to a limit price) from sellers (willing to accept at least a limit price).
- **Price-time (FIFO) priority:** Ranks orders first by best price (highest bid, lowest ask) and second by arrival time (first-in, first-out queue) at each price level.
- **Trade matching & state updates:** Executes fills when incoming orders cross opposite-side prices, deducts matched quantities (`min(incoming, resting)`), removes exhausted orders and empty price levels, and rests any unfilled remainder on the book.

---

## Project Files (`~50%` of v1 Feature Set)

| File         | Role                                           | Key Highlights                                                                                                                                                              |
| :----------- | :--------------------------------------------- | :-------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `main.cpp`   | Initial functional prototype                   | Early non-OOP order routing and matching flow used to validate core mechanics                                                                                               |
| `core.cpp`   | Annotated walkthrough & fixed functional logic | Fixed reference passing (`&`), function ordering before `main()`, and safe map erasure outside inner queue loops; heavily commented for clarity                             |
| `ooplob.cpp` | Object-oriented `OrderBook` class              | Encapsulates `bids`, `sells`, `match_buy`, and `match_sell` as `private`, exposes `process_order` and `const` `print_status` as `public`, and uses `OrderBook() = default;` |

---

## Core Concepts & C++ Structures Used

### 1. Order Representation & Headers

- **`<cstdint>`:** Provides fixed-width integer types (`uint64_t` for `orderID`, `int64_t` for `price`, `uint32_t` for `quantity`) for predictable widths across platforms.
- **`enum class Side`:** Strongly typed `Buy` / `Sell` marker that prevents accidental side mixing.
- **`struct Order`:** Bundles `orderID`, `price`, `quantity`, and `side` into a single order record.
- **`<algorithm>` & `<iostream>`:** Provides `std::min` for fill calculation (`min(incoming.quantity, resting.quantity)`) and `std::cout` for state snapshots.

### 2. Book Containers (Current Non-Low-Latency Base)

- **Bids (`std::map<int64_t, std::deque<Order>, std::greater<int64_t>>`):** Sorted **descending** by price so `bids.begin()` always points to the highest (best) bid.
- **Asks (`std::map<int64_t, std::deque<Order>>`):** Sorted **ascending** by price (default `std::less<int64_t>`) so `sells.begin()` always points to the lowest (best) ask.
- **Per-level `std::deque<Order>`:** Enforces **FIFO** ordering at each price—new resting orders append at the back (`push_back`), while fills consume from the front (`pop_front`) when `resting.quantity == 0`. Empty price levels are erased (`erase`) once their queue becomes empty.

### 3. Matching & Resting Rules

- **Buy order (`Side::Buy`):** Sweeps `sells` while `incoming.quantity > 0`, `!sells.empty()`, and `best_ask_it->first <= incoming.price` (stops as soon as `best_ask_it->first > incoming.price`). Any leftover `quantity > 0` rests on `bids[incoming.price]`.
- **Sell order (`Side::Sell`):** Sweeps `bids` while `incoming.quantity > 0`, `!bids.empty()`, and `best_buy_it->first >= incoming.price` (stops as soon as `best_buy_it->first < incoming.price`). Any leftover `quantity > 0` rests on `sells[incoming.price]`.

### 4. Object-Oriented Design (`ooplob.cpp`)

- **Class vs. Object:** `OrderBook` defines the blueprint; `OrderBook book;` creates a persistent instance holding its own `bids` and `sells` across calls.
- **Encapsulation (`private` vs. `public`):** `bids`, `sells`, `match_buy`, and `match_sell` stay `private` so external code cannot bypass matching invariants or corrupt internal state; `process_order` is `public` as the order entry point.
- **Default Constructor (`OrderBook() = default;`):** Automatically initializes an `OrderBook` with empty `bids` and `sells` maps upon creation.
- **`const` Inspection (`print_status(...) const`):** Allows `main()` to inspect book levels and top-of-book quantity while guaranteeing the method cannot mutate book state.

---

## Building & Running

Compile any of the files with a C++17 (or newer) compiler—for example, `ooplob.cpp`:

```bash
g++ -std=c++17 -O2 -Wall -Wextra ooplob.cpp -o ooplob
./ooplob
```
