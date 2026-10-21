/**
 * Author: KUNWAR
 * Date:   2026-10-21
 * Time:   21:00:20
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

ll solve_for_n(ll x) {
    ll low = 0, high = 2000000; 
    ll max_n = 0;
    while(low <= high) {
        ll mid = low + (high - low) / 2;
        __int128 n = mid;
        __int128 val = n * n * n + 11 * n;
        __int128 target = (__int128)6 * x;
        
        if(val <= target) {
            max_n = mid;       
            low = mid + 1;    
        } 
        else {
            high = mid - 1;   
        }
    }
    if(max_n * max_n * max_n + 11 * max_n != 6 * x) max_n++ ;
    return max_n;
}

void solve() {
    l(n);
    ll ans = solve_for_n(n);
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