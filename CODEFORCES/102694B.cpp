/**
 * Author: KUNWAR
 * Date:   2026-08-20
 * Time:   21:09:27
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

void dfs(ll u, ll p, ll d, const vvll& adj, vll& dist) {
    dist[u] = d;
    for(auto v : adj[u]) {
        if(v != p) {
            dfs(v, u, d + 1, adj, dist);
        }
    }
}

void solve() {
    l(n);
    vvll adj(n + 1);
    f(i , 0 , n - 1) {
        var(ll , u , v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if(n == 1) {
        cout << 1 << endl;
        return ;
    }
    vll dist1(n + 1 , 0);
    dfs(1, 0, 0, adj, dist1);
    ll mx = 1;
    f(i , 1 , n + 1) {
        if(dist1[i] > dist1[mx]) {
            mx = i;
        }
    }
    vll dist(n + 1, 0);
    dfs(mx , 0, 0, adj, dist);
    ll two = 1;
    f(i , 1 , n + 1) {
        if(dist[i] > dist[two]) {
            two = i;
        }
    }
    ll diameter = dist[two]; 
    vll dist2(n + 1, 0);
    dfs(two , 0, 0, adj, dist2);
    f(i , 1 , n + 1) {
        ll contri = max(dist[i], dist2[i]);
        cout << max(diameter , 1 + contri) << ' ';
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