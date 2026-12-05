// Maximum weight of a connected k-vertex subset containing root, for each k.
// 0-based tree. The empty selection has value 0 and a nonempty selection
// includes root. Result has min(k,n)+1 entries. Values and sums fit long long
// and must be greater than NEG. O(n*k) time, O(n) extra space.
const long long NEG = numeric_limits<long long>::lowest();

vector<long long> tree_knapsack(const vii &g,const vector<long long> &value,int k,int root = 0){
    assert(k >= 0 && value.size() == g.size());
    k = min(k,(int)g.size());
    if (k == 0) return {0};

    function<vector<long long>(int,int)> dfs = [&](int u,int p){
        vector<long long> dp = {NEG,value[u]};
        for(int v : g[u]) if(v != p){
            auto child = dfs(v,u);
            int a_max = dp.size()-1, b_max = child.size()-1;
            vector<long long> next(min(k,a_max+b_max)+1,NEG);
            copy(dp.begin(),dp.end(),next.begin());
            // Including any vertex from v's side requires taking v.
            for(int a = 1; a <= a_max; a++)
                for(int b = 1; b <= min(k-a,b_max); b++)
                    next[a+b] = max(next[a+b],dp[a]+child[b]);
            dp.swap(next);
        }
        dp[0] = 0;
        return dp;
    };
    return dfs(root,-1);
}

/*
Sometimes `dp[u][amount]` is not enough because the parent needs extra information about node `u`.

Then use:  dp[state][amount]
or conceptually:  dp[u][state][amount]

Where:
* `amount` = knapsack/resource dimension
* `state` = information needed to connect subtree `u` with its parent

Examples of `state`:

* whether `u` is selected
* color/state of `u`
* number/value assigned to `u`
* whether an open path ends at `u`
* connectivity/component information

The merge is still the same idea: old_amount + child_amount = new_amount
but only combine compatible parent/child states.
Generic form:

```cpp
for (state_u)
    for (amount1)
        for (state_v)
            if (compatible(state_u, state_v))
                for (amount2)
                    ndp[state_u][amount1 + amount2] =
                        merge(
                            dp[state_u][amount1],
                            cdp[state_v][amount2]
                        );
```

Rule of thumb:

> `state` remembers what the parent needs to know.
> `amount` remembers what is being distributed among children.
*/
