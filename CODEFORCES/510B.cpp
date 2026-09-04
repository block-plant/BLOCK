/**
 * Author: KUNWAR
 * Date:   2026-08-27
 * Time:   22:18:07
**/

#include <bits/stdc++.h>
#include <queue>
#include <utility>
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
    vector<vector<char>> grid(n + 1 , vector<char>(m + 1));
    f(i , 0 , n) {
        f(j , 0,  m) {
            cin >> grid[i][j];
        }
    }
    queue<tuple<ll,ll,ll,ll>> q;
    vll dx = {1 , -1 , 0 , 0} ;
    vll dy = {0 , 0 , -1 , 1} ;
    vector<vector<bool>> vis(n + 1 , vector<bool>(m + 1 , false));
    f(i , 0 , n) {
        f(j , 0 , m) {
            if(vis[i][j]) continue;
            q.push({i , j , -1 , -1});
            vis[i][j] = true;
            while(!q.empty()) {
                auto [l , r , px , py] = q.front() ;
                q.pop();
                f(k , 0 , 4) {
                    ll new_i = l + dx[k];
                    ll new_j = r + dy[k];
                    if(new_i >= 0 && new_i < n && new_j >= 0 && new_j < m && grid[new_i][new_j] == grid[l][r]) {
                        if(!vis[new_i][new_j]) {
                            vis[new_i][new_j] = true;
                            q.push({new_i , new_j , l , r}); 
                        } 
                        else if(new_i != px || new_j != py) {
                            cout << "Yes" << endl;
                            return;
                        }
                    }
                }
            }
        }
    }
    cout << "No" << endl;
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