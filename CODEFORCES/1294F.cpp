/**
 * Author: KUNWAR
 * Date:   2026-09-29
 * Time:   20:50:40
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
    vvll adj(n + 1);
    f(i , 0 , n - 1) {
        var(ll , u , v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vll vpar(n + 1) ;
    vll vroot(n + 1, 0);
    vpll distance(n + 1) ; 
    auto bfs = [&](ll start , ll take) -> pll {
        queue<pair<ll,pll>> q ;
        q.push({-1 , {start,0}});
        vll dist(n + 1 , -1);
        ll far = start ; 
        ll mx = 0;
        while(!q.empty()) {
            auto [par , b] = q.front();
            q.pop();
            ll u = b.first ; 
            ll d = b.second ;
            dist[u] = d ;
            if(dist[u] > mx) {
                mx = dist[u];
                far = u ; 
            }
            vpar[u] = par; 
            if(take == 1) distance[u].first = d ;
            else distance[u].second = d ;
            for(auto child : adj[u]) {
                if(child != par) {    
                    q.push({u , {child , d + 1}});
                }
            }
        }
        return {far , mx};
    };
    auto [u , dis] = bfs(1 , -1);
    auto [a , dist] = bfs(u , 1);
    auto [b , dista] = bfs(a , -1);
    ll temp = b ; 
    vroot[a] = 1 ;
    while(temp != a) {
        vroot[temp] = true ;
        temp = vpar[temp];
    } 
    vll final(n + 1);
    f(i , 1 , n + 1) {
        final[i] = max(distance[i].first , distance[i].second) ;
    }
    vvll sorted(n + 1) ; 
    f(i , 1 , n + 1) {
        sorted[final[i]].push_back(i);
    }
    bool done = false ;
    ll global_mx = -1 ; 
    ll global_start = 1;
    for(int i = n ; i >= 1 ; i--) {
        if(sorted[i].empty()) continue;
        if(sorted[i].size() > 2 && !done) {
            done = true ; 
            for(int j = 0 ; j < sorted[i].size() ; j++) {
                ll val = sorted[i][j] ;
                if(val == a || val == b) continue ; 
                ll temp = val ;
                ll cnt = 0 ; 
                while(temp != -1 && !vroot[temp]) {
                    cnt++ ; 
                    temp = vpar[temp];
                }
                if(cnt > global_mx) {
                    global_mx = cnt ; 
                    global_start = val ; 
                }
            } 
        } 
        else if(sorted[i].size() == 2 && !done) {
            done = true ;
            continue ;
        } 
        else if(done) {
            for(int j = 0 ; j < sorted[i].size() ; j++) {
                ll val = sorted[i][j] ;
                ll temp = val ;
                ll cnt = 0 ; 
                while(temp != -1 && !vroot[temp]) {
                    cnt++ ; 
                    temp = vpar[temp];
                }
                if(cnt > global_mx) {
                    global_mx = cnt ; 
                    global_start = val ; 
                }
            } 
        }
    }
    cout << dista + global_mx << endl;
    cout << a << ' ' << b << ' ' << global_start << endl;
}

int main() {
    fastio();
    // l(t); 
    ll t = 1 ;
    while(t--) {
        solve();
    }
    return 0;
}

