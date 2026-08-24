/**
 * Author: KUNWAR
 * Date:   2026-08-16
 * Time:   21:54:48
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
    auto a = in<ll>(n);
    vvll adj(n);
    vll ans(n);
    vll subtree(n , 1);
    f(i , 1 , n) {
        var(ll , x , y);
        x-- ;
        y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    auto dfs = [&](auto&self , ll u , int par) -> void {
        for(auto&child : adj[u]) {
            if(child != par) {
                self(self , child , u);
                subtree[u] += subtree[child];
                ans[u] += ans[child] + ((a[u] ^ a[child]) * subtree[child]);
            }
        }
    };
    auto dfs2 = [&](auto&self, ll node , ll par , ll val) -> void {
        val += (a[node] ^ a[par]) * (n - 2 * subtree[node]);
        ans[node] = val;
        for(auto child : adj[node]) {
            if(child != par) self(self , child , node , val) ;
        }
    };
    dfs(dfs , 0 , 0);
    dfs2(dfs2 , 0 ,0 , ans[0]);
    out(ans);
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}