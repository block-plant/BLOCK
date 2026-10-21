/**
 * Author: KUNWAR
 * Date:   2026-09-17
 * Time:   00:08:27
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
    ll n , k  , d ;
    cin >> n >> k >> d; 
    vll a(n + 1) ;
    vll dist(n + 1 , -1);
    queue<ll> q;
    for(int i = 1 ; i <= k ; i++) {
        ll p ; 
        cin >> p ; 
        dist[p] = p ; 
        q.push(p);
    }
    vector<vector<pll>> adj(n + 1);
    for(int i = 1 ; i <= n - 1 ; i++) {
        ll a , b ; 
        cin >> a >> b ; 
        adj[a].push_back({b , i});
        adj[b].push_back({a , i});
    }
    set<ll> remove ; 
    // vb removed(n + 1 , false);
    while(!q.empty()) {
        ll u = q.front();
        q.pop();
        for(auto [child , edge] : adj[u]) {
            if(dist[child] == -1) {
                dist[child] = dist[u] ;
                q.push(child); 
            } 
            else if(dist[child] != dist[u]) {
                remove.insert(edge);
            }
        }
    }
    cout << remove.size() << endl;
    for(auto x : remove) {
        cout << x << ' ' ;
    }
    cout << endl;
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