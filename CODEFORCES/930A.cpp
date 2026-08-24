/**
 * Author: KUNWAR
 * Date:   2026-08-10
 * Time:   23:16:01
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
    for(int i = 2 ; i <= n ; i++) {
        ll a ; 
        cin >> a ;
        adj[a].push_back(i);
    }
    queue<ll> q;
    q.push(1);
    vll dp(n + 1 , 0);
    vll freq(n + 1 , 0);
    while(!q.empty()) {
        ll cur = q.front();
        q.pop();
        for(auto child : adj[cur]) {
            dp[child] = dp[cur] + 1;
            q.push(child);
        }
    }
    for(int i = 1 ; i <= n ; i++) {
        freq[dp[i]]++ ;
    }
    ll ans = 0 ;
    for(auto x : freq) {
        ans += (x & 1);
    }
    cout << ans << endl;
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