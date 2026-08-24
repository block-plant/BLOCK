/**
 * Author: KUNWAR
 * Date:   2026-08-15
 * Time:   17:45:34
**/

#include <bits/stdc++.h>
#include <functional>
#include <queue>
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
    priority_queue<ll , vector<ll> , greater<ll>> pos;
    priority_queue<ll> neg;
    f(i , 0 , n) {
        ll k ;
        cin >> k; 
        if(k < 0) {
            neg.push(k);
        }
        else {
            pos.push(k); 
        }
    }
    ll ans = 0;  
    ll curr = 0; 
    while(!pos.empty() && !neg.empty()) {
        ll one = pos.top();
        ll two = neg.top();
        if(abs(curr - one) > abs(curr - two)) {
            ans += abs(curr - two);
            curr = two; 
            neg.pop();
        }
        else if(abs(curr - one) < abs(curr - two)) {
            ans += abs(curr - one);
            curr = one; 
            pos.pop();
        }
        else {
            ans += abs(curr - two);
            curr = two;
            neg.pop();
        }
    }
    while(!pos.empty()) {
        ll one = pos.top();
        pos.pop();
        ans += abs(curr - one);
        curr = one;
    }
    while(!neg.empty()) {
        ll one = neg.top();
        neg.pop();
        ans += abs(curr - one);
        curr = one;
    }
    cout << ans << endl;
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