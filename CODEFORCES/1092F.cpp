/**
 * Author: KUNWAR
 * Date:   2026-10-04
 * Time:   22:16:12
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
    vll a(n + 1);
    for(int i = 1 ; i <= n ; i++) {
        cin >> a[i];
    } 
    vvll adj(n + 1);
    for(int i = 0 ; i < n - 1 ; i++) {
        ll u , v ; 
        cin >> u >> v ; 
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    ll cumulative = 0;
    for(int i = 1; i <= n; i++) cumulative += a[i];
    vll subtree(n + 1, 0);
    vll par(n + 1, 0);
    vll order;
    queue<ll> q;
    q.push(1);
    vb vis(n + 1, false);
    vis[1] = true;
    while(!q.empty()) {
        ll node = q.front();
        q.pop();
        order.push_back(node);
        for(auto child : adj[node]) {
            if(!vis[child]) {
                vis[child] = true;
                par[child] = node;
                q.push(child);
            }
        }
    }
    for(int i = n - 1 ; i >= 0 ; i--) {
        ll node = order[i];
        subtree[node] += a[node];
        if(par[node] != 0) {
            subtree[par[node]] += subtree[node];
        }
    }
    ll u = 1;
    bool moved = true;
    while(moved) {
        moved = false;
        for(auto child : adj[u]) {
            if(child != par[u] && subtree[child] > cumulative / 2) {
                u = child;
                moved = true;
                break;
            }
        }
    }
    auto ans = [&](ll root) -> ll {
        queue<pll> q;
        q.push({root , 0}); 
        vb vis(n + 1 , false);
        vis[root] = true;
        ll cost = 0;
        while(!q.empty()) {
            auto [node, dis] = q.front();
            q.pop();
            cost += dis * a[node];
            for(auto child : adj[node]) {
                if(!vis[child]) {
                    vis[child] = true;
                    q.push({child, dis + 1});
                }
            }
        }
        return cost;
    };
    vll no(n + 1, 0);
    no[1] = ans(1);
    ll mx = no[1];
    for(int i = 1 ; i < n ; i++) {
        ll node = order[i];
        no[node] = no[par[node]] + cumulative - 2 * subtree[node];
        mx = max(mx , no[node]);
    }
    cout << mx << endl;
}

int main() {
    fastio();
    ll t = 1;
    while(t--) {
        solve();
    }
    return 0;
}