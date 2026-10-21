/**
 * Author: KUNWAR
 * Date:   2026-09-26
 * Time:   22:31:03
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

const ll INF = 1e9; 

// Segment Tree 
struct SegTree {
    vll min_v, max_i, lazy;
    SegTree(int n, const vll& indeg) {
        min_v.assign(4 * n + 1, 0);
        max_i.assign(4 * n + 1, 0);
        lazy.assign(4 * n + 1, 0);
        build(1, 1, n, indeg);
    }
    void pull(ll node) {
        ll left = 2 * node;
        ll right = 2 * node + 1;
        if(min_v[left] < min_v[right]) {
            min_v[node] = min_v[left];
            max_i[node] = max_i[left];
        } 
        else if (min_v[right] < min_v[left]) {
            min_v[node] = min_v[right];
            max_i[node] = max_i[right];
        } 
        else { 
            min_v[node] = min_v[left];
            max_i[node] = max(max_i[left], max_i[right]);
        }
    }
    void push(ll node) {
        if(lazy[node] != 0) {
            ll left = 2 * node, right = 2 * node + 1;
            lazy[left] += lazy[node];
            min_v[left] += lazy[node];
            lazy[right] += lazy[node];
            min_v[right] += lazy[node];
            lazy[node] = 0; 
        }
    }
    void build(ll node, ll l, ll r, const vll& indeg) {
        if(l == r) {
            min_v[node] = indeg[l];
            max_i[node] = l;
            return;
        }
        ll mid = l + (r - l) / 2;
        build(2 * node, l, mid, indeg);
        build(2 * node + 1, mid + 1, r, indeg);
        pull(node);
    }
    void update(ll node, ll l, ll r, ll ql, ll qr, ll val) {
        if(ql > r || qr < l) return; 
        if(ql <= l && r <= qr) {    
            min_v[node] += val;
            lazy[node] += val;
            return;
        }
        push(node); 
        ll mid = l + (r - l) / 2;
        update(2 * node, l, mid, ql, qr, val);
        update(2 * node + 1, mid + 1, r, ql, qr, val);
        pull(node); 
    }
};

void solve() {
    var(ll, n, m);
    vvll adj(n + 1);
    vll indeg(n + 1);
    f(i , 1 , n + 1) {
        indeg[i] = i - 1;
    }
    f(i , 0 , m) {
        var(ll, u, v);
        adj[u].push_back(v);
        indeg[v]--; 
    }
    SegTree tree(n, indeg);
    vll ans; 
    f(i , 0 , n) {
        ll u = tree.max_i[1];
        ans.push_back(u);
        tree.update(1, 1, n, u, u, INF);
        if(u + 1 <= n) {
            tree.update(1, 1, n, u + 1, n, -1);
        }
        for(ll v : adj[u]) {
            tree.update(1, 1, n, v, v, 1);
        }
    }
    for(auto x : ans) {
        cout << x << ' ';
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