/**
 * Author: KUNWAR
 * Date:   2026-09-28
 * Time:   00:12:54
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
    vvll adj(n + 1);
    for(int i = 1 ; i < n ; i++) {
        var(ll , u , v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    ll mx = -1 ;
    ll far = -1 ; 
    auto dfs = [&](auto&ff , ll u , ll d , ll p) -> void {
        if(d > mx) {
            mx = d ; 
            far = u ; 
        }
        for(auto child : adj[u]) {
            if(child != p) {
                ff(ff , child , d + 1 , u);
            }
        }
    };
    dfs(dfs , 1 , 0 , 0);
    ll a = far ;  
    mx = -1 ;
    dfs(dfs , a , 0 , 0);
    ll b = far ; 
    ll dia = mx ; 
    vpll tope(n + 1);
    auto bfs = [&](ll start , ll mx , ll what) -> void {
        queue<pll> q ;
        q.push({start , mx});
        while(!q.empty()) {
            auto [u , d] = q.front();
            q.pop();
            if(what == 1) {
                tope[u].second = d ; 
                for(auto child : adj[u]) {
                    if(tope[child].second == 0) {
                        q.push({child , d + 1});
                    }
                } 
            }
            else {
                tope[u].first = d ;
                for(auto child : adj[u]) {
                    if(tope[child].first == 0) {
                        q.push({child , d + 1});
                    }
                } 
            }
        }
    };
    bfs(a , 1 , 1);
    bfs(b , 1 , 0);
    for(int u = 1 ; u <= n ; u++) {
        cout << max(tope[u].first , tope[u].second) - 1 << ' ';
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