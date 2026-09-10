/**
 * Author: KUNWAR
 * Date:   2026-09-08
 * Time:   21:05:07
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
    string s ;
    cin >> s; 
    auto func = [&](ll cost) -> bool {
        vb dp(11, false); 
        dp[5] = true;
        for(char c : s) {
            vb next_dp(11, false);
            bool psbl = false;
            f(i , -5 , 6) {
                if(!dp[i + 5]) continue;
                f(j , -cost , cost + 1) {
                    if(j == 0) continue;
                    ll v = i + j;
                    // cout << v << '*' << next_dp[v + 2] << ' ' ;
                    if(v < -5 || v > 5) continue;
                    if(c == '+' && v <= 0) continue;
                    if(c == '-' && v >= 0) continue;
                    if(c == '0' && v != 0) continue;
                    // cout << c << ' ' ;
                    next_dp[v + 5] = true;
                    psbl = true;
                }
            }
            if(!psbl) return false;
            dp = next_dp;
        }
        return true;
    };
    if(s[0] == '0') {
        cout << -1 << endl ;
        return;
    }
    f(i , 1 , n) {
        if(s[i] == '0' && s[i - 1] == '0') {
            cout << -1 << endl;
            return;
        }
    }
    if(func(1)) {
        cout << 1 << endl;
    } 
    else if(func(2)) {
        cout << 2 << endl;
    } 
    else {
        cout << 3 << endl ; 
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