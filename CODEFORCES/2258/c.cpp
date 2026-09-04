/**
 * Author: KUNWAR
 * Date:   2026-08-29
 * Time:   20:49:23
**/

#include <algorithm>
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
    var(ll , n , m);
    auto a = in<ll>(n);
    ll sum = 0 ;
    f(i , 0 , n) sum += a[i];
    ll mx = *max_element(all(a));
    vll pref(mx + 2 , 0);
    f(i , 0 , n) pref[a[i]]++;
    f(i , 1 , mx + 1) pref[i] += pref[i - 1];
    auto get_cnt = [&](ll l, ll r) -> ll {
        if(l > mx) return 0LL;
        r = min(r , mx);
        return pref[r] - pref[l - 1];
    };
    vll ans(m + 1 , 0);
    f(k , 1 , m + 1) {
        if(k >= 30 || (1LL << k) > mx) {
            // cout << "*" << endl;
            ans[k] = sum; 
            continue;
        }
        ll cur_max = 0;
        ll limit = (1LL << k);
        f(y , 1 , mx + 1) {
            ll cur = 0;
            f(j , 1 , limit) {
                if(j * y > mx) break;
                cur += j * get_cnt(j * y , (j + 1) * y - 1);
            }
            ll exact = limit * y;
            // cout << cur << ' ' << exact << endl;
            if(exact <= mx) {
                cur += limit * get_cnt(exact , exact);
                // cout << cur << endl;
                cur += (limit - 1) * get_cnt(exact + 1 , mx);
            }
            cur_max = max(cur_max , cur);
        }
        ans[k] = cur_max;
    }
    f(k , 1 , m + 1) cout << ans[k] << ' ';
    cout << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}