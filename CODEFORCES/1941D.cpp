/**
 * Author: KUNWAR
 * Date:   2026-09-18
 * Time:   23:25:37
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
    var(ll , n , m , x);
    vector<pair<ll , char>> k(m) ;
    for(int i = 0 ; i < m ; i++) {
        ll x ; 
        cin >> x ;
        char c ; 
        cin >> c ; 
        k[i] = {x , c};
    } 
    queue<pair<ll,ll>> q ;
    set<ll> ans ; 
    set<pair<ll,ll>> vis;
    q.push({x , 0});
    for(ll i = 0 ; i < m ; i++) {
        while(!q.empty() && q.front().second == i) {
            auto [x , y] = q.front();
            q.pop();
            if(k[i].second == '?') {
                ll front = (x + k[i].first) % n ;
                if(front == 0) front = n; 
                ll back = (x - (k[i].first % n) + n) % n ;
                if(back == 0) back = n ;
                if(!vis.count({front , i + 1})) {
                    q.push({front , i + 1});
                    vis.insert({front, i + 1});
                }
                if(!vis.count({back, i + 1})) {
                    q.push({back , i + 1}); 
                    vis.insert({back, i + 1});
                }
                if(i == m - 1) { 
                    ans.insert(front); 
                    ans.insert(back); 
                }
            }
            else if(k[i].second == '0') {
                ll front = (x + k[i].first) % n ;
                if(front == 0) front = n ;
                if(!vis.count({front, i + 1})) {
                    q.push({front , i + 1});
                    vis.insert({front, i + 1});
                }
                if(i == m - 1) ans.insert(front);
            }
            else {
                ll back = (x - k[i].first + n) % n ;
                if(back == 0) back = n ;
                if(!vis.count({back, i + 1})) {
                    q.push({back , i + 1}); 
                    vis.insert({back, i + 1});
                }
                if(i == m - 1) { 
                    ans.insert(back); 
                }
            }
        }
    }
    cout << ans.size() << endl;
    for(auto x : ans) {
        cout << x << ' ' ; 
    }
    cout << endl;
}  

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}