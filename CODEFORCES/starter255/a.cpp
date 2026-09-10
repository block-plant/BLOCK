/**
 * Author: KUNWAR
 * Date:   2026-09-09
 * Time:   20:07:34
**/

#include <bits/stdc++.h>
#include <cmath>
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
    var(ll , x , y);
    ll ans = -1;
    f(K , 1 , 200) {
        ll cost = x * K;
        ll mined = y * K * (K + 1) * (2 * K + 1) / 6;
        ll days = K;
        if(mined <= cost) {
            ll rem = cost - mined + 1;
            ll rate = y * K * K;
            ll extra = (rem + rate - 1) / rate;
            days += extra;
            // cout << "days " << days << ' ';
        }
        // cout << mined << ' ' ;
        if(ans == -1 || days < ans) {
            ans = days;
        }
    }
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