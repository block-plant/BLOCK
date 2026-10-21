/**
 * Author: KUNWAR
 * Date:   2026-09-15
 * Time:   04:15:37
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
    var(ll , n , m);
    vector<string> g(n) ;
    ll x = 0 , y = 0 ;  
    ll a = 0 , b = 0 ; 
    for(int i = 0 ; i < n ; i++) {
        cin >> g[i] ;
        for(int j = 0 ; j < g[i].size() ; j++) {
            if(g[i][j] == 'A') {
                x = i ;
                y = j ;
            }
            if(g[i][j] == 'B') {
                a = i ;
                b = j ;
            }
        }
    }
    queue<pll> q ;
    q.push({x , y}) ;
    vector<vector<bool>> vis(n + 1 , vector<bool>(m + 1 , false));
    vis[x][y] = true;
    vector<vector<pair<pair<ll , ll> , string>>> par(n + 1 , vector<pair<pair<ll , ll> , string>>(m + 1));
    vll dx = {1 , -1 , 0 , 0};
    vll dy = {0 , 0 , 1 , -1};
    vector<string> arr = {"D" , "U" , "R" , "L"};
    bool psbl = false; 
    while(!q.empty()) {
        auto [curx , cury] = q.front();
        q.pop();
        for(int i = 0 ; i < 4 ; i++) {
            ll newx = curx + dx[i];
            ll newy = cury + dy[i];
            string dir = arr[i] ;
            if(newx >= 0 && newy >= 0 && newx < n && newy < m && !vis[newx][newy] && g[newx][newy] != '#') {
                vis[newx][newy] = true;
                par[newx][newy].first = {curx , cury} ;
                par[newx][newy].second = dir ;  
                if(g[newx][newy] == '.') {
                    q.push({newx , newy});
                }
                else if(g[newx][newy] == 'B') {
                    psbl = true;
                    break;
                }
            }
        }
        if(psbl) break;
    }
    if(psbl) {
        pll d = {a , b};
        string ans ; 
        while(g[d.first][d.second] != 'A') {
            ans += (par[d.first][d.second].second) ;
            d = par[d.first][d.second].first ;
        }
        cout << "YES" << endl;
        cout << ans.size() << endl;
        reverse(all(ans)) ; 
        cout << ans << endl;
    }
    else {
        cout << "NO" << endl;
    }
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