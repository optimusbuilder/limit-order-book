
---

# Limit Order Book — C++

A limit order book engine built in C++ that simulates the core matching logic used in financial exchanges. Built to understand how price-time priority matching actually works under the hood.

---

## How It Works

```

                      [ Incoming Order ]

                              │

               ┌──────────────┴──────────────┐

               ▼                             ▼

         Is it a BUY?                  Is it a SELL?

               │                             │

    ┌──────────┴──────────┐       ┌──────────┴──────────┐

    ▼                     ▼       ▼                     ▼

Check 'Asks' Min-Heap   Rest in Check 'Bids' Max-Heap   Rest in

for Matches             Bids    for Matches             Asks



```

Every exchange maintains two sides — bids (buyers) and asks (sellers). When a buy order's price meets or exceeds the lowest ask, a trade executes. Orders that can't be matched immediately rest in the book waiting for a counterparty.

Partial fills are supported — if a buyer wants 10 units but the best ask only has 6, 6 units trade and the remaining 4 either rest or sweep the next price level.

---

## Features

- Price-time priority matching — highest bid and lowest ask always matched first
- Partial fills and multi-level sweeps
- Order cancellation via lazy deletion
- Configurable instrument name

---

## Data Structures

| Operation | Complexity | Notes |
|---|---|---|
| Add order | O(log N) | Heap push |
| Match order | O(M log N) | M = price levels cleared |
| Cancel order | O(1) | Hash set lookup |

---

## Run It

```bash
g++ -std=c++11 main.cpp -o orderbook
./orderbook
```

---

## What's Next

- Timestamp-based tie-breaking for true price-time priority
- Market orders
- Order modification
