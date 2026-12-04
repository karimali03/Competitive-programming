struct NimResult {
    bool winning;
    optional<pair<int,uint64_t>> move;
};

// Remove any positive number of stones from one pile. Zero piles are allowed.
// O(piles) time, O(1) extra space. Witness is {0-based pile index, new size}.
// In misere play the last mover loses, so a terminal position wins without a move.
NimResult nim(const vector<uint64_t>& piles, bool misere = false) {
    uint64_t total = 0;
    size_t large = 0, ones = 0;
    int last_large = -1, last_one = -1;
    for (int i = 0; i < (int)piles.size(); ++i) {
        total ^= piles[i];
        if (piles[i] > 1) {
            ++large;
            last_large = i;
        } else if (piles[i] == 1) {
            ++ones;
            last_one = i;
        }
    }
    if (misere && large == 0) {
        if (ones % 2) return {false, nullopt};
        if (ones == 0) return {true, nullopt};
        return {true, pair<int,uint64_t>{last_one, 0}};
    }
    if (misere && large == 1)
        return {true, pair<int,uint64_t>{last_large, 1 - ones % 2}};
    if (total == 0) return {false, nullopt};

    for (int i = 0; i < (int)piles.size(); ++i) {
        uint64_t next = piles[i] ^ total;
        if (next < piles[i]) return {true, pair<int,uint64_t>{i, next}};
    }
    return {false, nullopt};
}
