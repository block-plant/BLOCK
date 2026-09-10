/**
 * Author: KUNWAR
 * Date:   2026-09-06
 * Time:   23:30:17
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

template <typename T> vector<T> in(int n) { vector<T> v(n); for (T &x : v) cin >> x; return v; }
template <typename T> void out(const vector<T> &v) { for (const T &x : v) cout << x << ' '; cout << '\n'; }
template<typename T> vector<vector<T>> create2D(size_t rows, size_t cols, T default_value = T{}) { return vector<vector<T>>(rows, vector<T>(cols, default_value)); }
template <typename T> vector<vector<T>> in2D(int r, int c) { auto v = create2D<T>(r, c); for (auto &row : v) for (T &cell : row) cin >> cell; return v; }
template<typename T> void out2D(const vector<vector<T>>& vec) { for (size_t i = 0; i < vec.size(); ++i) { for (size_t j = 0; j < vec[i].size(); ++j) { cout << vec[i][j] << (j < vec[i].size() - 1 ? " " : ""); } cout << "\n"; } }

void solve() {
    l(n);
    auto a = in<int>(n);
    s(s);
    vll c ;
    ll ones = 0;
    f(i , 0 , n) {
        if(a[i] == 1) {
            ones++;
        } 
        else {
            c.push_back(ones);
        }
    }
    reverse(all(c));
    ll k = c.size();
    vll pref(k + 1, 0);
    f(i , 0 , k) {
        pref[i+1] = pref[i] + c[i];
    }
    ll x = 0;
    ll y = 0;
    ll idx = k;
    auto get = [&]() -> ll {
        while(idx > 0 && c[idx - 1] <= x) {
            idx--;
        }
        if(y >= idx) return 0;
        // cout << "#" << endl;
        ll cur = (pref[idx] - pref[y] - 1LL * (idx - y) * x) ;
        return cur;
    };
    cout << get();
    f(i , 0 , n) {
        if(s[i] == '1') {
            x++;
        } 
        else {
            y++;
        }
        cout << ' ' << get();
    }
    cout << endl;
}

int main() {
    // fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}