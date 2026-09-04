/**
 * Author: KUNWAR
 * Date:   2026-08-30
 * Time:   14:24:06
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
    var(ll , n , q);
    vvll adj(n + 1) ;
    f(i , 2 , n + 1) {
        l(x);
        adj[x].push_back(i);
    }     
    vector<vector<ll>> up(n + 1 , vector<ll>(32 , 0));
    auto dfs = [&](auto&self , ll x , ll p) -> void {
        up[x][0] = p ; 
        f(i , 1 , 32) {
            up[x][i] = up[up[x][i - 1]][i - 1];
        }
        for(auto child : adj[x]) {
            if(child != p) {
                self(self , child , x) ;
            }
        }
    };
    auto get_k = [&](ll u , ll k) -> void {
        f(i , 0 , 32) {
            if((k >> i) & 1) {
                u = up[u][i];
                if(u == 0) {
                    cout << -1 << endl;
                    return;
                }
            }
        }
        cout << u << endl;
    };
    dfs(dfs , 1 , 0);
    while(q--) {
        var(ll , x , k);
        get_k(x , k) ;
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