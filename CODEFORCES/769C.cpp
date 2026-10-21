/**
 * Author: KUNWAR
 * Date:   2026-09-19
 * Time:   22:11:52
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
    queue<pll> q;
    ll sx = 0 , sy = 0 ; 
    for(int i = 0 ; i < n ; i++) {
        cin >> g[i];
        for(int j = 0 ; j < m ; j++) {
            if(g[i][j] == 'X') {
                q.push({i , j});
                sx = i ; 
                sy = j ; 
            }
        }
    }
    if(k & 1) {
        cout << "IMPOSSIBLE" << endl;
        return;
    }
    vll dx = {1 , 0 , 0 , -1};
    vll dy = {0 , -1 , 1 , 0} ; 
    char take[] = {'D' , 'L' , 'R' , 'U'}  ; 
    const ll INF = 1e9 ; 
    vvll dist(n , vll(m , INF));
    dist[q.front().first][q.front().second] = 0;
    while(!q.empty()) {
        ll r = q.front().first;
        ll c = q.front().second;
        q.pop();
        for(int i = 0 ; i < 4 ; i++) {
            ll nr = dx[i] + r ; 
            ll nc = dy[i] + c ; 
            if(nr >= 0 && nr < n && nc >= 0 && nc < m && g[nr][nc] != '*') {
                if(dist[r][c] + 1 < dist[nr][nc]) {
                    dist[nr][nc] = dist[r][c] + 1 ;
                    q.push({nr , nc});
                }
            }
        }
    }
    string ans = "" ;
    ll x = sx ; 
    ll y = sy ; 
    for(int step = 1 ; step <= k ; step++) {
        bool moved = false;
        ll removed = k - step; 
        for(int i = 0 ; i < 4 ; i++) {
            ll nr = x + dx[i];
            ll nc = y + dy[i];
            if(nr >= 0 && nc >= 0 && nr < n && nc < m && g[nr][nc] != '*') {
                if(dist[nr][nc] <= removed) {
                    ans += take[i];
                    x = nr ; 
                    y = nc ; 
                    moved = true ;
                    break;
                }                                                              
            }
        }
        if(!moved) {
            cout << "IMPOSSIBLE" << endl;
            return ;
        }
    }
    cout << ans << endl;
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