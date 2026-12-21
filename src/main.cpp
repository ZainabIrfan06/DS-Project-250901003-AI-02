#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>   // auxiliary only: dataset and workload storage
#include "AVLTree.h"
#include "MaxHeap.h"
#include "UnsortedArray.h"
#define NOMINMAX
#include <windows.h>
struct Clock {   // high resolution Windows timer
    typedef std::chrono::duration<double> time_point;
    static time_point now() {
        LARGE_INTEGER c, f;
        QueryPerformanceCounter(&c);
        QueryPerformanceFrequency(&f);
        return time_point((double)c.QuadPart / f.QuadPart);
    }
};

static double ms(Clock::time_point s) {
    return std::chrono::duration<double, std::milli>(Clock::now() - s).count();
}

std::vector<Bid> load(const std::string& path) {
    std::ifstream f(path);
    std::vector<Bid> v;
    std::string line;
    std::getline(f, line); // header
    while (std::getline(f, line)) {
        std::istringstream s(line);
        Bid b; char c;
        if (s >> b.id >> c >> b.auctionId >> c >> b.bidderId >> c >> b.amount >> c >> b.time)
            v.push_back(b);
    }
    return v;
}

enum Type { INSERT, HIGHEST, TOPK, RETRACT };
struct Op { Type type; Bid bid; };

// Same operation list for every structure: 40% insert, 30% highest, 20% top-10, 10% retract.
std::vector<Op> makeOps(const std::vector<Bid>& data, int n, int count) {
    std::mt19937 rng(42);
    std::vector<Bid> live(data.begin(), data.begin() + n);
    std::vector<Op> ops;
    int nextId = (int)data.size() + 1;
    for (int i = 0; i < count; i++) {
        int r = rng() % 100;
        Op op{};
        if (r < 40) {
            Bid b{nextId++, 1, (int)(rng() % 5000) + 1, (rng() % 10000000) / 100.0, 1800000000LL + i};
            op = {INSERT, b};
            live.push_back(b);
        } else if (r < 70) op.type = HIGHEST;
        else if (r < 90) op.type = TOPK;
        else {
            size_t j = rng() % live.size();
            op = {RETRACT, live[j]};
            live[j] = live.back();
            live.pop_back();
        }
        ops.push_back(op);
    }
    return ops;
}

template <class S>
long long bench(const char* name, const std::vector<Bid>& data, int n,
                const std::vector<Op>& ops, std::ofstream& csv) {
    S s;
    auto start = Clock::now();
    for (int i = 0; i < n; i++) s.insert(data[i]);
    double build = ms(start);

    double t[4] = {0, 0, 0, 0};
    long long check = 0; // must be identical for all structures
    Bid out[10];
    for (const Op& op : ops) {
        auto st = Clock::now();
        if (op.type == INSERT) s.insert(op.bid);
        else if (op.type == HIGHEST) { if (s.highest(out[0])) check = (long long)((unsigned long long)check * 31 + out[0].id); }
        else if (op.type == TOPK) { int c = s.topK(10, out); for (int i = 0; i < c; i++) check = (long long)((unsigned long long)check * 31 + out[i].id); }
        else check += s.retract(op.bid);
        t[op.type] += ms(st);
    }
    double total = t[0] + t[1] + t[2] + t[3];
    double mb = s.peakBytes() / (1024.0 * 1024.0);
    printf("%-14s N=%-7d build %9.2f ms | insert %8.2f | highest %9.2f | top10 %9.2f | retract %9.2f | total %9.2f | %6.2f MB\n",
           name, n, build, t[0], t[1], t[2], t[3], total, mb);
    csv << name << ',' << n << ',' << build << ',' << t[0] << ',' << t[1] << ',' << t[2] << ','
        << t[3] << ',' << total << ',' << mb << '\n';
    return check;
}

void runBenchmarks(const std::vector<Bid>& data) {
    std::ofstream csv("benchmarks/results.csv");
    csv << "structure,n,build_ms,insert_ms,highest_ms,topk_ms,retract_ms,mixed_total_ms,peak_mb\n";
    for (int n : {10000, 25000, 50000, 100000}) {
        if (n > (int)data.size()) break;
        auto ops = makeOps(data, n, 10000);
        long long a = bench<UnsortedArray>("UnsortedArray", data, n, ops, csv);
        long long b = bench<AVLTree>("AVLTree", data, n, ops, csv);
        long long c = bench<MaxHeap>("MaxHeap", data, n, ops, csv);
        puts(a == b && b == c ? "  Results match: PASS" : "  Results match: FAIL");
    }
    puts("Saved benchmarks/results.csv");
}

void show(const Bid& b) {
    printf("  bid #%d | bidder %d | amount %.2f\n", b.id, b.bidderId, b.amount);
}

int main(int argc, char** argv) {
    std::vector<Bid> data = load("data/bids.csv");
    if (data.empty()) { puts("data/bids.csv not found. Build and run data_scripts/generate.cpp first"); return 1; }
    printf("Loaded %zu bids\n", data.size());
    if (argc > 1 && std::string(argv[1]) == "bench") { runBenchmarks(data); return 0; }

    UnsortedArray arr; AVLTree avl; MaxHeap heap;
    std::vector<Bid> byId(1);          // id -> bid lookup (ids are 1..N)
    std::vector<bool> alive(1, false);
    for (const Bid& b : data) {
        arr.insert(b); avl.insert(b); heap.insert(b);
        byId.push_back(b); alive.push_back(true);
    }
    while (true) {
        puts("\n1) Add bid  2) Highest  3) Top-K  4) Retract  5) Benchmark  0) Exit");
        int ch;
        if (!(std::cin >> ch) || ch == 0) break;
        if (ch == 1) {
            Bid b{(int)byId.size(), 1, 0, 0, 1900000000LL + (long long)byId.size()};
            std::cout << "bidderId amount: ";
            if (!(std::cin >> b.bidderId >> b.amount) || b.amount <= 0) { puts("Invalid input"); break; }
            arr.insert(b); avl.insert(b); heap.insert(b);
            byId.push_back(b); alive.push_back(true);
            show(b);
        } else if (ch == 2) {
            Bid x, y, z;
            if (arr.highest(x) && avl.highest(y) && heap.highest(z)) {
                puts("Array:"); show(x); puts("AVL:"); show(y); puts("Heap:"); show(z);
            }
        } else if (ch == 3) {
            int k;
            std::cout << "K (1-100): ";
            if (!(std::cin >> k) || k < 1 || k > 100) { puts("Invalid K"); break; }
            Bid out[100];
            int c = avl.topK(k, out);
            for (int i = 0; i < c; i++) show(out[i]);
        } else if (ch == 4) {
            int id;
            std::cout << "bid id: ";
            if (!(std::cin >> id)) break;
            if (id < 1 || id >= (int)byId.size() || !alive[id]) { puts("No such active bid"); continue; }
            arr.retract(byId[id]); avl.retract(byId[id]); heap.retract(byId[id]);
            alive[id] = false;
            puts("Retracted from all three");
        } else if (ch == 5) runBenchmarks(data);
    }
}
