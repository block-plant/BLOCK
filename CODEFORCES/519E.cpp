/**
 * Author: KUNWAR
 * Date:   2026-08-31
 * Time:   05:22:38
**/

#include <bits/stdc++.h>
#include <cmath>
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

#define MAX_BIT 32

void solve() {
    l(n);
    vector<vector<ll>> adj(n + 1);
    f(i , 0 ,  n-1) {
        ll a , b; 
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<vector<ll>> up(MAX_BIT , vector<ll>(n + 1));
    vector<ll> depth(n + 1, 0);
    vector<ll> size(n + 1 , 0);
    auto dfs = [&](auto&self, ll u , ll p , ll d) -> void {
        depth[u] = d;
        up[0][u] = p ;
        size[u] = 1 ; 
        for(int i = 1 ; i < MAX_BIT ; i++) {
            up[i][u] = up[i-1][up[i-1][u]];
        }
        for(auto child : adj[u]) {
            if(child != p && depth[child] == 0) {
                self(self , child , u , d + 1);
                size[u] += size[child];
            }
        }
    };
    dfs(dfs , 1 , 0 , 0);
    auto get_k = [&](ll u , ll k) -> ll {
        for(int i = MAX_BIT - 1 ; i >= 0 ; i--) {
            if((k >> i) & 1) {
                u = up[i][u];
                if(u == 0) {
                    return 0 ;
                }
            }
        }
        return u;
    };
    auto lca = [&](ll a , ll b) -> ll {
        if(depth[a] < depth[b]) swap(a, b);
        a = get_k(a, depth[a] - depth[b]);
        if(a == b) return a;
        for(int i = MAX_BIT - 1 ; i >= 0 ; i--) {
            if(up[i][a] != up[i][b]) {
                a = up[i][a];
                b = up[i][b];
            }
        }
        return up[0][a];
    };
    ll m ;
    cin >> m ;
    for(int i = 0 ; i < m ; i++) {
        ll a , b; 
        cin >> a >> b; 
        if(a==b) {
            cout << n << endl;
            continue;
        }
        ll node = lca(a, b);
        ll dist = depth[a] + depth[b] - 2 * depth[node];
        if(dist % 2 != 0) {
            cout << 0 << endl;
            continue;
        }
        ll half = dist / 2;
        if(depth[a] == depth[b]) {
            ll u = get_k(a, half - 1);
            ll v = get_k(b, half - 1);
            cout << n - size[u] - size[v] << endl;
        }
        else {
            if(depth[a] < depth[b]) swap(a, b);
            ll new_a = get_k(a, half);
            ll u = get_k(a, half - 1);
            cout << size[new_a] - size[u] << endl;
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