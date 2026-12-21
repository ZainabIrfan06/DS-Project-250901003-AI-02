# Online Auction Bid Ranking & Retrieval Engine
Ranks bids (highest amount first, earlier bid wins ties) and supports insert, highest bid, top-K and retraction.

## Data structures (written from scratch)
| Structure | Insert | Highest | Top-K | Retract |
|---|---|---|---|---|
| Unsorted dynamic array | O(1)* | O(n) | O(nk) | O(n) |
| AVL tree | O(log n) | O(log n) | O(log n + k) | O(log n) |
| Max binary heap | O(log n) | O(1) | O(k^2) | O(n) |

\* amortized. Retract takes the full bid record (looked up by id).

## Build and run
    g++ -std=c++17 -O2 data_scripts/generate.cpp -o generate
    ./generate        # Windows: generate.exe
    g++ -std=c++17 -O2 src/main.cpp -o auction
    ./auction          # interactive menu (Windows: auction.exe)
    ./auction bench    # writes benchmarks/results.csv
Plots: open benchmarks/results.csv in Excel and insert line charts.

## Benchmark summary
(paste results from your own machine here)
