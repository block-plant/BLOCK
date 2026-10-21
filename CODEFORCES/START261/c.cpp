/**
 * Author: KUNWAR
 * Date:   2026-10-21
 * Time:   20:40:48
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
#define op(x) cout << x << "\n"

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
    l(start);
    l(d);
    auto check = [&](const ll n) -> pll {
        ll k = n ;
        ll val = n ; 
        ll cnt = 1 ; 
        while(k > 0) {
            ll t = k % 10 ; 
            if(t == d) {
                ll ch = val % cnt ;
                return {cnt , ch} ;
            }
            k = k / 10 ;
            cnt = cnt * 10 ; 
        }
        return {0 , 0} ; 
    };
    auto chk = [&](const ll n) -> bool {
        ll c = n;
        while(c > 0) {
            ll t = c % 10;
            if(t == d) return true ;
            c = c/10 ; 
        }
        return false;
    };
    ll num = start ; 
    while(1) {
        auto [add , sub] = check(num);
        if(add == 0) {
            break;
        }
        num = num + add - sub ; 
    }
    cout << num << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}