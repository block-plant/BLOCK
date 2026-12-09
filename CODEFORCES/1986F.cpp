#include <bits/stdc++.h>
#include <climits>
#include <cstddef>
using namespace std;
using ll = long long ;

void solve() {
    ll n , m ;
    cin >> n >> m ; 
    vector<vector<ll>> adj(n + 1);
    for(int i = 0 ; i < m ; i++) {
        ll u , v; 
        cin >> u >> v ; 
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    ll timer = 0 ; 
    vector<ll> low(n + 1);
    vector<ll> tin(n + 1 , -1);
    stack<ll> st; 
    vector<ll> grp(n + 1);
    ll id = 0 ;
    ll start = -1;
    ll len = 0;
    ll ans = n * (n - 1) / 2 ;
    vector<ll> child(n + 1 , 0);
    vector<bool> in_st(n + 1);
    auto dfs = [&](auto&&d , ll u , ll p) -> void {
        low[u] = tin[u] = timer++ ; 
        child[u] = 1;
        st.push(u);
        in_st[u] = true;
        bool skp = false; 
        for(auto v : adj[u]) {
            if(v == p && !skp) {
                skp = true ;
                continue ;
            }
            if(tin[v] == -1) {
                d(d , v , u);
                child[u] += child[v];
                low[u] = min(low[u] , low[v]);
                if(low[v] > tin[u]) {
                    ans = min({ans , (child[v] * (child[v] - 1) + (n - child[v]) * (n - child[v] - 1)) / 2}) ; 
                }
            }
            else if(in_st[v]) {
                low[u] = min(low[u] , tin[v]);
            }
        }
    };
    for(int i = 1 ; i <= n ; i++) {
        if(tin[i] == -1) {
            dfs(dfs , i , -1);
        }
    }
    cout << ans << endl;
}
int main() {
    ll t ; 
    cin >> t; 
    while(t--) {
        solve();
    }
    return 0 ;
}
