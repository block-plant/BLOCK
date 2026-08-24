/**
 * Author: KUNWAR
 * Date:   2026-08-12
 * Time:   21:16:43
**/

#include <algorithm>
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
    string s;
    cin >>s ;
    vector<pair<char, int>> bkl;
    for(char c : s) {
        if(bkl.empty() || bkl.back().first != c) {
            bkl.push_back({c, 1});
        } 
        else {
            bkl.back().second++;
        }
    }
    ll k = bkl.size();
    if(k <= 2) {
        cout << s << endl;
        return;
    }
    ll maxzee = -1;
    ll mino = 1e9;
    f(i , 0 , k-1) {
        if(bkl[i].first == '0') {
            ll z = bkl[i].second;
            ll o = bkl[i + 1].second;
            if(z > maxzee) {
                maxzee = z;
                mino = o;
            } 
            else if(z == maxzee) {
                mino = min(mino,  0LL);
            }
        }
    }
    cout << string(maxzee, '0') + string(mino, '1') << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}