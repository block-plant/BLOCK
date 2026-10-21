/**
 * Author: KUNWAR
 * Date:   2026-09-30
 * Time:   06:28:52
**/

#include <bits/stdc++.h>
#include <utility>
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
    for(int i = 0 ;  i < n - 1 ; i++) {
        ll u , v ; 
        cin >> u >> v ;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if(n == 1) {
        cout << 1 << endl;
        cout << 1 << ' ' << 0 << endl;
        return;
    }
    vll part(n + 1);
    auto bfs = [&](ll start) -> pll {
        queue<pair<ll , pll>> q ; 
        q.push({0 , {start , 0}});
        vll dis(n + 1 , -1);
        ll far = start ; 
        ll mx = 0 ;
        while(!q.empty()) {
            auto [par , x] = q.front();
            q.pop();
            ll u = x.first ; 
            ll d = x.second ; 
            dis[u] = d ;
            part[u] = par; 
            if(dis[u] > mx) {
                mx = dis[u];
                far = u ; 
            }
            for(auto child : adj[u]) {
                if(child != par && dis[child] == -1) {
                    q.push({u , {child , d + 1}});
                }
            }
        }
        return {far , mx};
    };
    auto [u , x] = bfs(1);
    auto [a , dis] = bfs(u);
    vll path ; 
    ll temp = a ; 
    while(temp != u) {
        path.push_back(temp);
        temp = part[temp];
    }
    path.push_back(u);
    if(dis % 4 == 3) {
        ll idx = (dis - 1) / 2;
        ll p = path[path.size() / 2 - 1]; 
        ll q = path[path.size() / 2];             
        cout << idx + 1 << endl;
        for(int d = 1 ; d <= idx ; d += 2) {
            cout << p << ' ' << d << endl;
            cout << q << ' ' << d << endl;
        }
    } 
    else {
        ll idx = (dis + 1) / 2 ;
        ll node = path[path.size() / 2];
        cout << idx + 1 << endl;
        for(int d = 0 ; d <= idx ; d++) {
            cout << node << ' ' << d << endl;
        }
    }
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}



