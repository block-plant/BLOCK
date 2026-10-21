/**
 * Author: KUNWAR
 * Date:   2026-09-16
 * Time:   13:22:27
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
    ll n , m ;
    cin >> n >> m ;
    vector<string> g(n) ;
    queue<pair<ll,ll>> q ; 
    ll startx = 0 ; 
    ll starty = 0 ;
    vector<vector<ll>> vis(n + 1 , vector<ll>(m + 1 , 1e18));
    for(int i = 0 ; i < n ; i++) {
        cin >> g[i];
        for(int j = 0 ; j < m ; j++) {
            if(g[i][j] == 'A') {
                startx = i ;
                starty = j ;
            }
            else if(g[i][j] == 'M') {
                q.push({i , j});
                vis[i][j] = 0 ;
            }
        }
    }
    if(startx == 0 || startx == n - 1 || starty == 0 || starty == m - 1) {
        cout << "YES" << endl;
        cout << 0 << endl;
        return;
    }
    vll dx = {1 , -1 , 0 , 0};
    vll dy = {0 , 0 , 1 , -1} ;
    while(!q.empty()) {
        auto [x , y] = q.front();
        q.pop();
        for(int i = 0 ; i < 4 ; i++) {
            ll nx = x + dx[i];
            ll ny = y + dy[i];
            if(nx >= 0 && ny >= 0 && nx < n && ny < m && vis[nx][ny] > vis[x][y] + 1 && g[nx][ny] != '#') {
                vis[nx][ny] = vis[x][y] + 1;
                q.push({nx , ny});
            }
        }
    }
    vector<vector<pll>> par(n + 1 , vector<pll>(m + 1 , {0,0}));
    par[startx][starty] = {-404 , -404};
    q.push({startx , starty});
    vector<vector<ll>> vv(n + 1 , vector<ll>(m + 1 , 1e18));
    vv[startx][starty] = 0 ;
    ll endx = -1 ; 
    ll endy = -1 ;
    while(!q.empty()) {
        auto [x , y] = q.front();
        q.pop();
        if(x == 0 || x == n - 1 || y == 0 || y == m - 1) {
            endx = x;
            endy = y;
            break;
        }
        for(int i = 0 ; i < 4 ; i++) {
            ll nx = x + dx[i];
            ll ny = y + dy[i];
            if(nx >= 0 && ny >= 0 && nx < n && ny < m && g[nx][ny] != '#' && vv[nx][ny] == 1e18) {
                if(vv[x][y] + 1 < vis[nx][ny]) {
                    vv[nx][ny] = vv[x][y] + 1;
                    q.push({nx, ny});
                    par[nx][ny] = {x, y};
                }
            }
        } 
    }    
    if(endx == -1) {
        cout << "NO" << endl;
    } 
    else { 
        string path ;
        cout << "YES" << endl;
        ll currx = endx, curry = endy;
        while(par[currx][curry].first != -404) {
            ll px = par[currx][curry].first;
            ll py = par[currx][curry].second;
            if(px == currx + 1) path += 'U';
            else if(px == currx - 1) path += 'D';
            else if(py == curry + 1) path += 'L';
            else if(py == curry - 1) path += 'R';
            currx = px;
            curry = py;
        }
        reverse(all(path));
        cout << path.length() << endl;
        cout << path << endl;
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