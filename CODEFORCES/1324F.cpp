/**
 * Author: KUNWAR
 * Date:   2026-10-19
 * Time:   22:24:59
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

const ll MAXN = 200005;
vll adj[MAXN];
ll a[MAXN];
ll dp[MAXN];
ll ans[MAXN];

void dfs_in(ll u , ll p) {
    dp[u] = (a[u] == 1) ? 1 : -1;
    for(ll v : adj[u]) {
        if(v != p) {
            dfs_in(v , u);
            dp[u] += max(0LL , dp[v]);
        }
    }
}

void dfs_out(ll u , ll p , ll contri) {
    ans[u] = dp[u] + max(0LL , contri);
    for(int v : adj[u]) {
        if(v != p) {
            int nxt = ans[u] - max(0LL , dp[v]);
            dfs_out(v , u , nxt);
        }
    }
}

void solve() {
    l(n);
    f(i , 1 , n + 1) {
        cin >> a[i];
    }
    f(i , 0 , n - 1) {
        ll u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs_in(1, 0);
    dfs_out(1, 0, 0);
    f(i , 1 , n + 1) cout << ans[i] << ' ';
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