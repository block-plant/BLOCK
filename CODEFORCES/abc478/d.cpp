/**
 * Author: KUNWAR
 * Date:   2026-10-03
 * Time:   18:40:28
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
    l(q);
    vvll a(n + 2);
    vvll rem(n + 2);
    while(q--) {
        var(ll , l , r , x);
        a[l].push_back(x);
        rem[r + 1].push_back(x);
    }
    map<ll, ll> ans;
    ll cnt = 0;
    for(int i = 1 ; i <= n ; i++) {
        for(auto x : a[i]) {
            if(ans[x] == 0) {
                cnt++; 
            }
            ans[x]++;
        }
        for(auto x : rem[i]) {
            ans[x]--;
            if(ans[x] == 0) {
                cnt--; 
            }
        }
        cout << cnt << ' ' ;
    }
    cout << endl;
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