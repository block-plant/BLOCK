/**
 * Author: KUNWAR
 * Date:   2026-09-20
 * Time:   17:59:05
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
    vll parent(n + 1 , -1);
    vb vis(n + 1 , false);
    vll depth(n + 1 , 0);
    vvll adj(n + 1);
    vvll depth_layer(n + 1);
    auto dfs = [&](auto&ff , ll u , ll d , ll p) -> void {
        depth[u] = d ; 
        parent[u] = p ; 
        vis[u] = true; 
        depth_layer[d].push_back(u);
        for(auto child : adj[u]) {
            if(!vis[child]) {
                ff(ff , child , d + 1 , u);
            }
        }
    };
    f(i , 0 , m) {
        var(ll , u , v) ;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(dfs , 1, 1 , -1);
    ll req = (n + 1) / 2 ;
    ll deep = -1; 
    f(i , 1 , n+1) {
        if(depth[i] >= req) {
            deep = i;
            break;
        }
    }
    if(deep != -1) {
        cout << "PATH" << endl;
        vll path ; 
        while(deep != -1) {
            path.push_back(deep);
            deep = parent[deep];
        }
        cout << path.size() << endl;
        for(auto x : path) {
            cout << x << ' ' ;
        }
        cout << endl;
        return;
    }
    cout << "PAIRING" << endl;
    vpll pairs ;
    f(d , 1 , n+1) {
        for(int i = 0 ; i + 1 < depth_layer[d].size() ; i += 2) {
            pairs.push_back({depth_layer[d][i] , depth_layer[d][i + 1]});
        }
    }
    cout << pairs.size() << endl;
    for(auto [x , y] : pairs) {
        cout << x << ' ' << y << endl;
    }
} 

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}
