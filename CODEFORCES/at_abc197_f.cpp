/**
 * Author: KUNWAR
 * Date:   2026-09-19
 * Time:   00:49:01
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

bool can(const string& s) {
    int mask = 0;    
    for(char c : s) {
        mask ^= (1 << (c - 'a'));
    }
    return (mask & (mask - 1)) == 0;
}

string store_best(string keep , string nayi) {
    string returning ; 
    if(can(keep) && can(nayi)) {
        if(keep.length() < nayi.length()) {
            returning = keep ; 
        }
        else {
            returning = nayi;
        }
    }
    else {
        if(can(keep)) {
            returning = keep ; 
        }
        else {
            returning = nayi;
        }
    }
    return returning;
}

void solve() {
    var(ll , n , m);
    vector<vector<pair<ll,char>>> adj(n + 1);
    for(int i = 0 ; i < m ; i++) {
        ll a , b ;
        char c;
        cin >> a >> b >> c;
        adj[a].push_back({b , c});
        adj[b].push_back({a , c});
    }
    vector<string> make(n + 1) ; 
    queue<ll> q; 
    q.push(1);
    map<ll , ll> vis;
    vis[1] = 1;
    while(!q.empty()) {
        ll u = q.front();
        q.pop();
        for(auto child : adj[u]) {
            if(vis.find(child.first) != vis.end()) {
                string best = store_best(make[u] + child.second , make[child.first]);
                if(best != make[child.first]) {
                    make[child.first] = best;
                    q.push(child.first);
                }
            }
            else {
                make[child.first] = make[u] + child.second;
                vis[child.first] = 1;      
                q.push(child.first);       
            }
        }
    }
    cout << make[n] << endl;
}

int main() {
    // fastio();
    // l(t);
    ll t = 1; 
    while(t--) {
        solve();
    }
    return 0;
}