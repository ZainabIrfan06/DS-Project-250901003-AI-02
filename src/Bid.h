#pragma once
// One bid. Ranking rule: higher amount wins; tie -> earlier time; tie -> smaller id.
struct Bid {
    int id;
    int auctionId;
    int bidderId;
    double amount;
    long long time;
};
inline bool higher(const Bid& a, const Bid& b) {
    if (a.amount != b.amount) return a.amount > b.amount;
    if (a.time != b.time) return a.time < b.time;
    return a.id < b.id;
}
