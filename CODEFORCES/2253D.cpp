/**
 * Author: KUNWAR
 * Date:   2026-10-09
 * Time:   11:11:39
**/

#include <bits/stdc++.h>
using namespace std;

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

#define f(i,a,b) for(ll i=a;i<b;i++)
#define fr(i,a,b) for(ll i=a;i>=b;i--)
#define fkv(k, v, m) for(auto &[k, v] : m)
#define all(x) (x).begin(), (x).end()
#define get_sum(v, total) for(auto &x : v) total += x
#define cn continue
#define op(x) cout << x << "\n"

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

template <typename T> vector<T> in(int n) { vector<T> v(n); for (T &x : v) cin >> x; return v; }
template <typename T> void out(const vector<T> &v) { for (const T &x : v) cout << x << ' '; cout << '\n'; }
template<typename T> vector<vector<T>> create2D(size_t rows, size_t cols, T default_value = T{}) { return vector<vector<T>>(rows, vector<T>(cols, default_value)); }
template <typename T> vector<vector<T>> in2D(int r, int c) { auto v = create2D<T>(r, c); for (auto &row : v) for (T &cell : row) cin >> cell; return v; }
template<typename T> void out2D(const vector<vector<T>>& vec) { for (size_t i = 0; i < vec.size(); ++i) { for (size_t j = 0; j < vec[i].size(); ++j) { cout << vec[i][j] << (j < vec[i].size() - 1 ? " " : ""); } cout << "\n"; } }

void solve() {
    l(x); 
    l(y);
    ll mc = 2e18, mk = 0, mp = 0;
    for(ll k = 0 ; k * (k + 1) / 2 <= x + y ; ++k) {
        ll s = k * (k + 1) / 2;
        ll lp = max(0LL, s - y);
        ll hp = min(s, x);
        if(lp > hp) cn;
        auto ck = [&](ll p) {
            if(p >= lp && p <= hp) {
                ll q = s - p;
                ll c = (p - x) * (p - x) + (q - y) * (q - y);
                if(c < mc) {
                    mc = c;
                    mk = k;
                    mp = p;
                }
            }
        };
        ck(lp);
        ck(hp);
        ll ip = (x - y + s) / 2;
        ck(ip);
        ck(ip + 1);
        ck(ip - 1);
    }
    ll ma = -1;
    for(ll a = 0 ; a <= mk ; a++) {
        ll la = a * (a + 1) / 2;
        ll ra = la + a * (mk - a);
        // cout << "*" << ra << ' ' << la << endl;
        if(mp >= la && mp <= ra) {
            ma = a;
            break;
        }
    }
    ll ra = ma, rb = mk - ma;
    ll d = ma * (ma + 1) / 2 + ma * rb - mp;
    string res = "";
    for(ll j = 0 ; j < mk ; j++) {
        if(rb > 0 && d >= ra) {
            res += "Y";
            d -= ra;
            rb--;
        } 
        else {
            res += "X";
            ra--;
        }
        // cout << res << endl; 
    }
    cout << res << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}


