// Erase keys matching pred while iterating a std::set or std::multiset.
// O(n) iterator operations and predicate evaluations.
void erase_from_set(set<int>& nodes, const function<bool(int)>& pred) {
    for (auto it = nodes.begin(); it != nodes.end(); ) {
        if (pred(*it)) it = nodes.erase(it);
        else ++it;
    }
}

void erase_from_set(multiset<int>& nodes, const function<bool(int)>& pred) {
    for (auto it = nodes.begin(); it != nodes.end(); ) {
        if (pred(*it)) it = nodes.erase(it);
        else ++it;
    }
}

// erase_from_set(nodes, [&](int v) { return ban.count(minmax(v, i)); });
