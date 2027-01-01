/**
 * Author: KUNWAR
 * Date:   2027-01-01
 * Time:   05:18:17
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

template <typename T> vector<T> in(int n) { vector<T> v(n); for (T &x : v) cin >> x; return v; }
template <typename T> void out(const vector<T> &v) { for (const T &x : v) cout << x << ' '; cout << '\n'; }
template <typename T> vector<vector<T>> create2D(size_t rows, size_t cols, T default_value = T{}) { return vector<vector<T>>(rows, vector<T>(cols, default_value)); }
template <typename T> vector<vector<T>> in2D(int r, int c) { auto v = create2D<T>(r, c); for (auto &row : v) for (T &cell : row) cin >> cell; return v; }
template <typename T> void out2D(const vector<vector<T>>& vec) { for (size_t i = 0; i < vec.size(); ++i) { for (size_t j = 0; j < vec[i].size(); ++j) { cout << vec[i][j] << (j < vec[i].size() - 1 ? " " : ""); } cout << "\n"; } }

void solve() {
    l(n);
    auto a = in<ll>(n);
    ll c1 = 0, c2 = 0, c3 = 0 ; 
    f(i , 0 , n) {
        c1 += (a[i] == 1);
        c2 += (a[i] == 2);
        c3 += (a[i] == 3);
    }
    vector<vector<vector<ld>>> dp(n + 1 , vector<vector<ld>>(n + 1 , vector<ld>(n + 1)));
    dp[0][0][0] = 0.0 ;
    f(i , 0 , c3 + 1) {
        f(j , 0 , n - i + 1) {
            f(k , 0 , n - i - j + 1) {
                if(i == 0 && j == 0 && k == 0) continue;
                dp[k][j][i] = (1 + (k ? ((double)k / n) * dp[k - 1][j][i] : 0) + (j ? ((double)j / n) * dp[k + 1][j - 1][i] : 0) + (i ? ((double)i / n) * dp[k][j + 1][i - 1] : 0)) / (1 - (double)(n - (i + j + k)) / n);
            }
        }
    }
    cout << fixed << setprecision(10) << dp[c1][c2][c3] << endl ;
}

int main() {
    fastio();
    // l(t);
    ll t = 1; 
    while(t--) {
        solve();
    }
    return 0;
}