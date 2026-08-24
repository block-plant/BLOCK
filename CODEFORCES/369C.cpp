/**
 * Author: KUNWAR
 * Date:   2026-08-13
 * Time:   23:59:17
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
    l(n);
    vector<vector<pair<ll, ll>>> adj(n + 1);
    f(i , 1 , n) {
        var(ll, a, b , c);
        adj[a].push_back({b, c});   
        adj[b].push_back({a, c});
    }
    vll ans; 
    auto dfs = [&](auto& self, ll u , ll p , ll typ) -> bool {
        bool el = false; 
        for(auto edge : adj[u]) {
            ll v = edge.first;
            ll t = edge.second; 
            if(v != p) {
                if(self(self, v, u, t)) {
                    el = true;
                }
            }
        }
        if(typ == 2 && !el) {
            ans.push_back(u); 
            return true;      
        }
        return el; 
    };
    dfs(dfs, 1, 0, 1);
    cout << ans.size() << endl;
    for(auto x : ans) {
        cout << x << ' ';
    }
    cout << endl;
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