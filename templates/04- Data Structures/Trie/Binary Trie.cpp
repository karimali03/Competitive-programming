// Compact multiset over [0, 2^31). Operations take O(MAX_BITS + 1).
struct Trie {
    static const int MAX_BITS = 30;
    struct node {
        int nxt[2];
        bool leaf;
        int cnt, distinct;
        node() {
            leaf = false;
            cnt = distinct = 0;
            nxt[0] = nxt[1] = -1;
        }
    };
    vector<node> child;

    Trie() {
        child.push_back(node());
    }

    void insert(int num){
        bool fresh = !search(num);
        int cur = 0;
        child[cur].cnt++;
        child[cur].distinct += fresh;
        for(int shift = MAX_BITS ; shift >= 0 ; shift--){
            int bit = (num>>shift)&1;
            if(child[cur].nxt[bit] == -1){
                child[cur].nxt[bit] = child.size();
                child.push_back(node());
            }
            cur = child[cur].nxt[bit];
            child[cur].cnt++;
            child[cur].distinct += fresh;
        }
    }
    
    // Remove one copy, leaving absent keys unchanged.
    void rm(int num){
        int copies = count(num);
        if(copies == 0) return;
        bool last = copies == 1;
        int cur = 0;
        child[cur].cnt--;
        child[cur].distinct -= last;
        for(int shift = MAX_BITS ; shift >= 0; shift--){
            int bit = (num>>shift)&1;
            cur = child[cur].nxt[bit];
            child[cur].cnt--;
            child[cur].distinct -= last;
        }
    }
   
    // Smallest missing value after XOR with xor_val. Multiplicity is ignored.
    long long mex(int xor_val){
        if(child[0].distinct == (1LL << (MAX_BITS + 1))) return 1LL << (MAX_BITS + 1);
        int cur = 0;
        long long ret = 0;
        for(int i = MAX_BITS ; i >= 0 ; i--){
            if(cur == -1) break;
            int bit = (xor_val >> i)&1;
            bool full = false;
            long long cap = (1LL << i);
            if(child[cur].nxt[bit] != -1 && child[child[cur].nxt[bit]].distinct == cap) full = true;
            if(full){
                ret |= (1LL << i);
                cur = child[cur].nxt[1-bit];
            }else cur = child[cur].nxt[bit];
        }
        return ret;
    }

    int count(int num) const {
        int cur = 0;
        for(int shift = MAX_BITS ; shift >= 0 ; shift--){
            int bit = (num>>shift)&1;
            if(child[cur].nxt[bit] == -1) return 0;
            cur = child[cur].nxt[bit];
        }
        return child[cur].cnt;
    }

    bool search(int num) const { return count(num) > 0; }

    bool has(int cur, int bit) const {
        int to = child[cur].nxt[bit];
        return to != -1 && child[to].cnt > 0;
    }

    // Returns the maximum XOR value, or 0 when empty.
    int find_max_xor(int num){
        if(child[0].cnt == 0) return 0;
        int ret = 0;
        int cur = 0;
        for(int sh = MAX_BITS ; sh >= 0 ; sh--){
            if (cur == -1) break; 
            int bit = (num >> sh)&1;
            
            if(has(cur, 1-bit)){
                ret |= (1LL << sh);
                cur = child[cur].nxt[1-bit];
            }else{
                cur = child[cur].nxt[bit];
            }
        }
        return ret;
    }
    
    
    // Count active copies with (x ^ key) < y.
    int calc(int x,long long y){
        if(y <= 0) return 0;
        if(y >= (1LL << (MAX_BITS + 1))) return child[0].cnt;
        int cur = 0;
        int res = 0;
        for(int i = MAX_BITS ; i >= 0 && cur != -1; i--){
            int bx = (x >> i)&1;
            int by = (y >> i)&1;
            int n0 = child[cur].nxt[0];
            int n1 = child[cur].nxt[1];
            if(bx && by){
                if(n1 != -1) res += child[n1].cnt;
                cur = n0;
            }else if(bx && !by){
                cur = n1;
            }else if(!bx && by){
                if(n0 != -1) res += child[n0].cnt;
                cur = n1;
            }else{
                cur = n0;
            }
        }
        return res;
    }

};

