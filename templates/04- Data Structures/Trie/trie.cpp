struct Trie {
    private:

        unique_ptr<Trie> child[26];
        bool isLeaf;
        char base; // contiguous 26-character alphabet starting at base

        int index_of(char c) const {
            return static_cast<unsigned char>(c) - static_cast<unsigned char>(base);
        }

        Trie* follow(Trie* ptr, char c) {
            int index = index_of(c);
            return index < 0 || index >= 26 ? nullptr : ptr->child[index].get();
        }

        void collect(vector<string>& res, string& prefix) {
            if (isLeaf) res.push_back(prefix);
            vector<pair<Trie*, int>> path{{this, 0}};
            while (!path.empty()) {
                auto &[node, next] = path.back();
                if (next == 26) {
                    path.pop_back();
                    if (!path.empty()) prefix.pop_back();
                    continue;
                }
                int i = next++;
                auto *descendant = node->child[i].get();
                if (!descendant) continue;
                prefix.push_back(char(base + i));
                if (descendant->isLeaf) res.push_back(prefix);
                path.push_back({descendant, 0});
            }
        }

    public:
        Trie(char baseChar = 'a') : isLeaf(false), base(baseChar) {}
        Trie(Trie&&) noexcept = default;

        Trie& operator=(Trie&& other) noexcept {
            Trie old(std::move(other));
            swap(child, old.child);
            swap(isLeaf, old.isLeaf);
            swap(base, old.base);
            return *this;
        }

        ~Trie() {
            vector<unique_ptr<Trie>> pending;
            for (auto &p : child) if (p) pending.push_back(std::move(p));
            while (!pending.empty()) {
                auto node = std::move(pending.back());
                pending.pop_back();
                // Detach descendants before the local node is destroyed.
                for (auto &p : node->child) if (p) pending.push_back(std::move(p));
            }
        }

        // Insert the suffix starting at idx. Invalid keys leave the trie unchanged.
        void insert(string str, int idx = 0) {
            if (idx < 0 || size_t(idx) > str.size()) return;
            for (size_t i = idx; i < str.size(); ++i) {
                int index = index_of(str[i]);
                if (index < 0 || index >= 26) return;
            }

            Trie* ptr = this;
            for (size_t i = idx; i < str.size(); ++i) {
                int index = index_of(str[i]);
                if (!ptr->child[index]) ptr->child[index] = make_unique<Trie>(base);
                ptr = ptr->child[index].get();
            }
            ptr->isLeaf = true;
        }

        bool word_exist(string str) {
            Trie* ptr = this;
            for (char c : str) {
                ptr = follow(ptr, c);
                if (!ptr) return false;
            }
            return ptr->isLeaf;
        }

        bool prefix_exist(string str) {
            Trie* ptr = this;
            for (char c : str) {
                ptr = follow(ptr, c);
                if (!ptr) return false;
            }
            return true;
        }

        // Append all matching words in alphabet order.
        void auto_complete(string s, vector<string>& res) {
            Trie* ptr = this;
            for (char c : s) {
                ptr = follow(ptr, c);
                if (!ptr) return;
            }
            ptr->collect(res, s);
        }

        void get_all_strings(vector<string>& res, string s = "") {
            collect(res, s);
        }
    };
