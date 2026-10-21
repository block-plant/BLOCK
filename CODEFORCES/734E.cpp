/**
 * Author: KUNWAR
 * Date:   2026-09-27
 * Time:   19:40:31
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
    vvll adj(n + 1);
    vll color(n + 1);
    auto bfs = [&](ll start) -> pll {
        vll dist(n + 1 , -1);
        queue<ll> q;
        q.push(start);
        dist[start] = 0;
        ll far = start ;
        ll mx = 0 ; 
        while(!q.empty()) {
            ll u  = q.front();
            q.pop();
            for(auto child : adj[u]) {
                if(dist[child] == -1) {
                    if(color[child] != color[u]) {
                        dist[child] = dist[u] + 1 ; 
                    }
                    else {
                        dist[child] = dist[u] ;
                    }
                    q.push(child);
                    if(dist[child] > mx) {
                        mx = dist[child] ; 
                        far = child ;
                    }
                }
            }
        }
        return {far , mx};
    };
    for(int i = 1 ; i <= n ; i++) {
        cin >> color[i] ; 
    }
    for(int i = 0 ; i < n - 1; i++) {
        var(ll , u , v) ;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    ll a = bfs(1).first;
    ll d = bfs(a).second;
    cout << (d + 1) / 2 << endl;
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