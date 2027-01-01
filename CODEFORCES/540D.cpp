/**
 * Author: KUNWAR
 * Date:   2027-01-01
 * Time:   05:50:14
**/

#include <bits/stdc++.h>
#include <iomanip>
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
    var(ll , r , s , p);
    vector<vector<vector<ld>>> dp(r + 1 , vector<vector<ld>>(s + 1 , vector<ld>(p + 1)));
    dp[r][s][p] = 1.0;
    fr(i , p , 0) {
        fr(j , s , 0) {
            fr(k , r , 0) {
                ll tot = i * j + j * k + k * i; 
                if(tot == 0) continue;
                if(i > 0) dp[k][j][i - 1] += (double)(i * j) / tot * dp[k][j][i];
                if(j > 0) dp[k][j - 1][i] += (double)(j * k) / tot * dp[k][j][i];
                if(k > 0) dp[k - 1][j][i] += (double)(k * i) / tot * dp[k][j][i];
            }
        }
    }
    ld a = 0.0 , b = 0.0 , c = 0.0 ;
    f(i , 1 , r + 1) a += dp[i][0][0];  
    f(i , 1 , s + 1) b += dp[0][i][0];  
    f(i , 1 , p + 1) c += dp[0][0][i];
    cout << fixed << setprecision(10) << a << ' ' << b << ' ' << c << endl;  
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