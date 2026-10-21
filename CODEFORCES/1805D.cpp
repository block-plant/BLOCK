/**
 * Author: KUNWAR
 * Date:   2026-09-30
 * Time:   05:03:37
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
    f(i , 0 , n - 1) {
        var(ll , u , v) ; 
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vpll dist(n + 1);
    auto bfs = [&](ll start , ll di , ll take) -> pll {
        queue<pair<ll , pll>> q ; 
        q.push({0 , {start , di}});
        ll far = start ;
        ll mx = 0 ; 
        vll distance(n + 1 , 0);
        while(!q.empty()) {
            auto [par , x] = q.front();
            q.pop();
            ll u = x.first ; 
            ll d = x.second ;
            if(take == 1) {
                dist[u].first = d ;
            }
            else {
                dist[u].second = d ;
            }
            distance[u] = d ; 
            if(distance[u] > mx) {
                mx = distance[u];
                far = u ; 
            }
            for(auto child : adj[u]) {
                if(child != par) {
                    q.push({u , {child , d + 1}});
                }
            }
        }
        return {far , mx};
    };
    auto [u , mx] = bfs(1 , 0 , 0);
    auto [a , dis] = bfs(u , 0 , 1);
    auto [b , dia] = bfs(a , 0 , 0);
    vll final(n + 1 , 0);
    for(int i = 1 ; i <= n ; i++) {
        final[i] = max(dist[i].first , dist[i].second) ;
    }
    vvll sorted(n + 1);
    for(int i = 1 ; i <= n ; i++) {
        sorted[final[i]].push_back(i);
    }
    ll cnt = 0 ; 
    vll ans(n + 1) ;
    bool done = false; 
    for(int i = 1 ; i <= n ; i++) {
        if(sorted[i].empty() && !done) {
            ans[i] = cnt + 1 ;
            continue ;
        }
        else {
            ans[i] = min(n , cnt + 1) ; 
            done = true;
            cnt += sorted[i].size();
        }
    }
    for(int i = 1 ; i <= n ; i++) {
        cout << ans[i] << ' ' ;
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