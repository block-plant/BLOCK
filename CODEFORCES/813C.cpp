/**
 * Author: KUNWAR
 * Date:   2026-09-05
 * Time:   21:52:40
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
    var(ll , n , x);
    vvll adj(n + 1);
    f(i , 1 , n) {
        var(ll ,a , b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    } 
    vpll longest(n + 1 , {0 , 0});
    vll depth(n + 1, 0);
    auto dfs = [&](auto&h , ll node , ll p) -> void {
        depth[node] = depth[p] + 1;
        longest[node].first = 1 ;
        longest[node].second = node ;  
        for(auto child : adj[node]) {
            if(child != p) {
                h(h , child , node);
                if(1 + longest[child].first > longest[node].first) {
                    longest[node].first = 1 + longest[child].first;
                    longest[node].second = longest[child].second ; 
                }
            }
        }
    };
    ll target = longest[x].second;
    auto dfs_from_x = [&](auto&dd , ll node, ll dist) -> void {
        for(auto child : adj[node]) {
            if(longest[child].first > longest[node].first) { 
                if(dist + 1 < depth[child] - 1) { 
                    target = longest[child].second ; 
                    dd(dd , child , dist + 1);
                }
            }
        }
    };
    ll ans = 0 ; 
    auto dfs_top_to_x = [&](auto&&gg , ll node , ll length , bool&found , ll p) -> void {
        if(found) return;
        if(node == target) {
            ans = length;
            found = true;
            return ; 
        }
        length++ ; 
        for(auto child : adj[node]) {
            if(child != p) {
                gg(gg , child , length , found , node);
            }
        }
    };
    dfs(dfs , 1 , 0);
    target = longest[x].second;
    dfs_from_x(dfs_from_x, x, 0);
    bool found = false ;
    dfs_top_to_x(dfs_top_to_x , 1 , 0 , found , 0);
    cout << 2 * ans << endl;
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