/**
 * Author: KUNWAR
 * Date:   2026-09-20
 * Time:   19:37:16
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
    ll sq = 1;
    while(sq * sq < n) {
        sq++ ; 
    }
    vvll adj(n + 1);
    vll ans; 
    vll depth(n + 1 , 0);
    vll forbidden(n + 1);
    vll parent(n + 1 , -1);
    vb vis(n + 1 , false);
    ll mx_cir = 0 ; 
    auto dfs = [&](auto&ff , ll u , ll d , ll p) -> void {
        vis[u] = true;
        parent[u] = p ;
        depth[u] = d ; 
        for(auto child : adj[u]) {
            if(!vis[child]) {
                ff(ff , child , d + 1 , u);
            }
            else if(child != p && depth[u] > depth[child]) {
                ll len = depth[u] - depth[child] + 1;
                if(len >= sq) {
                    cout << 2 << endl;
                    cout << len << endl;
                    vll cycle ; 
                    ll cur = u ;
                    while(cur != child) {
                        cycle.push_back(cur);
                        cur = parent[cur];
                    }
                    cycle.push_back(child);
                    for(auto x : cycle) {
                        cout << x << ' ' ; 
                    }
                    cout << endl;
                    exit(0);
                }
            }
        }
        if(!forbidden[u]) {
            ans.push_back(u);
            for(auto child : adj[u]) {
                forbidden[child] = true ;
            } 
        }
    };
    for(int i = 0 ; i < m ; i++) {
        ll u , v ; 
        cin >> u >> v; 
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(dfs , 1 , 1 , 0);
    cout << 1 << endl;
    for(int i = 0 ; i < sq ; i++) {
        cout << ans[i] << ' ' ; 
    }
    cout << endl;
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