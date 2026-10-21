/**
 * Author: KUNWAR
 * Date:   2026-09-14
 * Time:   01:41:39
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
    var(ll , n , m) ; 
    ll sum = 0 ;
    vll d(n + 1 , 0); 
    ll root = 1 ; // default root 
    for(int i = 1 ; i <= n ; i++) {
        cin >> d[i] ;
        if(d[i] != -1) {
            sum += d[i] ; 
        } 
        else {
            root = i;
        }
    }
    if((sum & 1) && d[root] != -1) {
        cout << -1 << endl;
        return ;
    }
    vector<vector<pair<ll,ll>>> adj(n + 1);
    vll vis(n + 1 , false) ; 
    vll cur_d(n + 1 , 0) ;
    vll ans ;
    auto dfs = [&](auto&ff , ll u) -> void {
        vis[u] = true;
        for(auto [child , edge] : adj[u]) {
            if(!vis[child]) {
                ff(ff , child);
                if(d[child] != -1 && (cur_d[child] != d[child])) {
                    ans.push_back(edge);
                    cur_d[child] ^= 1 ;
                    cur_d[u] ^= 1 ;
                }
            }
        }
    };
    for(int i = 1 ; i <= m ; i++) {
        ll u , v ; 
        cin >> u >> v ; 
        adj[u].push_back({v , i});
        adj[v].push_back({u , i});
    }
    dfs(dfs , root);
    cout << ans.size() << endl;
    for(int i = 0 ; i < ans.size() ; i++) {
        cout << ans[i] << ' ' ;
    }
    cout << endl;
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