/**
 * Author: KUNWAR
 * Date:   2026-12-24
 * Time:   20:29:50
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
#define op(x) cout << x << "\n"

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
    var(ll , n , m);
    vector<pair<ll , string>> st; 
    for(int i = 0 ; i < n ; i++) {
        string s ;
        cin >>s ;
        ll cnt =0 ; 
        f(j , 0, m) {
            if(s[j] == '#') cnt++ ;
        }
        st.push_back({cnt,  s});
    } 
    sort(all(st));
    // reverse(all(st));
    bool possible = true; 
    f(i , 0 , n) {
        string s = st[i].second ;
        f(j , 0 , m) {
            ll th = -1 ;
            if(s[j] == '#') th = 1 ;
            f(k , i + 1 , n) {
                if(th == 1 && st[k].second[j] == '.') {
                    th = 0;
                    break ;
                }
            }
            if(th == 0) {
                possible = false;
                break;
            }
        }
        if(!possible) break;
    }
    if(possible) cout << "YES" << endl;
    else cout << "NO" << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}