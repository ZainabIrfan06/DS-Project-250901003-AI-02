#include <cstdio>
#include <random>

int main() {
    FILE* f = fopen("data/bids.csv", "w");
    if (!f) { puts("data folder nahi mila"); return 1; }
    std::mt19937 rng(2026);
    fprintf(f, "bid_id,auction_id,bidder_id,amount,timestamp\n");
    long long t = 1767225600;
    for (int i = 1; i <= 100000; i++) {
        t += rng() % 4;
        int bidder = rng() % 5000 + 1;
        double amount = (rng() % 9999001 + 1000) / 100.0;
        fprintf(f, "%d,1,%d,%.2f,%lld\n", i, bidder, amount, t);
    }
    fclose(f);
    puts("Created data/bids.csv with 100000 bids");
}
