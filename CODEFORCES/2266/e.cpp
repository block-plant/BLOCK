/**
 * Author: KUNWAR
 * Date:   2026-09-21
 * Time:   22:26:40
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
    l(k);
    vll a(n);
    ll m = 0;
    f(i , 0 , n) {
        cin >> a[i];
        m = max(m , a[i]);
    }
    if(m <= k) {
        cout << 0 << endl;
        return;
    }
    vll sp(m + 1);
    f(i , 1 ,m + 1) sp[i] = i;
    for(ll i = 2 ; i * i <= m ; i++) {
        if(sp[i] == i) {
            for(ll j = i * i ; j <= m ; j += i) {
                if(sp[j] == j) {
                    sp[j] = i;
                }
            }
        }
    }
    vll dp(m + 1, 0);
    f(i , k + 1 ,m + 1) {
        dp[i] = -1;
        ll tmp = i;
        while(tmp > 1) {
            ll p = sp[tmp];
            ll cur = 1 + p * dp[i / p];
            if(dp[i] == -1 || cur < dp[i]) {
                dp[i] = cur;
            }    
            while(tmp % p == 0) {
                tmp /= p;
            }
        }
    }
    ll ans = 0;
    f(i , 0 , n) ans += dp[a[i]];
    cout << ans << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}