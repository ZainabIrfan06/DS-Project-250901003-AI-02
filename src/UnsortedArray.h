#pragma once
#include "DynArray.h"
class UnsortedArray {
    DynArray a;
public:
    void insert(const Bid& b) { a.push(b); }            // O(1) amortized
    bool highest(Bid& out) {                            // O(n)
        if (a.size() == 0) return false;
        int best = 0;
        for (int i = 1; i < a.size(); i++)
            if (higher(a[i], a[best])) best = i;
        out = a[best];
        return true;
    }
    int topK(int k, Bid* out) {                         // O(n*k)
        int count = 0;
        for (int i = 0; i < a.size(); i++) {
            if (count == k && !higher(a[i], out[k - 1])) continue;
            int j = (count < k) ? count++ : k - 1;
            while (j > 0 && higher(a[i], out[j - 1])) { out[j] = out[j - 1]; j--; }
            out[j] = a[i];
        }
        return count;
    }
    bool retract(const Bid& b) {                        // O(n)
        for (int i = 0; i < a.size(); i++)
            if (a[i].id == b.id) {
                a[i] = a[a.size() - 1];
                a.pop();
                return true;
            }
        return false;
    }
    size_t peakBytes() const { return a.peakBytes(); }
};
