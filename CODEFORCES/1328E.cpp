/**
 * Author: KUNWAR
 * Date:   2026-09-03
 * Time:   14:44:20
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

#define BIT 30 

void solve() {
    var(ll , n , m);
    vvll adj(n + 1);
    f(i , 1 , n) {
        var(ll , u , v);
        adj[u].push_back(v);
        adj[v].push_back(u);        
    }
    vll depth(n + 1 , 0);
    vector<vector<ll>> up(BIT + 1 , vector<ll>(n + 1));
    auto dfs = [&](auto&self , ll u , ll p) -> void {
        depth[u] = depth[p] + 1 ;
        up[0][u] = p ; 
        for(int i = 1 ; i < BIT ; i++) {
            up[i][u] = up[i-1][up[i-1][u]];
        }
        for(auto child : adj[u]) {
            if(child != p) {
                self(self , child , u);
            }
        }
    };
    dfs(dfs , 1 , 0);
    auto get_k = [&](ll u , ll k) -> ll {
        for(int i = BIT - 1 ; i >= 0 ; i--) {
            if((k >> i) & 1) {
                u = up[i][u] ;
                if(u == 0) return 0 ;
            }
        }
        return u ;
    };
    for(int i = 0 ; i < m ; i++) {
        ll size ; 
        cin >> size ;
        vll a(size , 0);
        ll mx_depth = 0 ;
        ll node = 1 ;   
        for(int i = 0 ; i < size ; i++) {
            cin >> a[i];
            if(depth[a[i]] > mx_depth) {
                mx_depth = depth[a[i]];
                node = a[i];
            }
        }
        bool psbl = 1 ;
        for(int i = 0 ; i < size ; i++) {
            ll direct_parent = up[0][a[i]];
            ll remaining_height = depth[node] - depth[direct_parent];
            ll hop = get_k(node , remaining_height);
            if(hop != direct_parent) {
                psbl = 0 ; 
                break ;
            }
        }
        if(!psbl) cout << "NO" << endl;
        else cout << "YES" << endl;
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