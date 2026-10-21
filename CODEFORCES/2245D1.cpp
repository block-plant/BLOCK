/**
 * Author: KUNWAR
 * Date:   2026-10-18
 * Time:   23:16:13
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
    l(m);
    vll arr(n + 1 , 0);
    vector<vector<pll>> adj(n + 1);
    for(int i = 0 ; i < m ; i++) {
        ll a , b , c ;
        cin >> a >> b >> c ;
        if(b == c) {
            arr[b] = a ; 
        }
        else {
            adj[b].push_back({c , a});
            adj[c].push_back({b , a});
        }
    }
    vll ans(n + 1 , 0);
    vi deg(n + 1, 0);
    vb in(n + 1, true);
    f(i , 1 , n + 1) {
        if(arr[i] == 1) deg[i]++;
        for(auto [child, val] : adj[i]) {
            if(val == 1) deg[i]++;
        }
    }
    fr(k , n , 1) {
        int target = -1, type = 0;
        f(i , 1 , n + 1) {
            if(!in[i]) continue;
            if(deg[i] == k) { 
                target = i; 
                type = 1; 
                break; 
            } 
            if(deg[i] == 0) { 
                target = i; 
                type = -1; 
                break; 
            } 
        }
        if(target == -1) break;
        ans[target] = type * k;
        in[target] = false;
        if(type == 1) {
            f(i, 1, n + 1) {
                if(in[i]) deg[i]--;
            }
        }
    }
    bool possible = true;
    f(i , 1 , n + 1) {
        if(arr[i] == 1 && ans[i] + ans[i] < 0) possible = false;
        if(arr[i] == 2 && ans[i] + ans[i] >= 0) possible = false;
        for(auto [child, val] : adj[i]) {
            if(val == 1 && ans[i] + ans[child] < 0) possible = false;
            if(val == 2 && ans[i] + ans[child] >= 0) possible = false;
        }
    }
    if(!possible) {
        cout << "No" << endl;
        return ;
    } 
    else {
        cout << "Yes" << endl;
        f(i , 1 , n + 1) {
            cout << ans[i] << ' ' ; 
        }
        cout << endl;
    }
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}