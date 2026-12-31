/**
 * Author: KUNWAR
 * Date:   2026-12-16
 * Time:   23:01:31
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

class PrimeSieve {
private:
    int n;
    vector<int> spf;
    vector<bool> is_p;
    vector<int> primes;
public:
    PrimeSieve(int _n) : n(_n), spf(_n + 1), is_p(_n + 1, true) {
        is_p[0] = is_p[1] = false;
        for(int i = 1; i <= n; i++) spf[i] = i;
        for(int i = 2; i * i <= n; i++) {
            if(is_p[i]) {
                for(int j = i * i; j <= n; j += i) {
                    is_p[j] = false;
                    if(spf[j] == j) spf[j] = i;
                }
            }
        }
        for(int i = 2; i <= n; i++) {
            if(is_p[i]) primes.push_back(i);
        }
    }

    bool isPrime(int x) const {
        if(x <= n) return is_p[x];
        for(int p : primes) {
            if(1LL * p * p > x) break;
            if(x % p == 0) return false;
        }
        return x > 1;
    }

    vector<int> getFactorization(int x) const {
        vector<int> factors;
        if(x <= n) {
            while(x > 1) {
                factors.push_back(spf[x]);
                x /= spf[x];
            }
            return factors;
        }
        for(int p : primes) {
            if(1LL * p * p > x) break;
            while(x % p == 0) {
                factors.push_back(p);
                x /= p;
            }
        }
        if(x > 1) factors.push_back(x);
        return factors;
        
    }
};

const PrimeSieve sieve(32000);

void solve() {
    var(int , a , b);
    if(a == b) {
        cout << -1 << endl;
        return;
    }
    int g = std::gcd(a , b) ;
    ll ans = LLONG_MAX ;
    auto chk = [&](int x) -> void {
        vi factors = sieve.getFactorization(x);
        factors.erase(unique(all(factors)) , factors.end());
        for(int p : factors) {
            ll val = p ;
            int temp = g ;
            while(temp % p == 0) {
                val *= p ;
                temp /= p;
            }
            ans = min(ans , val);
        }
    };
    chk(a / g);
    chk(b / g);
    cout << ans << endl;
}

int main() {
    fastio();
    l(t);
    while(t--) {
        solve();
    }
    return 0;
}