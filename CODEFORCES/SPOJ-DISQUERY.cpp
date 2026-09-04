/**
 * Author: KUNWAR
 * Date:   2026-09-03
 * Time:   09:41:03
**/

#include <bits/stdc++.h>
#include <climits>
#include <ostream>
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

#define BIT 30

void solve() {
    l(n);
    vector<vector<ll>> up(BIT + 1 , vector<ll>(n + 1 , 0));
    vector<vector<ll>> mn_up(BIT + 1 , vector<ll>(n + 1 , LLONG_MAX));
    vector<vector<ll>> mx_up(BIT + 1 , vector<ll>(n + 1 , LLONG_MIN));
    vector<vector<pair<ll ,ll>>> adj(n + 1);
    f(i , 2 , n + 1) {
        var(ll , a , b , c);
        adj[a].push_back({b , c});
        adj[b].push_back({a , c});
    }
    vll depth(n + 1 , 0);
    auto dfs = [&](auto&self , ll u , ll p , ll w) -> void {
        up[0][u] = p ; 
        mn_up[0][u] = w ; 
        mx_up[0][u] = w ; 
        depth[u] = depth[p] + 1 ;
        for(int i = 1 ; i < BIT ; i++) {
            up[i][u] = up[i-1][up[i-1][u]];
            mn_up[i][u] = min(mn_up[i-1][u] , mn_up[i-1][up[i-1][u]]);
            mx_up[i][u] = max(mx_up[i-1][u] , mx_up[i-1][up[i-1][u]]);
        }
        for(auto child : adj[u]) {
            if(child.first != p) {
                self(self , child.first , u , child.second);
            }
        }
    };
    dfs(dfs , 1 , 0 , 0);
    auto get_k = [&](ll u , ll k) -> pair<ll , pair<ll , ll>> {
        ll mn = LLONG_MAX ;
        ll mx = LLONG_MIN ;
        for(int i = BIT - 1 ; i >= 0 ; i--) {
            if((k >> i) & 1) {
                mn = min(mn , mn_up[i][u]);
                mx = max(mx , mx_up[i][u]);
                u = up[i][u];
            }
        }
        return {u , {mx , mn}} ;
    };
    auto lca = [&](ll u , ll v) -> pair<ll , ll> {
        ll mn = LLONG_MAX ;
        ll mx = LLONG_MIN ; 
        for(int i = BIT - 1 ; i >= 0 ; i--) {
            if(up[i][u] != up[i][v]) {
                mn = min({mn, mn_up[i][u], mn_up[i][v]});
                mx = max({mx, mx_up[i][u], mx_up[i][v]});
                u = up[i][u];
                v = up[i][v];
            }
        }
        mn = min({mn, mn_up[0][u], mn_up[0][v]});
        mx = max({mx, mx_up[0][u], mx_up[0][v]});
        return {mx , mn};
    };
    ll k ;
    cin >> k; 
    for(int i = 0 ; i < k ; i++) {
        var(ll , a , b);
        if(a == b) {
            cout << 0 << ' ' << 0 << endl;
            continue ;
        }
        ll mn = LLONG_MAX;
        ll mx = LLONG_MIN;
        if(depth[a] < depth[b]) {
            auto res = get_k(b , depth[b] - depth[a]);
            b = res.first;
            mx = max(mx, res.second.first);
            mn = min(mn, res.second.second);
        }
        else if(depth[a] > depth[b]) {
            auto res = get_k(a , depth[a] - depth[b]);
            a = res.first;
            mx = max(mx, res.second.first);
            mn = min(mn, res.second.second);
        }
        if(a == b) {
            cout << mn << ' ' << mx << endl;
            continue;
        }
        auto lca_res = lca(a, b);
        mx = max(mx, lca_res.first);
        mn = min(mn, lca_res.second);
        cout << mn << ' ' << mx << endl; 
    }
}

int main() {
    // fastio();
    // l(t);
    ll t = 1 ;
    while(t--) {
        solve();
    }
    return 0;
}