/**
 * Author: KUNWAR
 * Date:   2026-09-16
 * Time:   22:41:43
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
    vll a(n + 1) ;
    for(int i = 1 ; i <= n ; i++) {
        cin >> a[i];
    }
    vvll  adj(n + 1);
    for(int i = 1 ; i <= n ; i++) {
        ll left = i - a[i];
        ll right = i + a[i];
        if(left >= 1 && left <= n) {
            adj[left].push_back(i);
        }
        if(right >= 1 && right <= n) {
            adj[right].push_back(i);
        }
    }
    vll dis(n + 1 , -1);
    auto bfs = [&](ll start , ll end) -> void {
        queue<ll> q ;
        vll dist(n + 1 , -1) ; 
        for(int i = 1 ; i <= n ; i++) {
            if(a[i] % 2 == start) {
                q.push(i) ;
                dist[i] = 0 ; 
            }
        }
        while(!q.empty()) {
            ll u = q.front();
            q.pop();
            for(auto child : adj[u]) {
                if(dist[child] == -1) {
                    dist[child] = dist[u] + 1 ;
                    q.push(child);
                }
            }
        }
        for(int i = 1 ; i <= n ; i++) {
            if(a[i] % 2 == end) {
                dis[i] = dist[i];
            }
        }
    };
    bfs(0 , 1);
    bfs(1 , 0);
    for(int i = 1 ; i <= n ;i++) cout << dis[i] << ' ' ;
    cout << endl;
}

int main() {
    // fastio();
    // l(t);
    ll t= 1 ; 
    while(t--) {
        solve();
    }
    return 0;
}