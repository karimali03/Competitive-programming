# Data Structures

Use one trie variant per solution or put the alternatives in separate namespaces. The mutable variants intentionally share the name `Trie`. GNU PBDS and rope work with the contest preamble, including `#define int long long`.

## Selection

| Need | Snippet | Costs and contract |
|---|---|---|
| Mutable XOR multiset, maximum XOR, XOR MEX | `Trie/Binary Trie.cpp` | Empty build O(1). Insert, erase, count, maximum, MEX and threshold count O(B). Keys and XOR masks in [0, 2³¹). `rm` ignores missing keys and removes one copy. `find_max_xor` returns 0 when empty. |
| Mutable XOR ranks, min/max witnesses, inequality counts | `Trie/Binary Trie 2.cpp` | Same domain and O(B) operations. `kth_xor(x,k)` is 0-based and returns the XOR score, or -1 for invalid k. `min_xor_element` and `max_xor_element` require a nonempty multiset. `remove` requires an existing key and `erase` checks it. |
| Static range XOR ranks and witnesses | `Persistent Trie/Binary Trie.cpp` | Build O(nB) time and space, query O(B). Keys and XOR masks are in [0, 2³¹). Add indices 1 through n in order. All queries use inclusive nonempty [l,r]. `kth_xor` is 0-based and returns -1 for invalid k. Min/max functions return scores and the `_element` variants return keys. |
| Mutable words, prefix counts and lexicographic ranks | `Trie/String Trie.cpp` | Empty build O(1). Insert, erase, count O(L) for fixed alphabet. `count_less`, `kth_word`, and `lcp_all` scan up to 26 branches per visited depth. Keys use `a`–`z`. `prefix_stats` returns multiplicity and sum of full word lengths. |
| Digit sequences and prefix-free checks | `Trie/Digit Trie.cpp` | Same operations with 10 branches. `prefix_conflict` checks one candidate in O(L), `is_prefix_free` scans all allocated nodes. Leading zeros are significant. `insert_num` inserts decimal digits for a nonnegative integer and ignores negatives. |
| Immutable range prefix and exact match counts | `Persistent Trie/Trie String.cpp`, `Persistent Trie/Trie Digits.cpp` | Build O(n + S) time and space for fixed alphabet and total input length S. Query O(L), indices 1-based inclusive. Empty prefixes count all entries and duplicates count separately. |
| Short dictionary and autocomplete | `Trie/trie.cpp` | Empty build O(1), insert and prefix lookup O(L). Autocomplete appends distinct results in alphabet order in O(L + 26V + C) for V visited nodes and C output characters. Autocomplete and teardown use explicit stacks. The empty prefix always exists. Uses a contiguous 26-byte alphabet starting at the constructor’s base. Invalid keys are ignored. |
| Sparse alphabet and prefix aggregates | `Trie/trie vector version.cpp` | Expected O(L) insert/lookup with hash maps, O(nodes + edges) space. The alphabet is mapped by `c - 'a'`; adjust encoding when tokens are integers. Counts live on non-root nodes. Lookup returns a boolean and the empty prefix always exists. |
| Dynamic sorted ranks and duplicates | `STLs/ordered set.cpp` | O(log n) insert, erase, rank, and select, O(n) storage. GNU PBDS. Use the strict-key set alias for unique keys and the pair-key wrapper for duplicate keys. Rank counts strictly smaller keys. `kth(k, value)` uses 0-based ranks and returns false for an invalid rank. |
| Erase from a set while iterating | `STLs/set.cpp` | O(n) iterator operations plus the predicate. `erase_from_set(nodes,pred)` accepts `set<int>` or `multiset<int>` and uses the successor returned by iterator erase. |
| Many middle edits to a string | `STLs/rope.cpp` | GNU rope example. Indexed positions are 0-based. Positional edits and access generally follow tree depth, plus allocation and inserted character work. A single sequence uses O(n) space, and string materialization is linear. |
| Rank values for a Fenwick or segment tree | `coordinate compression.cpp` | O(n log n) build and O(d) retained space for d distinct values. `idx(x)` looks up an exact 0-based index in O(log d), returning -1 when absent. `lower_idx` counts values below x, `upper_idx` counts those at most x. `val(i)` decodes a valid rank in O(1). |
| Maximum over lines at known query coordinates | `Li Chao Tree.cpp` | O(n log n) sort/unique build, O(d) retained space for d distinct coordinates, O(log d) insert or query. Arbitrary slopes and operation order. `best_line(x, line)` writes the winning line and `query(x, value)` writes the exact signed 128-bit maximum. Both return false for an omitted coordinate or before any insertion. |

Here B is the configured number of bits and L is key length or the returned rank's depth. Mutable array tries use O(allocated nodes × alphabet size) memory and retain inactive nodes until clear or destruction. Their counters must fit the chosen integer type. Dense textual tries require valid keys in the listed alphabet. Rank helpers count duplicates, return an empty string for an invalid rank, and also support a genuinely empty word. Check the rank first when an empty word is valid.

## Modeling patterns

- **XOR subarray ranking.** Insert the prefix XORs, including the initial zero. A subarray XOR is the XOR of its two endpoint prefixes. Use a persistent trie when eligible starts are restricted to a fixed index interval. Use `q ^ score` to recover the chosen prefix value. Keep positions separately if the solution requires an original index.
- **XOR thresholds and MEX.** XOR-bit zero comes before XOR-bit one regardless of the stored key’s bit. At each threshold bit of one, add the whole matching XOR-zero branch and continue with XOR-one. MEX needs the number of distinct leaves, while kth uses multiplicity. Deletion may leave a physical edge with no active keys.
- **Prefix rank and conflicts.** At each prefix, exact endings precede the children. The counts of smaller children skip contiguous lexicographic blocks. For prefix-free codes check both directions of the prefix relation and duplicates. A fixed-length decimal code preserves numeric order under lexicographic comparison.
- **Persistence and branching.** Each insert clones the previous root and only the updates along the key path. For a static range, subtract counts at two prefix roots from the same timeline. Standalone `insert(oldRoot,key)` can fork a version. Roots from unrelated forks need their own query model.
- **Compression with thresholds.** A query threshold need not occur in the input. Use `lower_idx(t)` for strict bounds and `upper_idx(t)` for inclusive bounds. Keep original coordinates or gap lengths when an answer depends on distances.
- **Recognize a line DP.** For a transition of the form `dp[i] = g(i) + max_j(m[j]*x[i]+b[j])`, insert a line when j becomes eligible and query at x[i]. If slopes and queries are monotone, a deque hull may be faster. For minima, adapt comparisons when coefficient negation would overflow. Discrete Li Chao uses the fact that two lines exchange order at most once.

## Compatibility and verification

The fixed and sparse word tries accept const string references on insertion. The pointer trie owns its nodes and is move-only. No caller should rely on the old shallow copy. The integer XOR trie MEX result is now `long long`, allowing 2³¹ to be represented. The basic trie's `calc` takes a wide threshold. The ordered multiset uses a signed 64-bit insertion ID in its internal PBDS key and keeps the legacy `find_by_order(k)` sentinel. Use `kth(k)` to disambiguate an actual -1.

See the [test and counterexample record](../../Stress%20Testing/audit/04-verification.md) for actual compile, differential, boundary, and sanitizer results.
