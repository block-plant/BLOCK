/**
 * Author: KUNWAR
 * Date:   2026-12-14
 * Time:   20:17:54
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
#define op(x) cout << (x) << "\n"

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
    var(ll , n , k);
    if(k > n + 1) {
        op("NO");
        return;
    }
    op("YES");
    if(k == 1) {
        op(1);
        op((1LL << n));
        return;
    }
    if(k == 2) {
        op(2);
        cout << 1 << ' ' << ((1LL << n) + 1) << endl ;
        return;
    }
    if(k == 3) {
        ll m = (1LL << n) - 1; 
        op(3);
        cout << 1 << ' ' << m << ' ' << (2 * m) << endl;
        return;
    }
    ll d = 1;
    fr(i , n , 1) {
        if(n / i + 1 >= k) {
            d = i;
            break;
        }
    }
    ll q = n / d;
    ll s = n % d;
    ll m = (1LL << d) + 1;
    op(q + 1);
    cout << (1LL << s);
    f(j , 0 , q) {
        cout << ' ' << (m << (s + j * d));
    }
    cout << endl ;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}