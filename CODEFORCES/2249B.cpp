/**
 * Author: KUNWAR
 * Date:   2026-08-08
 * Time:   23:28:35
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

const int MOD = 998244353;

void solve() {
    l(n);
    vll a(n);
    ll max_val = -1;
    f(i , 1 , n) {
        cin >> a[i];
        max_val = max(max_val, a[i]);
    }
    if(max_val != n - 1) {
        cout << 0 << endl;
        return;
    }
    ll l = -1, r = -1;
    f(i , 1 , n) {
        if(a[i] == n - 1) {
            if(l == -1) l = i;
            r = i;
        }
    }
    bool ok = true;
    f(i , 1, l) {
        if(a[i] > a[i + 1]) { 
            ok = false; 
            break; 
        }
    }
    f(i , l , r+1) {
        if(a[i] != n - 1) { 
            ok = false; 
            break; 
        }
    }
    f(i , r , n -1) {
        if(a[i] < a[i + 1]) { 
            ok = false; 
            break; 
        }
    }
    if(!ok) {
        cout << 0 << endl;
        return;
    }
    vll L(n + 1, n + 1);
    vll R(n + 1, -1);
    f(i, 1 , n) {
        L[a[i]] = min(L[a[i]], i);
        R[a[i]] = max(R[a[i]], i);
    }
    fr(x , n-2 , 1) {
        L[x] = min(L[x], L[x + 1]);
        R[x] = max(R[x], R[x + 1]);
    }
    ll ans = 2; 
    ll curl = L[n - 1];
    ll curr = R[n - 1];
    ll placed = 2;
    fr(x , n-2 , 1) {
        ll nl = L[x];
        ll nr = R[x];
        if(nl < curl && nr > curr) {
            ans = 0;
            break;
        } 
        else if (nl < curl) {
            curl = nl;
            placed++;
        } 
        else if (nr > curr) {
            curr = nr;
            placed++;
        } 
        else {
            ll mt = (curr - curl + 2) - placed;
            if(mt <= 0) {
                ans = 0;
                break;
            }
            ans = (ans * mt) % MOD;
            placed++;
        }
    }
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