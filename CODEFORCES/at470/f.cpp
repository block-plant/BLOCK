/**
 * Author: KUNWAR
 * Date:   2026-08-08
 * Time:   18:26:01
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

const ll MOD = 998244353;

ll power(ll base, ll exp) {
    ll res = 1;
    base %= MOD;
    while(exp > 0) {
        if(exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

ll modInverse(ll n) {
    return power(n, MOD - 2);
}

struct DSU {
    vll parent, size;
    DSU(ll n) {
        parent.resize(n);
        size.resize(n, 1);
        for(ll i = 0; i < n; i++) parent[i] = i;
    }
    ll find(ll i) {
        if(parent[i] == i) return i;
        return parent[i] = find(parent[i]); 
    }
    void unite(ll i, ll j) {
        ll root_i = find(i);
        ll root_j = find(j);
        if(root_i != root_j) {
            if(size[root_i] < size[root_j]) swap(root_i, root_j);
            parent[root_j] = root_i;
            size[root_i] += size[root_j];
        }
    }
};

void solve() {
    l(n);
    l(m);
    string s;
    cin >> s;
    DSU dsu(n);
    f(i , 0 , m) {
        ll u, v;
        cin >> u >> v;
        u--; 
        v--; 
        dsu.unite(u, v);
    }
    vll fact(n + 1, 1);
    f(i , 1 , n + 1) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    unordered_map<ll , unordered_map<char, ll>> gc;
    unordered_map<ll, ll> g_size;
    
    for(int i = 0; i < n; i++) {
        ll root = dsu.find(i);
        gc[root][s[i]]++;
        g_size[root]++;
    }
    ll ways = 1;
    bool duplicate = false;
    for(auto& [root , count] : gc) {
        ll k = g_size[root];
        ll curr = fact[k];
        ll deno = 1;
        for(auto& [ch , freq] : count) {
            if(freq >= 2) {
                duplicate = true;
            }
            deno = (deno * fact[freq]) % MOD;
        }
        curr = (curr * modInverse(deno)) % MOD;
        ways = (ways * curr) % MOD;
    }
    if(ways == 1) {
        cout << 1 << endl;
    }
    else if(!duplicate) {
        ll half = (ways * modInverse(2)) % MOD;
        cout << half << endl;
    } 
    else {
        cout << ways << endl;
    }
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