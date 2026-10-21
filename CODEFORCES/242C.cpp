/**
 * Author: KUNWAR
 * Date:   2026-09-18
 * Time:   21:41:29
**/

#include <algorithm>
#include <bits/stdc++.h>
#include <climits>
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

map<ll , vpll> mp ;

void add(ll x , ll y , ll z) {
    mp[x].push_back({y,z});
}

void merge() {
    for(auto &x : mp) {
        auto &range = x.second ;
        sort(range.begin() , range.end());
        vpll merged ; 
        for(auto &cur : range) {
            if(merged.empty() || merged.back().second < cur.first) {
                merged.push_back(cur);
            }
            else {
                merged.back().second = max(merged.back().second , cur.second);
            }
        }
        range = merged;
    }
}

bool is_covered(ll a , ll b) {
    if(mp.find(a) == mp.end()) {
        return false;
    }
    auto &range = mp[a];
    auto it = upper_bound(range.begin() , range.end() , make_pair(b , LLONG_MAX));
    if(it == range.begin()) {
        return false;
    }
    it-- ; 
    if(b <= it->second) {
        return true;
    }
    return false;
}

void solve() {
    var(ll , x0 , y0 , x1 , y1 , n);
    for(int i = 0 ; i < n ; i++) {
        ll x , y , z ;
        cin >> x >> y >> z;
        add(x , y , z);
    }
    merge();
    vll dx = {1, -1, 0, 0, 1, 1, -1, -1};
    vll dy = {0, 0, 1, -1, 1, -1, 1, -1};
    queue<pll> q ;
    q.push({x0 , y0});
    map<pll , ll> dist ;
    dist[{x0 , y0}] = 0;
    while(!q.empty()) {
        auto [x , y] = q.front();
        q.pop();
        if(x == x1 && y == y1) break;
        for(int i = 0 ; i < 8 ; i++) {
            ll nx = x + dx[i];
            ll ny = y + dy[i];
            if(nx >= 1 && ny >= 1 && nx <= 1e9 && ny <= 1e9) {
                if(is_covered(nx , ny)) {
                    if(!dist.count({nx , ny})) {
                        dist[{nx , ny}] = 1 + dist[{x , y}];
                        q.push({nx , ny});
                    }
                }
            }
        }
    } 
    if(dist.count({x1 , y1})) {
        cout << dist[{x1 , y1}] << endl;
    }
    else {
        cout << -1 << endl;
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