/**
 * Author: KUNWAR
 * Date:   2026-09-15
 * Time:   05:21:47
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
    l(n);
    vvll ans(n + 1 , vll(n + 1 , 0));
    vector<vb> vis(n + 1 , vb(n + 1 , false));
    queue<pll> q ; 
    q.push({0 , 0});
    vis[0][0] = true;
    vll dx = {-2 , -2 , -1 , 1 , 2 , 2 , 1 , -1};
    vll dy = {-1 , 1 , 2 , 2 , 1 , -1 , -2 , -2};
    while(!q.empty()) {
        auto [x , y] = q.front() ; 
        q.pop() ;
        ll val = ans[x][y] ; 
        for(int i = 0 ; i < 8 ; i++) {
            ll newx = x + dx[i];
            ll newy = y + dy[i];
            if(newx >= 0 && newy >= 0 && newx < n && newy < n && !vis[newx][newy]) {
                q.push({newx , newy});
                vis[newx][newy] = true ;
                ans[newx][newy] = val + 1 ;
            }         
        }
    }
    for(int i = 0 ; i < n ; i++) {
        for(int j = 0 ; j < n ; j++) {
            cout << ans[i][j] << ' ' ;
        }
        cout << endl;
    }
}

int main() {
    // fastio();
    // l(t);
    ll t =1 ;
    while(t--) {
        solve();
    }
    return 0;
}