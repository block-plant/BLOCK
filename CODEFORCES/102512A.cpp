#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    ll n, m;
    cin >> n >> m;
    vector<vector<ll>> adj(n + 1);
    for(ll i = 0 ; i < m ; i++) {
        ll u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<vector<ll>> tree(2 * n + 1);
    vector<ll> tin(n + 1 , 0), low(n + 1 , 0), stk;
    ll timer = 0 , id = n;
    auto tt = [&](auto&& self , ll u , ll p) -> void {
        tin[u] = low[u] = ++timer;
        stk.push_back(u);
        for(ll v : adj[u]) {
            if(v == p) continue;
            if(!tin[v]) {
                self(self, v, u);
                low[u] = min(low[u] , low[v]);
                if(low[v] >= tin[u]) {
                    ll b = ++id;
                    tree[b].push_back(u);
                    tree[u].push_back(b);
                    while(true) {
                        ll x = stk.back();
                        stk.pop_back();
                        tree[b].push_back(x);
                        tree[x].push_back(b);
                        if(x == v) break;
                    }
                }
            } else {
                low[u] = min(low[u] , tin[v]);
            }
        }
    };
    tt(tt , 1 , 0);
    const ll LOG = 19; 
    vector<array<ll , LOG>> up(id + 1);
    vector<ll> depth(id + 1 , 0);
    auto dfs = [&](auto&& self , ll u , ll p) -> void {
        up[u][0] = p;
        for(ll j = 1 ; j < LOG; j++) {
            up[u][j] = up[up[u][j - 1]][j - 1];
        }
        for(ll v : tree[u]) {
            if(v == p) continue;
            depth[v] = depth[u] + 1;
            self(self , v , u);
        }
    };
    dfs(dfs , 1 , 1);
    auto lca = [&](ll u , ll v) -> ll {
        if(depth[u] < depth[v]) swap(u , v);
        ll diff = depth[u] - depth[v];
        for(ll j = 0 ; j < LOG ; j++) {
            if((diff >> j) & 1LL) u = up[u][j];
        }
        if(u == v) return u;
        for(ll j = LOG - 1 ; j >= 0 ; j--) {
            if(up[u][j] != up[v][j]) {
                u = up[u][j];
                v = up[v][j];
            }
        }
        return up[u][0];
    };
    ll q;
    cin >> q;
    while(q--) {
        ll c , d;
        cin >> c >> d;
        ll l = lca(c , d);
        ll dist = depth[c] + depth[d] - 2 * depth[l];
        cout << (dist / 2) - 1 << endl ;
    }
}

int main() {
    ll t = 1; 
    // cin >> t;    
    while(t--) {
        solve();
    }
    return 0;
}