/**
 * Author: KUNWAR
 * Date:   2026-09-04
 * Time:   23:15:47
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

void solve() {
    var(ll , n , m , k);
    vector<string> g(n);
    for(int i = 0 ; i < n ; i++) {
        string s ; 
        cin >> s ; 
        g[i] = s ;
    }
    vector<vector<bool>> vis(n + 1 , vector<bool>(m + 1 , false));
    vll dx = {1 , -1 , 0 , 0};
    vll dy = {0 , 0 , 1 , -1};
    auto dfs = [&](auto&h , ll i , ll j) -> void {
        vis[i][j] = true;
        for(int pp = 0 ; pp < 4 ; pp++) {
            ll new_x = i + dx[pp];
            ll new_y = j + dy[pp];
            if(new_x >= 0 && new_x < n && new_y >= 0 && new_y < m && !vis[new_x][new_y] && g[new_x][new_y] == '.') {
                h(h , new_x , new_y);
            }
        }
        if(k > 0) {
            g[i][j] = 'X' ;
            k-- ; 
        }
    };
    for(int i = 0 ; i < n ; i++) {
        for(int j = 0 ; j < m ; j++) {
            if(!vis[i][j] && g[i][j] == '.') {
                dfs(dfs , i , j);
            }
        }
    }
    for(int i = 0 ; i < n ; i++) {
        for(int j = 0 ; j < m ; j++) {
            cout << g[i][j] ;
        }
        cout << endl;
    }
}

int main() {
    // fastio();
    // l(t);
    ll t = 1 ;
    while(t--) {
        solve();
    }
    return 0;
}