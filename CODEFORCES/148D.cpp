/**
 * Author: KUNWAR
 * Date:   2026-12-30
 * Time:   02:30:51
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
    var(ll , w , b);
    vector<vector<ld>> dp(w + 1, vector<ld>(b + 1, 0.0));
    f(i , 1 , w + 1) {
        dp[i][0] = 1.0;
    }
    f(i , 1 , w + 1) {
        f(j , 1 , b + 1) {
            dp[i][j] = (ld)i / (i + j);
            if(j >= 2) {
                ld both = ((ld)j / (i + j)) * ((ld)(j - 1) / (i + j - 1));
                dp[i][j] += both * ((ld)i / (i + j - 2)) * dp[i - 1][j - 2];
                if(j >= 3) {
                    dp[i][j] += both * ((ld)(j - 2) / (i + j - 2)) * dp[i][j - 3];
                }
            }
        }
    }
    cout << fixed << setprecision(10) << dp[w][b] << endl;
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