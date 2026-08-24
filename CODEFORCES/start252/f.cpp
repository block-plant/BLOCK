/**
 * Author: KUNWAR
 * Date:   2026-08-19
 * Time:   21:42:58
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
struct Node { ll c = 0, s = 0, w = 0; };
vector<Node> tree;

void upd(int u, int l, int r, int x, ll v, int dir) {
    if (l == r) {
        tree[u].c += dir;
        tree[u].s += dir * v;
        tree[u].w = tree[u].c * (tree[u].c + 1) / 2 * v;
        return;
    }
    int m = l + (r - l) / 2;
    (x <= m) ? upd(2 * u, l, m, x, v, dir) : upd(2 * u + 1, m + 1, r, x, v, dir);
    
    tree[u].c = tree[2 * u].c + tree[2 * u + 1].c;
    tree[u].s = tree[2 * u].s + tree[2 * u + 1].s;
    tree[u].w = tree[2 * u].w + tree[2 * u + 1].w + tree[2 * u].c * tree[2 * u + 1].s;
}

template <typename T> vector<T> in(int n) { vector<T> v(n); for (T &x : v) cin >> x; return v; }
template <typename T> void out(const vector<T> &v) { for (const T &x : v) cout << x << ' '; cout << '\n'; }
template<typename T> vector<vector<T>> create2D(size_t rows, size_t cols, T default_value = T{}) { return vector<vector<T>>(rows, vector<T>(cols, default_value)); }
template <typename T> vector<vector<T>> in2D(int r, int c) { auto v = create2D<T>(r, c); for (auto &row : v) for (T &cell : row) cin >> cell; return v; }
template<typename T> void out2D(const vector<vector<T>>& vec) { for (size_t i = 0; i < vec.size(); ++i) { for (size_t j = 0; j < vec[i].size(); ++j) { cout << vec[i][j] << (j < vec[i].size() - 1 ? " " : ""); } cout << "\n"; } }

void solve() {
    var(ll , n , q);
    vll a(n + 1), temp(n + 1), diff;
    for(int i = 1; i <= n; i++) cin >> a[i];
    temp = a;
    vpll queries(q);
    auto add_diff = [&](int i) { 
        if(i > 0 && i < n) diff.push_back(temp[i + 1] - temp[i]); 
    };
    // used seg... tree 
    f(i , 0 , n) add_diff(i);
    f(i , 0 , q) {
        cin >> queries[i].first >> queries[i].second;
        temp[queries[i].first] = queries[i].second;
        add_diff(queries[i].first - 1);
        add_diff(queries[i].first);
    }
    sort(diff.begin(), diff.end());
    diff.erase(unique(diff.begin(), diff.end()), diff.end());
    int m = diff.size();
    tree.assign(4 * max(1, m) + 5, Node());
    auto get_id = [&](ll v) { 
        return lower_bound(diff.begin(), diff.end(), v) - diff.begin() + 1; 
    };
    auto mod = [&](int i, int dir) -> void  {
        if(i > 0 && i < n) {
            upd(1, 1, m, get_id(a[i + 1] - a[i]), a[i + 1] - a[i], dir);
        }
    };
    
    f(i , 1 , n) mod(i, 1);
    for(auto& [idx, x] : queries) {
        mod(idx - 1, -1); mod(idx, -1); 
        a[idx] = x;                    
        mod(idx - 1, 1);  mod(idx, 1);  
        cout << (ll)n * a[1] + (ll)n * tree[1].s - tree[1].w << endl;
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