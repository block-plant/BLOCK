/**
 * Author: KUNWAR
 * Date:   2027-01-01
 * Time:   08:12:59
**/

#include <bits/stdc++.h>
#include <iomanip>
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
    l(n);
    vector<vector<ld>> a(n , vector<ld>(n));
    f(i , 0 , n) {
        f(j , 0 , n) cin >> a[i][j];
    }
    vector<ld> dp((1 << n)) ; 
    dp[(1 << n) - 1] = 1.0 ; 
    fr(mask , (1 << n) - 1 , 0) {
        ll alive = __builtin_popcount(mask);
        if(alive <= 1) continue ;
        ll p = alive * (alive - 1) / 2 ; 
        f(i , 0 , n) {
            if(!(mask & (1 << i))) continue ;
            f(j , i + 1 , n) {
                if(!(mask & (1 << j))) continue ;
                dp[mask ^ (1 << i)] += dp[mask] * ((double)a[j][i] / p);
                dp[mask ^ (1 << j)] += dp[mask] * ((double)a[i][j] / p);
            }
        }
    }
    f(i , 0 , n) {
        cout << fixed << setprecision(10) << dp[(1 << i)] << ' '; 
    }
    cout << endl;
}

int main() {
    fastio();
    // l(t);
    ll t =1 ;
    while(t--) {
        solve();
    }
    return 0;
}