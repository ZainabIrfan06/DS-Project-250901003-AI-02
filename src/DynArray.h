#pragma once
#include <cstddef>
#include "Bid.h"
// Hand-written growable array (no std::vector).
class DynArray {
    Bid* data = nullptr;
    int n = 0, cap = 0;
    size_t peak = 0;
    void grow() {
        int newCap = cap ? cap * 2 : 16;
        Bid* bigger = new Bid[newCap];
        for (int i = 0; i < n; i++) bigger[i] = data[i];
        size_t now = (size_t)(cap + newCap) * sizeof(Bid); // old + new both alive
        if (now > peak) peak = now;
        delete[] data;
        data = bigger;
        cap = newCap;
    }
public:
    DynArray() = default;
    DynArray(const DynArray&) = delete;
    DynArray& operator=(const DynArray&) = delete;
    ~DynArray() { delete[] data; }
    void push(const Bid& b) { if (n == cap) grow(); data[n++] = b; }
    void pop() { if (n > 0) n--; }
    int size() const { return n; }
    Bid& operator[](int i) { return data[i]; }
    size_t peakBytes() const { return peak; }
};
