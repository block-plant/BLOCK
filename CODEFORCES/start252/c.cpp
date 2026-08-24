/**
 * Author: KUNWAR
 * Date:   2026-08-19
 * Time:   20:31:32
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
ll pow2(ll base, ll exp) {
    ll res = 1;
    base = base % MOD;
    while(exp > 0) {
        if(exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}
void solve() {
    l(n);
    vll freq(n + 5, 0);
    f(i , 0 , n) {
        l(x);
        if(x <= n + 1) {
            freq[x]++;
        }
    }
    vll power(n + 5, 0);
    f(i , 0 , n + 2) {
        power[i] = (pow2(2, freq[i]) - 1 + MOD) % MOD;
    }
    ll ans = power[0];
    ll prev2 = 1;    
    ll prev1 = power[0];   
    f(i , 1 , n + 2) {
        ll cur = (prev1 * power[i]) % MOD;
        ans = (ans + cur) % MOD;
        ll w = (power[i] * prev2) % MOD;
        ans = (ans + w) % MOD;
        prev2 = prev1;
        prev1 = cur;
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