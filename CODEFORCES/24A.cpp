/**
 * Author: KUNWAR
 * Date:   2026-09-13
 * Time:   03:44:33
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

struct formation {
    ll to ;
    ll cost ;
    ll real ;
};

void solve() {
    var(ll , n);
    vector<vector<formation>> adj(n + 1) ;
    for(int i = 0 ; i < n ; i++) {
        ll u , v , c ; 
        cin >> u >> v >> c  ; 
        adj[u].push_back({v , c , 1});    
        adj[v].push_back({u , c , 0});
    }
    vll ans(n + 1 , 1e18); 
    ll true_ans = LLONG_MIN ; 
    auto dfs = [&](auto&ff , ll u , ll cur ,  vector<bool>&vis) -> void {
        vis[u] = true;
        ans[u] = 1e18;
        bool is_leaf = true;
        for(formation child : adj[u]) {
            ll to = child.to ; 
            ll cost = child.cost;
            ll real = child.real ; 
            if(!vis[to]) {
                is_leaf = false;
                if(real) {
                    ff(ff , to , cur , vis);
                }
                else {
                    ff(ff , to , cur + cost , vis);
                }
                ans[u] = min(ans[u] , ans[to]);
            }
            // cout << "*" << u << ' ' << ans << endl;
        }
        if(is_leaf) {
            ans[u] = cur;
        }
        // cout << "***" << u << ' ' << cur << ' ' << true_ans << endl;
        vis[u] = false;
    };  
    for(int i = 1 ; i <= n ; i++) {
        vb vis(n + 1 , false);
        dfs(dfs , i , 0 , vis);
        true_ans = max(true_ans , ans[i]);
    }
    cout << true_ans << endl ;  
}

int main() {
    fastio();
    // l(t);
    ll t =1 ; 
    while(t--) {
        solve();
    }
    return 0;
}