#include <bits/stdc++.h>
using namespace std;

using ll = long long ;

void solve() {
    ll n ; cin >> n ; 
    ll m ; cin >> m ; 
    vector<vector<ll>> adj(n + 1) ;
    for(int i = 0 ; i < m ; i++) {
        ll u , v; 
        cin >> u >> v ;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<ll> tin(n + 1 , -1);
    vector<ll> low(n + 1);
    ll timer = 0 ; 
    stack<ll> st ;
    vector<bool> in_st(n + 1 , false) ;
    ll id = 0 ; 
    vector<ll> groups(n + 1);
    auto dfs = [&](auto&&d , ll u , ll p) -> void {
        tin[u] = low[u] = timer++ ; 
        st.push(u);
        in_st[u] = true ;
        bool skp = false ;
        for(auto v : adj[u]) {
            if(v == p && !skp) {
                skp = true ;
                continue ;
            }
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
                ll p = st.top();
                st.pop();
                in_st[p] = false ;
                groups[p] = id ; 
                if(p == u) break;
            }
        }
    };
    for(int i = 1 ; i <= n ; i++) {
        if(tin[i] == -1) {
            dfs(dfs , i , -1);
        }
    }
    if(id == 1) {
        cout << 1 << ' ' << (n > 1 ? 2 : 1) << endl; 
        return ;
    }
    vector<int> rep(id + 1);
    for(int i = 1 ; i <= n ; i++) {
        rep[groups[i]] = i;
    }
    vector<vector<ll>> new_adj(id + 1);
    for(int i = 1 ; i <= n ; i++) {
        for(auto v : adj[i]) {
            if(i < v && groups[i] != groups[v]) {
                new_adj[groups[i]].push_back(groups[v]);
                new_adj[groups[v]].push_back(groups[i]);
            }
        }
    } 
    ll mx = -1, far = 1;
    auto ddfs = [&](auto&& f , ll u , ll p , ll d) -> void {
        if(d > mx) {
            mx = d;
            far = u;
        }
        for(ll v : new_adj[u]) {
            if(v != p) {
                f(f , v , u , d + 1);
            }
        }
    };
    ddfs(ddfs , 1 , -1 , 0);   
    ll one = far;      
    mx = -1;             
    ddfs(ddfs , far , -1 , 0); 
    ll two = far ; 
    cout << rep[one] << " " << rep[two] << endl;
}

int main() {
    ll t = 1 ;
    // cin >> t; 
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    while(t--) {
        solve();
    }
    return 0 ; 
}


// just get a bridge