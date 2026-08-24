/**
 * Author: KUNWAR
 * Date:   2026-08-09
 * Time:   20:29:25
**/

#include <bits/stdc++.h>
#include <cstring>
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
string s;
const ll M = 2e5 + 9 ;
const ll MOD = 998244353;
ll dp[M][3][3];
ll dfs(int pos, int prev, int pprev) {
    if(pos == s.length()) {
        return 1;
    }
    if(dp[pos][prev][pprev] != -1) {
        return dp[pos][prev][pprev];
    }
    ll ans = 0; 
    for(int d = 0 ; d <= 1 ; d++) {
        if(s[pos] != '?' && (s[pos] - '0') != d) {
            continue;
        }
        if(pprev != 2 && d == pprev) {
            continue; 
        }
        ans = (ans + dfs(pos + 1, d, prev)) % MOD;
    }
    return dp[pos][prev][pprev] = ans;
}
void solve() {
    l(n);
    cin >> s ; 
    f(i , 0 , n + 1) {
        f(j , 0 , 3) {
            f(k , 0 , 3) {
                dp[i][j][k] = -1;
            }
        }
    }
    cout << dfs(0, 2, 2) << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}