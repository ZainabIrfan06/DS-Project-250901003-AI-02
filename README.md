# Online Auction Bid Ranking & Retrieval Engine
Ranks bids (highest amount first, earlier bid wins ties) and supports insert, highest bid, top-K and retraction.

## Data structures (written from scratch)
| Structure | Insert | Highest | Top-K | Retract |
|---|---|---|---|---|
| Unsorted dynamic array | O(1)* | O(n) | O(nk) | O(n) |
| AVL tree | O(log n) | O(log n) | O(log n + k) | O(log n) |
| Max binary heap | O(log n) | O(1) | O(k^2) | O(n) |

\* amortized. Retract takes the full bid record (looked up by id).

## Build and run (Windows, MinGW g++ 6.3)
    g++ -std=c++14 -D__USE_MINGW_ANSI_STDIO=1 data_scripts/generate.cpp -o generate
    .\generate.exe
    g++ -std=c++14 -O2 -D__USE_MINGW_ANSI_STDIO=1 src/main.cpp -o auction
    .\auction.exe          (interactive menu)
    .\auction.exe bench    (writes benchmarks/results.csv)

Plots are in the report/ folder.

## Benchmark summary
Mixed workload: 10,000 operations (40% insert, 30% highest, 20% top-10, 10% retract). Times in ms.

| N | Unsorted Array | AVL Tree | Max Heap |
|---|---|---|---|
| 10,000 | 159.08 | 2.13 | 3.55 |
| 25,000 | 365.12 | 3.53 | 6.61 |
| 50,000 | 781.14 | 3.57 | 13.32 |
| 100,000 | 1440.00 | 3.67 | 45.76 |

Peak memory at N=100,000: Array 6.00 MB, AVL 4.71 MB, Heap 6.00 MB.
Verdict: AVL Tree is best and Unsorted Array is worst on this workload.