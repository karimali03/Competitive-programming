// Erase keys matching pred while iterating a std::set or std::multiset.
// O(n) iterator operations and predicate evaluations.
template<class Set, class Predicate>
void erase_from_set(Set& nodes, Predicate pred) {
    for (auto it = nodes.begin(); it != nodes.end(); ) {
        if (pred(*it)) it = nodes.erase(it);
        else ++it;
    }
}

// erase_from_set(nodes, [&](int v) { return ban.count(minmax(v, i)); });
