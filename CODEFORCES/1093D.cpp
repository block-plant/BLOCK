/**
 * Author: KUNWAR
 * Date:   2026-08-30
 * Time:   23:03:48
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

const ll MOD = 998244353;

void solve() {
    var(ll , n , m);
    vector<vector<ll>> adj(n + 1);
    f(i , 0 , m) {
        var(ll , a , b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<ll> vis(n + 1 , -1);
    bool isBi = true;
    auto dfs = [&](auto&self , ll node , ll prev_color , ll&one,  ll &two) -> void {
        if(prev_color == 0) {
            one = (one * 1) % MOD; 
            two = (two * 2) % MOD ; 
        } 
        else {
            one = (one * 2) % MOD;
            two = (two * 1) % MOD;
        }
        vis[node] = prev_color ^ 1 ;
        for(auto child : adj[node]) {
            if(vis[child] == -1) {
                self(self , child , prev_color ^ 1 , one , two);
            }
            else {  
                if(vis[child] != prev_color) {
                    isBi = false ; 
                }
            }
        }
    };
    ll ans = 1 ;
    for(int i = 1 ; i <= n ; i++) {
        if(vis[i] == -1) {
            ll w1 = 1; 
            ll w2 = 1;
            dfs(dfs , i , 0 , w1 , w2);
            if(!isBi) break;
            ans = (ans * ((w1 + w2) % MOD)) % MOD; 
        }
    }  
    if(isBi) cout << ans << endl;
    else cout << 0 << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}