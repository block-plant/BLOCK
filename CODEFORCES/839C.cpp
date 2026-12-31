/**
 * Author: KUNWAR
 * Date:   2026-12-29
 * Time:   23:55:53
**/

#include <bits/stdc++.h>
#include <iomanip>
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
#define op(x) cout << x << "\n"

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
    vvll adj(n);
    f(i , 0 , n - 1) {
        var(ll , u , v);
        u-- ; v-- ; 
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<ld> dp(n , 0);
    queue<pll> q ; 
    q.push({0 , -1});
    dp[0] = 1;
    while(!q.empty()) {
        auto [u , par] = q.front();
        q.pop();
        ll sz = adj[u].size() ;
        if(par != -1) sz-- ;
        for(auto v : adj[u]) {
            if(v == par) continue ;
            dp[v] +=  (dp[u] / sz) ;
            q.push({v , u});
        }
    }
    ld ans = 0.0 ; 
    f(i , 1 , n) {
        ans += dp[i];
    }
    cout << fixed << setprecision(10) << ans << endl ;
}

int main() {
    fastio();
    // l(t);
    ll t = 1; 
    while(t--) {
        solve();
    }
    return 0;
}