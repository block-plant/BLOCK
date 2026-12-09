#include <bits/stdc++.h>
using namespace std;
using ll = long long ;
const ll MAXN = 1e5 + 2 ; 

void solve() {
    ll n ; 
    cin >> n ; 
    vector<ll> a(n);
    for(auto &x : a) cin >> x;
    ll total = n ;
    vector<ll> freq(MAXN , 0);
    ll mx = LLONG_MIN ; 
    for(auto x : a) {
        freq[x]++ ;
        mx = max(x , mx);
    }
    vector<ll> dp(mx + 1 , 0);
    dp[0] = 0 ; 
    dp[1] = freq[1] ; 
    for(int i = 2 ; i <= mx ; i++) {
        dp[i] += max(dp[i - 1] , dp[i - 2] + freq[i] * i);
    }
    cout << dp[mx] << endl ;
}

int main() {
    ll t = 1 ; 
    // cin >> t ;
    while(t--) {
        solve();
    }
    return 0;
}
