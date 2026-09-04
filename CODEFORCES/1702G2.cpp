/**
 * Author: KUNWAR
 * Date:   2026-09-03
 * Time:   16:38:59
**/

#include <algorithm>
#include <bits/stdc++.h>
#include <memory>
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
    vvll adj(n + 1);
    f(i , 1 , n) {
        var(ll , a , b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vll subtree(n + 1 , 1);
    vll depth(n + 1);
    vector<vector<ll>> up(BIT + 1 , vector<ll>(n + 1));
    auto dfs = [&](auto&fx , ll u , ll p) -> void {
        depth[u] = depth[p] + 1;
        up[0][u] = p ;
        for(int i = 1 ; i < BIT ; i++) {
            up[i][u] = up[i-1][up[i-1][u]];
        }
        for(auto child : adj[u]) {
            if(child != p) {
                fx(fx , child , u);
                subtree[u] += subtree[child] ;
            }
        }
    };
    dfs(dfs , 1 , 0);
    auto get_k = [&](ll u , ll k) -> ll {
        for(int i = BIT - 1; i >= 0 ; i--) {
            if((k >> i) & 1) {
                u = up[i][u];
                if(u == 0) return 0;
            }
        }
        return u ;
    };
    auto lca = [&](ll u , ll v) -> ll {
        if(depth[u] > depth[v]) {
            u = get_k(u , depth[u] - depth[v]);
        }
        else if(depth[v] > depth[u]) {
            v = get_k(v , depth[v] - depth[u]);
        }
        if(v == u) {
            return v ;
        }
        for(int i = BIT - 1 ; i >= 0 ; i--) {
            if(up[i][u] != up[i][v]) {
                u = up[i][u];
                v = up[i][v];
            }
        }
        return up[0][u];
    };
    auto is_ancestor = [&](ll node , ll u) -> bool {
        if(depth[node] > depth[u]) return false;
        return (get_k(u , depth[u] - depth[node]) == node) ;
    };
    l(q);
    for(int i = 0 ; i < q ; i++) {
        l(k);
        vll a(k);
        ll deep = 1 ;
        for(int i = 0 ; i < k ; i++) {
            cin >> a[i];
            if(depth[a[i]] > depth[deep]) {
                deep = a[i];
            }
        }
        ll cur = deep;
        for(int i = 0 ; i < k ; i++) {
            if(!is_ancestor(a[i] , deep)) {
                if(cur == deep || depth[a[i]] > depth[cur]) {
                    cur = a[i];
                }
            }
        }
        if(cur == deep) {
            cout << "YES" << endl;
            continue;
        }
        ll cur_lca = lca(cur , deep);
        bool psbl = 1 ;
        for(int i = 0 ; i < k ; i++) {
            bool one = is_ancestor(a[i] , deep) || is_ancestor(a[i] , cur) ;
            bool two = depth[a[i]] >= depth[cur_lca];
            if(!one || !two) {
                psbl = 0 ;
                break;
            }
        }
        if(psbl) cout << "YES" << endl;
        else cout << "NO" << endl;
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