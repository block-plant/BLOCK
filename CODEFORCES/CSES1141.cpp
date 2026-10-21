/**
 * Author: KUNWAR
 * Date:   2026-10-18
 * Time:   15:32:25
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

template <typename T> vector<T> in(int n) { vector<T> v(n); for (T &x : v) cin >> x; return v; }
template <typename T> void out(const vector<T> &v) { for (const T &x : v) cout << x << ' '; cout << '\n'; }
template<typename T> vector<vector<T>> create2D(size_t rows, size_t cols, T default_value = T{}) { return vector<vector<T>>(rows, vector<T>(cols, default_value)); }
template <typename T> vector<vector<T>> in2D(int r, int c) { auto v = create2D<T>(r, c); for (auto &row : v) for (T &cell : row) cin >> cell; return v; }
template<typename T> void out2D(const vector<vector<T>>& vec) { for (size_t i = 0; i < vec.size(); ++i) { for (size_t j = 0; j < vec[i].size(); ++j) { cout << vec[i][j] << (j < vec[i].size() - 1 ? " " : ""); } cout << "\n"; } }

void solve() {
    l(n);
    l(q);
    map<ll , ll> mp ; 
    vll a(n) ;
    f(i , 0 , n) {
        ll p ; 
        cin >> p ;
        a[i] = p ;
    }
    vc qt(q) ;
    vll qx(q) , qy(q) ;
    f(i , 0 , q) {
        cin >> qt[i] >> qx[i] >> qy[i] ;
        if(qt[i] == '!') mp[qy[i]] = 0 ;
    }
    for(int i = 0 ; i < n ; i++) {
        mp[a[i]] = 0 ; 
    }
    ll o = 1 ;
    for(auto& [val , r] : mp) {
        r = o++ ; 
    }
    int M = mp.size() ;
    vll bit(M + 1 , 0);
    vll freq(M + 1 , 0);
    f(i , 0 , n) {
        freq[mp[a[i]]]++ ; 
    }
    for(int i = 1 ; i <= M ; i++) {
        bit[i] += freq[i] ; 
        int j = i + (i & -i);
        if(j <= M) {
            bit[j] += bit[i];
        }
    }
    auto update = [&](ll i , ll x) -> void {
        ll code = mp[a[i - 1]];
        freq[code]-- ; 
        for(int j = code ; j <= M ; j += (j & -j)) {
            bit[j]--;
        } 
        ll new_sal = x ;
        a[i - 1] = new_sal;
        if(mp.count(new_sal)) {
            ll new_code = mp[new_sal] ; 
            freq[new_code]++ ; 
            for(int j = new_code ; j <= M ; j += (j & -j)) {
                bit[j]++;
            }
        }
        else {
            mp[new_sal] = o++ ; 
            freq[mp[new_sal]]++ ; 
            for(int j = mp[new_sal] ; j <= M ; j += (j & -j)) {
                bit[j]++ ;
            }
        }
    };
    auto query = [&](ll i) -> ll {
        ll cnt = 0 ;
        while(i > 0) {
            cnt += bit[i] ; 
            i -= (i & -i); 
        }
        return cnt ;
    };
    int idx = 0 ;
    while(q--) {
        char c = qt[idx] ;
        ll u = qx[idx] , v = qy[idx] ;
        idx++ ;
        if(c == '!') {
            update(u , v) ; 
        }
        else {
            ll a = u , b = v ; 
            auto it_b = mp.upper_bound(b);
            ll x = (it_b == mp.begin()) ? 0 : prev(it_b)->second;

            auto it_a = mp.upper_bound(a - 1);
            ll y = (it_a == mp.begin()) ? 0 : prev(it_a)->second;
            ll ans = query(x) - query(y) ;  
            cout << ans << '\n' ;
        }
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