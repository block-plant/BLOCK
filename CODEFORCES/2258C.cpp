/**
 * Author: KUNWAR
 * Date:   2026-09-11
 * Time:   23:16:18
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
    auto ask = [&](ll node_u, ll node_v, ll d) -> ll {
        cout << "? " << node_u << " " << node_v << " " << d << endl; 
        l(response);
        if(response == -1) {
            exit(0);
        }
        return response;
    };
    ll u = 1;
    ll d = 0;
    f(j , 2 , n + 1) {
        while(d + 1 <= n && ask(1 , j , d + 1)) {
            d++;
            u = j;
        }
    }
    ll v = 1;
    ll ans = d ;
    f(j , 1 , n + 1) {
        if(j == u) cn;
        while(ans + 1 <= n && ask(u , j , ans + 1)) {
            ans++ ;
            v = j ;
        }
    }
    cout << "! " << u << ' ' << v << ' '  << ans << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}