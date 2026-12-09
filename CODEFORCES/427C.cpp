#include <bits/stdc++.h>
#include <climits>
using namespace std;
using ll = long long ;

const ll MOD = 1e9 + 7; 

void solve() {
    ll n ;
    cin >> n ;
    vector<ll> cost(n + 1,  0);
    for(int i = 1 ; i <= n ; i++) {
        cin >> cost[i];
    }
    ll m ;
    cin >> m ;
    vector<vector<ll>> adj(n + 1);
    for(int i = 0 ; i < m ; i++) {
        ll u , v ;
        cin >> u >> v ; 
        adj[u].push_back(v);
    }
    // finding scc !
    // and giving them ids 
    vector<ll> low(n + 1);
    vector<ll> tin(n + 1 , -1);
    ll timer = 0 ;
    stack<ll> st; 
    vector<bool> in_st(n + 1 , false) ;
    vector<vector<ll>> ans(n + 1);
    ll scc_count = 0 ; 
    auto dfs = [&](auto&&d , ll u) -> void {
        low[u] = tin[u] = timer++ ;
        st.push(u);
        in_st[u] = true;
        for(auto v : adj[u]) {
            if(tin[v] == -1) { // this is the tree edge ;
                d(d , v);
                low[u] = min(low[u] , low[v]);
            }
            else if(in_st[v]) { // this is the back edge ;
                low[u] = min(low[u] , tin[v]);
            }
            // ignore the cross edge ;
        }
        if(low[u] == tin[u]) {
            // this will be the root of the SCC ; 
            while(true) {
                ll v = st.top(); 
                st.pop();
                in_st[v] = false ;
                ans[u].push_back(v);
                if(u == v) break;
            }
            scc_count++ ; 
        }
    };
    for(int i = 1 ; i <= n ; i++) {
        if(tin[i] == -1) dfs(dfs , i);
    }
    ll minCost = 0;
    ll ways = 1;
    for(int i = 1 ; i <= n ; i++) {
        if(ans[i].empty()) continue;
        ll mn = LLONG_MAX;
        for(ll u : ans[i]) {
            mn = min(mn, cost[u]);
        }
        ll freq = 0;
        for(ll u : ans[i]) {
            if(cost[u] == mn) freq++;
        }
        minCost += mn;
        ways = (ways * freq) % MOD;
    }
    cout << minCost << ' ' << ways << endl;
}

int main() {
    ll t = 1; 
    // cin >> t ; 
    while(t--) {
        solve();
    }
    return 0 ;
}
