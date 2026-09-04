/**
 * Author: KUNWAR
 * Date:   2026-08-30
 * Time:   20:22:03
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

#define MAX_BIT 32 

void solve() {
    var(ll , n , q);
    vvll adj(n + 1);
    f(i , 2 , n + 1) {
        l(x);
        adj[x].push_back(i);
    }
    vector<vector<ll>> up(MAX_BIT , vector<ll>(n + 1));
    vector<ll> depth(n + 1 , 0);
    auto dfs = [&](auto &self , ll x , ll p , ll d) -> void {
        depth[x] = d + 1 ;
        up[0][x] = p;
        for(int i = 1 ; i < MAX_BIT ; i++) {
            up[i][x] = up[i - 1][up[i - 1][x]];
        }
        for(auto child : adj[x]) {
            if(child != p) {
                self(self , child , x , d + 1);
            } 
        }
    };
    dfs(dfs , 1 , 0 , 0);
    auto get_k = [&](ll x , ll k) -> ll {
        for(int i = MAX_BIT - 1 ; i >= 0 ; i--) {
            if((k >> i) & 1) {
                x = up[i][x] ;
                if(x == 0) return 0 ; 
            }
        }
        return x; 
    };
    for(int i = 0 ; i < q ; i++) {
        ll x , y ; 
        cin >> x >> y ; 
        if(depth[x] > depth[y]) {
            x = get_k(x , depth[x] - depth[y]);
        }
        else if(depth[x] < depth[y]) {
            y = get_k(y , depth[y] - depth[x]);
        }
        if(x == y) {
            cout << x << endl; 
            continue ;
        }
        for(int i = MAX_BIT - 1 ; i >= 0 ; i--) {
            if(up[i][x] != up[i][y]) {
                x = up[i][x];
                y = up[i][y];
            }
        }
        cout << up[0][x] << endl;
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