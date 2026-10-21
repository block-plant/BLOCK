/**
 * Author: KUNWAR
 * Date:   2026-09-24
 * Time:   19:22:02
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
    vll indeg(n + 1);
    vll ans ;
    for(int i = 0 ; i < m ; i++) {
        var(ll , u , v);
        adj[u].push_back(v);
    }
    for(int i = 1 ; i <= n ; i++) {
        for(auto child : adj[i]) {
            indeg[child]++ ;
        }
    }
    queue<ll> q ; 
    for(int i = 1 ; i <= n ; i++) {
        if(indeg[i] == 0) {
            q.push(i); 
        }
    }
    while(!q.empty()) {
        ll u = q.front();
        q.pop();
        ans.push_back(u);
        for(auto child : adj[u]) {
            indeg[child]-- ;
            if(indeg[child] == 0) {
                q.push(child);
            }
        }
    }
    if(ans.size() == n) {
        for(auto x : ans) {
            cout << x << ' ' ;
        }
        cout << endl;
    }
    else {
        cout << "IMPOSSIBLE" << endl;
    }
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