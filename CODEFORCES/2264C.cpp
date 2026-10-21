/**
 * Author: KUNWAR
 * Date:   2026-09-22
 * Time:   23:24:55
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

const ll MOD = 998244353;
const ll MAXN = 200005;
ll inv[MAXN];
ll h[MAXN];
ll fact[MAXN];

void precompute() {
    inv[1] = 1;
    f(i , 2 , MAXN) {
        inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;
    }
    h[0] = 0;
    f(i , 1 , MAXN) {
        h[i] = (h[i - 1] + inv[i]) % MOD;
    }
    fact[0] = 1;
    f(i , 1 , MAXN) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
}

void solve() {
    int n;
    cin >> n;
    auto a = in<ll>(n);
    if(n == 1) {
        cout << 0 << endl ;
        return;
    }
    sort(all(a));    
    ll ans = 0;
    ll fn = fact[n - 1];
    f(j , 1 , n) {
        // cout << ans << ' ' << j << endl; 
        ll sj = (h[n - 1] - h[n - (j+1)] + MOD) % MOD;
        ll cur = fn * sj % MOD;
        // cout << "******" << cur << "--" << sj << endl;
        ans = (ans + a[j] % MOD * cur) % MOD;
    }
    ll sub = 0;
    f(i , 0 , n - 1) {
        sub = (sub+ (a[i] % MOD)) % MOD;
    }
    sub = (sub * fn) % MOD;
    ans = (ans - sub + MOD) % MOD;
    cout << ans << endl;
}

int main() {
    fastio();
    precompute();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}