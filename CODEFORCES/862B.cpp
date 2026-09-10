/**
 * Author: KUNWAR
 * Date:   2026-09-10
 * Time:   01:43:46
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
    vvll adj(n + 1) ;
    for(int i = 0 ; i < n - 1 ; i++) {
        var(ll , a , b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vll team(n + 1);
    vb vis(n + 1 , false);
    auto dfs = [&](auto&dd , ll node , ll color) -> void {
        team[node] = color ;
        vis[node] = true;
        for(auto child : adj[node]) {
            if(!vis[child]) {
                dd(dd , child , 3 - color);
            }
        }
    };
    for(int i = 1 ; i <= n ; i++) {
        if(!vis[i]) {
            dfs(dfs , i , 1);
        }
    }
    ll ans = 0 ;
    ll one = 0 ;
    f(i , 1 , n + 1) if(team[i] == 1) one++ ;
    for(int i = 1 ; i <= n ; i++) {
        if(team[i] == 2) {
            ans += (one - adj[i].size());
        }
    }
    cout << ans << endl;
}

int main() {
    // fastio();
    // l(t);
    ll t = 1;
    while(t--) {
        solve();
    }
    return 0;
}