/**
 * Author: KUNWAR
 * Date:   2026-08-19
 * Time:   23:27:56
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
    vll deg(n + 1 , 0);
    ll cnt = 0 ; 
    f(i , 1 , n) {
        var(ll , a , b);
        deg[a]++ ; 
        deg[b]++ ; 
    }
    f(i , 1 , n + 1) {
        if(deg[i] > 2) cnt++ ; 
    }
    if(cnt > 1) {
        cout << "No" << endl;
        return;
    }
    else if(cnt == 1) {
        ll root = -1 ;
        vll nodes; 
        f(i , 1 , n + 1) {
            if(deg[i] > 2) {
                root = i ; 
            }
            if(deg[i] == 1) {
                nodes.push_back(i);
            }
        }
        cout << "Yes" << endl;
        cout << nodes.size() << endl;
        for(auto child : nodes) {
            cout << root << ' ' << child << endl;
        }
    }
    else {
        ll s = -1 , e = -1 ;
        f(i , 1 , n + 1) {
            if(deg[i] == 1 && s == -1) s = i ;
            else if(deg[i] == 1 && s != -1) {
                e = i ; 
                break;
            }
        }
        cout << "Yes" << endl;
        cout << 1 << endl;
        cout << s << ' ' << e << endl;
        return ;
    }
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