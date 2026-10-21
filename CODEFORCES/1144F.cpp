/**
 * Author: KUNWAR
 * Date:   2026-09-12
 * Time:   14:53:29
**/

#include <bits/stdc++.h>
#include <ostream>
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

string processMatches(const vpll& v1, const vpll& v2) {
    map<pll , ll> v1_map;
    string str ;
    for(int j = 0 ; j < v1.size() ; j++) {
        ll a = v1[j].first;
        ll b = v1[j].second;
        v1_map[{min(a, b), max(a, b)}] = j;
    }
    for(int i = 0 ; i < v2.size() ; ++i) {
        ll a = v2[i].first;
        ll b = v2[i].second;
        auto it = v1_map.find({min(a, b), max(a, b)});
        if(it != v1_map.end()) {
            ll j = it->second;
            if(v1[j].first == a && v1[j].second == b) {
                str += '0';
            } 
            else {
                str += '1' ; 
            }
        }
    }
    return str;
}

void solve() {
    var(ll , n , m);
    vvll adj(n + 1);
    vpll old_adj ; 
    for(int i = 0 ; i < m ; i++) {
        var(ll , u , v);
        adj[u].push_back(v);
        adj[v].push_back(u);
        old_adj.push_back({u , v});
    }
    vll vis(n + 1 , -1);
    bool psbl = true;
    vpll new_adj;
    auto dfs = [&](auto&hh , ll u , ll p , ll color) -> void {
        vis[u] = color;
        // if(color == 1) {
        //     new_adj.push_back({u , p});  
        // }
        // else {
        //     new_adj.push_back({p , u});
        // }
        for(auto child : adj[u]) {
            if(vis[child] == -1) {
                hh(hh , child , u , 1 - color);
            }
            else if(vis[child] == color) {
                psbl = false ;
            }
        }
    };
    dfs(dfs , 1 , 0 , 1);
    if(!psbl) {
        cout << "NO" << endl;
        return ;
    }
    // string ans = processMatches(old_adj , new_adj);
    cout << "YES" << endl;
    string ans ;
    for(auto [l , r] : old_adj) {
        if(vis[l] == 0) {
            ans += '0' ;
        }
        else ans += '1' ;
    }
    cout << ans << endl;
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