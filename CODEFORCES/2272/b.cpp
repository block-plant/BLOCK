/**
 * Author: KUNWAR
 * Date:   2026-10-26
 * Time:   20:30:54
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
    l(n);
    string g[2];
    cin >> g[0] >> g[1];
    ll r0 = 0, r1 = 0;
    f(j , 0 , n) {
        if(g[0][j] == 'f') r0++;
        if(g[1][j] == 'f') r1++;
    }
    ll chg = abs(r0 - r1);
    ll row = (r0 > r1) ? 0 : 1;
    ll m = 0;
    ll j = 0 ;
    while(j < n) {
        if(g[row][j] == 'f' && g[row][j + 1] == 'f') {
            m++;
            j += 2; 
        } 
        else {
            j++;
        }
    }
    if(chg <= 2 * m) {
        cout << (chg % 2) << endl;
    } 
    else {
        cout << (chg - 2 * m) << endl ;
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


