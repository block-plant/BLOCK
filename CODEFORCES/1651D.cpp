/**
 * Author: KUNWAR
 * Date:   2026-09-18
 * Time:   00:02:50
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
    vector<pll> pts(n) ;
    set<pll> verify ; 
    map<pll , pll> ans ; 
    for(int i = 0 ; i < n ; i++) {
        cin >> pts[i].first >> pts[i].second ;
        verify.insert(pts[i]);
    }
    vll dx = {1 , -1 , 0 , 0};
    vll dy = {0 , 0 , 1 , -1};
    queue<pll> q ;
    for(auto [x , y] : verify) {
        for(int i = 0 ; i < 4 ; i++) {
            ll nx = x + dx[i];
            ll ny = y + dy[i];
            if(verify.find({nx , ny}) == verify.end()) {
                q.push({x , y});
                ans[{x , y}] = {nx , ny} ; 
                break;
            }
        }
    }
    while(!q.empty()) {
        auto [x , y] = q.front();
        q.pop();
        pll u = {x , y};
        for(int i = 0 ; i < 4 ; i++) {
            ll nx = x + dx[i];
            ll ny = y + dy[i]; 
            pll v = {nx , ny};
            if(verify.find(v) != verify.end() && ans.find(v) == ans.end()) {
                ans[v] = ans[u];
                q.push(v);
            }
        }
    }
    for(int i = 0 ; i < n ; i++) {
        cout << ans[pts[i]].first << ' ' << ans[pts[i]].second << endl;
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