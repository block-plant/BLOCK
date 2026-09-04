/**
 * Author: KUNWAR
 * Date:   2026-08-31
 * Time:   03:39:06
**/

#include <bits/stdc++.h>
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

#define MAX_BIT 31

void solve() {
    var(ll , n , q);
    vector<vector<ll>> adj(n + 1);
    f(i , 1 , n) {
        var(ll , a , b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    } 
    vector<ll> depth(n + 1 , -1);
    vector<vector<ll>> up(MAX_BIT , vector<ll>(n + 1));
    auto dfs = [&](auto &self , ll u , ll p , ll d) -> void {
        depth[u] = d ; 
        up[0][u] = p ; 
        for(int i = 1 ; i < MAX_BIT ; i++) {
            up[i][u] = up[i-1][up[i-1][u]];
        }
        for(auto child : adj[u]) {
            if(child != p && depth[child] == -1) {
                self(self , child , u , d + 1);
            }
        }
    };
    dfs(dfs , 1 , 0 , 0);
    auto get_k = [&](ll u , ll k) -> ll {
        for(int i = MAX_BIT - 1 ; i >= 0 ; i--) {
            if((k >> i) & 1) {
                u = up[i][u] ;
                if(u == 0) {
                    return 0 ; 
                }
            }
        }
        return u;
    };
    for(int i = 0 ; i < q ; i++) {
        ll a , b ;
        cin >> a >> b; 
        ll old_a = a;
        ll old_b = b;
        if(depth[a] < depth[b]) {
            b = get_k(b , depth[b] - depth[a]);
        }
        else if(depth[a] > depth[b]) {
            a = get_k(a , depth[a] - depth[b]);
        }
        if(a == b) {
            cout << abs(depth[old_a] - depth[old_b]) << endl;
            continue ; 
        }
        for(int j = MAX_BIT - 1 ; j >= 0 ; j--) {
            if(up[j][a] != up[j][b]) {
                a = up[j][a];
                b = up[j][b];
            }
        }
        cout << depth[old_a] + depth[old_b] - 2 * depth[up[0][a]] << endl;  
    }
}

int main() {
    fastio();
    // l(t);
    ll t = 1 ;
    while(t--) {
        solve();
    }
    return 0;
}