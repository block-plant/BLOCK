/**
 * Author: KUNWAR
 * Date:   2026-09-09
 * Time:   07:13:27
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
    vvll adj(n + 1);
    for(int i = 0 ; i < m ; i++) {
        var(ll , a , b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    bool psbl = true;
    vll group(n + 1 , -1);
    auto dfs = [&](auto&dfs , ll node , ll color) -> void {
        group[node] = color ;
        for(auto child : adj[node]) {
            if(group[child] == -1) {
                dfs(dfs , child , 3 - color);
            }
            else if(group[child] == group[node]) {
                psbl = false;
            }
        }
    };
    for(int i = 1 ; i <= n ; i++) {
        if(group[i] == -1) {
            dfs(dfs , i , 1);
        }
    }
    if(!psbl) {
        cout << "IMPOSSIBLE" << endl;
    }
    else {
        for(int i = 1 ; i <= n ; i++) {
            cout << group[i] << ' ' ;
        }
        cout << endl;
    }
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