#include <bits/stdc++.h>
using namespace std;
using ll = long long ;

void solve() {
    ll n , m ;
    cin >> n  >> m ; 
    vector<vector<pair<ll,ll>>> adj(n + 1);
    for(int i = 0 ; i < m ; i++) {
        ll u , v , z; 
        cin >> u >> v >> z ; 
        adj[u].push_back({v , z});
        adj[v].push_back({u , z});
    }
    ll start , end;
    cin >> start >> end ; 
    ll timer = 0 ;
    vector<ll> low(n + 1);
    vector<ll> tin(n + 1 , -1);
    vector<ll> grp(n + 1);
    ll id = 0 ; 
    stack<ll> st;
    vector<bool> in_st(n + 1 , false);
    vector<bool> imp(n + 1);
    auto dfs = [&](auto&&d , ll u , ll p) -> void {
        low[u] = tin[u] = timer++ ; 
        st.push(u);
        in_st[u] = true; 
        bool skp = false ;
        bool there = false; 
        for(auto [v , z] : adj[u]) {
            if(v == p && ! skp) {
                skp = true;
                continue;
            }
            if(z == 1) there = true;
            if(tin[v] == -1) {
                d(d , v , u);
                low[u] = min(low[u] , low[v]);
            }
            else if(in_st[v]) {
                low[u] = min(low[u] , tin[v]);
            }
        }
        if(low[u] == tin[u]) {
            id++ ; 
            while(true) {
                ll k = st.top();
                st.pop();
                in_st[k] = false;
                grp[k] = id ;
                if(k == u) break;
            }
        }
    };
    for(int i = 1 ; i <= n ; i++) {
        if(tin[i] == -1) {
            dfs(dfs , i , -1);
        }
    }
    vector<vector<pair<ll,ll>>> new_adj(id + 1);
    for(int i = 1 ; i <= n ; i++) {
        for(auto [v , p] : adj[i]) {
            if(i < v) {
                if(grp[i] == grp[v]) {
                    if(p == 1) imp[grp[i]] = 1;
                }
                else {
                    new_adj[grp[i]].push_back({grp[v] , p});
                    new_adj[grp[v]].push_back({grp[i] , p});
                }
            }
        }
    } 
    ll s = grp[start];
    ll e = grp[end];
    bool ans = false;
    auto ddfs = [&](auto&&f , ll u , ll p , bool done) -> void {
        if(imp[u]) done = true;
        if(u == e) {
            ans = done;
            return;
        }
        for(auto [v , z] : new_adj[u]) {
            if(v == p) continue;
            f(f , v , u , done || (z == 1));
        }
    };
    ddfs(ddfs , s , -1 , false);
    if(ans) {
        cout << "YES" << endl;
    }
    else {
        cout << "NO" << endl;
    }
}

int main() {
    ll t = 1 ;
    // cin >> t ;
    while(t--) {
        solve();
    }
    return 0;
}
