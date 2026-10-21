/**
 * Author: KUNWAR
 * Date:   2026-09-23
 * Time:   21:51:24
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

struct Edge {
    ll v , idx ; 
};

const ll MAXN = 4e5 + 5 ;
vector<Edge> adj[MAXN];
ll depth[MAXN];
ll dp[MAXN];
bool vis[MAXN];
bool used[MAXN];
pll ans[MAXN];

vll st ; 
ll max_size = 0 ;
ll bst = 1 ;

void dfs(ll u , ll p) {
    vis[u] = true; 
    st.push_back(u);
    for(auto edge : adj[u]) {
        ll v = edge.v ; 
        if(v == p) continue ;
        if(vis[v]) {
            if(depth[v] < depth[u]) {
                dp[u]++ ;
                dp[v]-- ; 
            }
        }
        else {
            depth[v] = depth[u] + 1; 
            dfs(v , u);
            dp[u] += dp[v];
            if(dp[v] == 0) {
                ll cur = 0 ; 
                ll is = v ;
                while(true) {
                    ll pop = st.back();
                    st.pop_back();
                    cur++ ; 
                    if(pop == v) break;
                }
                if(cur > max_size) {
                    max_size = cur ;
                    bst = is ; 
                }
            }
        }
    }
}

void ddfs(ll u) {
    vis[u] = true;
    for(auto edge : adj[u]) {
        ll v = edge.v;
        ll idx = edge.idx; 
        if(used[idx]) continue ; 
        used[idx] = true ;
        ans[idx] = {v , u};
        if(!vis[v]) ddfs(v); 
    }
}


void solve() {
    var(ll , n , m);
    f(i , 1 , m + 1) {
        var(ll , u , v);
        adj[u].push_back({v , i});
        adj[v].push_back({u , i});
    }
    depth[1] = 1 ;
    dfs(1 , 0);           
    ll root = st.size();
    if(root > max_size) {
        max_size = root ;
        bst = st.back();
    }
    fill(vis + 1 , vis + n + 1 , false);
    ddfs(bst);
    cout << max_size << endl;
    f(i , 1 , m + 1) {
        cout << ans[i].first << ' ' << ans[i].second << endl;
    }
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