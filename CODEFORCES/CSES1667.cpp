/**
 * Author: KUNWAR
 * Date:   2026-09-15
 * Time:   03:30:35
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
    vvll adj(n + 1) ;
    for(int i = 0 ; i < m ; i++) {
        var(ll , u , v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    queue<ll> q ; 
    q.push(1);
    vb vis(n + 1 , false);
    vis[1] = true ;
    vll par(n + 1 , -1);
    bool psbl = false;
    while(!q.empty()) {
        ll node = q.front();
        q.pop();
        for(auto child : adj[node]) {
            if(!vis[child]) {
                par[child] = node ;
                vis[child] = true;
                if(child == n) {
                    psbl = true;
                    break;
                }
                q.push(child);
            }
            if(psbl) break;
        }
        if(psbl) break;
    }
    if(psbl) {
        ll u = n ; 
        vll ans ;
        while(u != -1) {
            ans.push_back(u);
            u = par[u];
        }
        reverse(all(ans)) ;
        cout << ans.size() << endl;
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
    ll t = 1;
    while(t--) {
        solve();
    }
    return 0;
}