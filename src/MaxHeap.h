#pragma once
#include "DynArray.h"
class MaxHeap {
    DynArray a;
    void swapAt(int i, int j) { Bid t = a[i]; a[i] = a[j]; a[j] = t; }
    void siftUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (!higher(a[i], a[p])) break;
            swapAt(i, p);
            i = p;
        }
    }
    void siftDown(int i) {
        int n = a.size();
        while (true) {
            int l = 2 * i + 1, r = l + 1, best = i;
            if (l < n && higher(a[l], a[best])) best = l;
            if (r < n && higher(a[r], a[best])) best = r;
            if (best == i) break;
            swapAt(i, best);
            i = best;
        }
    }
public:
    void insert(const Bid& b) { a.push(b); siftUp(a.size() - 1); }  // O(log n)
    bool highest(Bid& out) {                                        // O(1)
        if (a.size() == 0) return false;
        out = a[0];
        return true;
    }
    // Only children of already chosen nodes can be next: O(k^2), independent of n.
    int topK(int k, Bid* out) {
        if (a.size() == 0) return 0;
        int* cand = new int[2 * k + 2];
        int m = 0, c = 0;
        cand[m++] = 0;
        while (c < k && m > 0) {
            int best = 0;
            for (int i = 1; i < m; i++)
                if (higher(a[cand[i]], a[cand[best]])) best = i;
            int idx = cand[best];
            cand[best] = cand[--m];
            out[c++] = a[idx];
            if (2 * idx + 1 < a.size()) cand[m++] = 2 * idx + 1;
            if (2 * idx + 2 < a.size()) cand[m++] = 2 * idx + 2;
        }
        delete[] cand;
        return c;
    }
    bool retract(const Bid& b) {                                    // O(n) search + O(log n) fix
        for (int i = 0; i < a.size(); i++)
            if (a[i].id == b.id) {
                int last = a.size() - 1;
                if (i != last) swapAt(i, last);
                a.pop();
                if (i < a.size()) { siftUp(i); siftDown(i); }
                return true;
            }
        return false;
    }
    size_t peakBytes() const { return a.peakBytes(); }
};
