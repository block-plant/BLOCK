/**
 * Author: KUNWAR
 * Date:   2026-09-24
 * Time:   22:19:44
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
    vvll adj(26);
    vb vis(26 , false);
    vb cur(26 , false);
    vll ans ; 
    vb present(26 , false);
    bool psbl = false;
    auto dfs = [&](auto&ff , ll u) -> void {
        vis[u] = true ;
        cur[u] = true ; 
        for(auto child : adj[u]) {
            if(!vis[child]) {
                ff(ff , child);
                if(psbl) return ;
            }
            else if(cur[child]) {
                psbl = true ; 
                return ;
            }
        }
        cur[u] = false; 
        ans.push_back(u);
    };
    vector<string> str(n) ; 
    for(int i = 0 ; i < n ; i++) {
        cin >> str[i];
    }
    for(auto&s : str) {
        for(auto c : s) {
            if(c >= 'a' && c <= 'z') {
                present[c - 'a'] = true;
            }
        }
    }
    for(int i = 0 ; i < n - 1 ; i++) {
        string one = str[i];
        string two = str[i + 1];
        bool found = false ;
        for(int j = 0 ; j < min(one.length() , two.length()) ; j++) {
            if(one[j] != two[j]) {
                found = true; 
                ll u = one[j] - 'a' ; 
                ll v = two[j] - 'a' ; 
                if(u != v) {
                    if(find(adj[u].begin(), adj[u].end(), v) == adj[u].end()) {
                        adj[u].push_back(v);
                    }
                }
                break ;
            }
        }
        if(!found && one.length() > two.length()) { // abcd before abc
            cout << "IMPOSSIBLE" << endl;
            return ;
        }
    }
    for(int i = 0 ; i < 26 ; i++) {
        if(present[i] && !vis[i]) {
            dfs(dfs , i);
            if(psbl) break ; 
        }
    }
    if(!psbl) {
        vb pres(26 , false);
        for(int i = ans.size() - 1 ; i >= 0 ; i--) {
            cout << (char)(ans[i] + 'a') ; 
            pres[ans[i]] = true;
        }
        for(int i = 0 ; i < 26 ; i++) {
            if(!pres[i]) {
                cout << (char)(i + 'a') ;
            }
        }
        cout << endl;
        return;
    }
    cout << "Impossible" << endl;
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