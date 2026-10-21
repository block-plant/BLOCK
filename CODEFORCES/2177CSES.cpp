/**
 * Author: KUNWAR
 * Date:   2026-09-23
 * Time:   04:33:08
**/

#include <bits/stdc++.h>
using namespace std;

// --- Type Definitions ---
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
using vs = vector<string>;
using vc = vector<char>;
using vb = vector<bool>;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;
using vvi = vector<vi>;
using vvll = vector<vll>;
using ld = long double;

// --- Macros ---
#define f(i,a,b) for(ll i=a;i<b;i++)
#define fr(i,a,b) for(ll i=a;i>=b;i--)
#define fkv(k, v, m) for(auto &[k, v] : m)
#define all(x) (x).begin(), (x).end()
#define get_sum(v, total) for(auto &x : v) total += x
#define cn continue
#define op(x) cout << x << endl

// --- Input Macros ---
#define read(...) __VA_ARGS__; read_input(__VA_ARGS__)
void read_input() {}
template<typename T, typename... Args>
void read_input(T& first, Args&... rest) { cin >> first; read_input(rest...); }
#define var(type, ...) type __VA_ARGS__; read_input(__VA_ARGS__)
#define i(x) int x; cin >> x
#define l(x) long long x; cin >> x
#define s(x) string x; cin >> x
#define c(x) char x; cin >> x

void fastio() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
}

void solve() {
    var(ll , n , m);
    vll depth(n + 1);
    vvll adj(n + 1) ;
    vb vis(n + 1 , false);
    vll dp(n + 1) ; 
    bool psbl = false ;
    set<pll> ans ; 
    ll visited = 0 ; 
    auto dfs = [&](auto&ff , ll u , ll d , ll p) -> void {
        if(psbl) return;
        vis[u] = true;
        visited++ ; 
        depth[u] = d;
        for(auto child : adj[u]) {
            if(child == p) continue ;
            if(vis[child]) {
                if(depth[child] < depth[u]) {
                    dp[u]++ ; 
                    dp[child]-- ; 
                    ans.insert({u, child}); 
                }
            }
            else {
                ff(ff , child , d + 1 , u);
                ans.insert({u , child});
                dp[u] += dp[child];
                if(dp[child] == 0) {
                    psbl = true; 
                }
            }
        }
    };
    for(int i = 0 ; i < m ; i++) {
        ll u , v ; 
        cin >> u >> v ;
        adj[u].push_back(v);
        adj[v].push_back(u); 
    }
    dfs(dfs , 1 , 0 , -1);
    if(psbl || visited != n) {
        cout << "IMPOSSIBLE" << endl;
        return ;
    } 
    else {
        for(auto [l , r] : ans) {
            cout << l << ' ' << r << endl;
        }
    }
}

int main() {
    fastio();
    // l(t);
    ll t = 1; 
    while(t--) {
        solve();
    }
    return 0;
}