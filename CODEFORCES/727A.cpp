/**
 * Author: KUNWAR
 * Date:   2026-09-05
 * Time:   20:48:20
**/

#include <bits/stdc++.h>
#include <ostream>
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
    var(ll , a  ,b);
    vll true_ans ;
    auto dfs = [&](auto&h , vll ans , ll val , bool&found) -> void {
        if(found || val > b) return ; 
        if(val == b) {
            ans.push_back(val);
            true_ans = ans ;
            found = true ;
            return; 
        }
        ans.push_back(val);
        h(h , ans , 2 * val , found);
        h(h , ans , 10 * val + 1 , found);
        ans.pop_back();
        return ;
    };
    bool found = false;
    vll ans ;
    dfs(dfs , ans , a , found);
    if(true_ans.size() > 0) {
        cout << "YES" << endl;
        cout << true_ans.size() << endl;
        for(auto x : true_ans) {
            cout << x << ' '; 
        }
        cout << endl;
    }
    else {
        cout << "NO" << endl;
    }
}

int main() {
    // fastio();
    // l(t);
    ll t = 1 ;
    while(t--) {
        solve();
    }
    return 0;
}