const int N = 200005;
vector<pair<int,int>> adj[N];
int low[N],tin[N];
bool is_bridge[N],is_arc[N];
int timer = 0;
int id[N]; // representative vertex of the component after all bridges are removed
void init(int n,int m){
    for(int i = 0 ; i < n ; i++){
        is_arc[i] = false; id[i] = -1;
        adj[i].clear();
        low[i] = 1e9; tin[i] = -1;
    }
    for(int i = 0 ; i < m ; i++) is_bridge[i] = false;
    timer = 0;
}
// Call tarjain(v, -1) for each undiscovered root. p is the incoming edge ID.
void tarjain(int v,int p){ 
    low[v] = tin[v] = timer++;
    int kids = 0;
    for(auto [u,e] : adj[v]){ 
        if(e == p) continue;
        if(tin[u] != -1){ // back edge 
            low[v] = min(low[v] , tin[u]);
            continue;
        }
        tarjain(u,e); // tree edge 
        low[v] = min(low[v],low[u]);
        if(low[u] > tin[v]) is_bridge[e] = true;
        if(p != -1 && low[u] >= tin[v]) is_arc[v] = true;
        kids++;
    }
    if(p == -1 && kids > 1) is_arc[v] = true;
}


// After finding all bridges, call bridge_tree(v, -1, v) for every unassigned root.
void bridge_tree(int v,int p , int x){
    id[v] = x;
    for(auto [u,e] : adj[v]){
        if(e == p || id[u] != -1) continue;
        bridge_tree(u, e, is_bridge[e] ? u : x);
    }
}
